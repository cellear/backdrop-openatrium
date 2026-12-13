#!/usr/bin/env bash
# Shared test harness for porting threads: builds Backdrop test sites and runs
# SimpleTests with every gotcha from LEARNINGS/ already handled.
#
# Usage: scripts/test-site.sh <command> [args]
#
#   setup            Install MariaDB if needed, then build both sites (below)
#                    and start their servers. Safe to re-run: it rebuilds.
#   sync             Re-copy this repo's modules into the contrib site and
#                    restart its server. Run after every code change.
#   serve            (Re)start both php -S servers with the router script.
#   test [CLASS...]  Flush caches and run the given test classes. With no
#                    classes, runs every class from every *.tests.info in
#                    this repo. Each class runs on the site that can see it.
#   list             Print the test classes found, with the site for each.
#   stop             Stop the servers this script started.
#
# The two sites:
#
#   A  openatrium /opt/backdrop DB backdrop  http://localhost:8080
#      Installed with the openatrium profile (repo symlinked as
#      profiles/openatrium). For test classes that set $profile = 'openatrium'.
#      Log in as admin / admin.
#   B  contrib   /opt/bdtest    DB bdtest    http://localhost:8081
#      Standard profile. Every module in modules/contrib/*, modules/oa/*,
#      modules/panopoly/panopoly_* and modules/panopoly/contrib/* that has a
#      .info file is COPIED (not symlinked: symlinks change
#      get_included_files() and php -S caches resolved paths) into modules/.
#      For all other test classes, which run under the 'testing' profile and
#      can't see modules inside profiles/openatrium/ (Backdrop 1.35.x bug).
#
# Environment overrides: BACKDROP_VERSION (default 1.35.2), SITE_A, SITE_B,
# PORT_A, PORT_B, CONCURRENCY (default: number of CPUs).
#
# Gotchas encoded here (see LEARNINGS/porting.md):
#   - php -S needs scripts/php-router.php (single-segment clean URLs, URL
#     decoding of paths like node%3Apage%3Adefault).
#   - run-tests.sh needs --php /usr/bin/php and --url.
#   - simpletest must be enabled; page cache flushed before a run.
#   - CSS/JS aggregation off, so JS edits aren't hidden by stale aggregates.
#   - Test modules' .info files need `type = module`: `list` warns about
#     any that lack it.
set -euo pipefail

REPO="$(cd "$(dirname "$0")/.." && pwd)"
BACKDROP_VERSION="${BACKDROP_VERSION:-1.35.2}"
SITE_A="${SITE_A:-/opt/backdrop}"
SITE_B="${SITE_B:-/opt/bdtest}"
PORT_A="${PORT_A:-8080}"
PORT_B="${PORT_B:-8081}"
CONCURRENCY="${CONCURRENCY:-$(nproc 2>/dev/null || echo 4)}"
SRC_CACHE=/opt/backdrop-src-"$BACKDROP_VERSION"
PHP="$(command -v php)"
LOG_DIR=/tmp/test-site
mkdir -p "$LOG_DIR"

log() { echo "==> $*" >&2; }

start_db() {
  if ! command -v mysqld >/dev/null; then
    log "Installing MariaDB"
    apt-get update -qq
    DEBIAN_FRONTEND=noninteractive apt-get install -y -qq mariadb-server >/dev/null
  fi
  if ! mysqladmin ping >/dev/null 2>&1; then
    log "Starting MariaDB"
    (mysqld_safe >"$LOG_DIR/mysqld.log" 2>&1 &)
    for _ in $(seq 1 30); do mysqladmin ping >/dev/null 2>&1 && break; sleep 1; done
  fi
}

reset_db() {
  local db="$1"
  mysql -e "DROP DATABASE IF EXISTS $db; CREATE DATABASE $db;
    CREATE USER IF NOT EXISTS 'backdrop'@'localhost' IDENTIFIED BY 'backdrop';
    GRANT ALL ON $db.* TO 'backdrop'@'localhost';"
}

fresh_core() {
  local dir="$1"
  if [ ! -d "$SRC_CACHE" ]; then
    log "Cloning Backdrop $BACKDROP_VERSION"
    git -c advice.detachedHead=false clone -q --depth 1 --branch "$BACKDROP_VERSION" \
      https://github.com/backdrop/backdrop.git "$SRC_CACHE"
  fi
  rm -rf "$dir"
  cp -a "$SRC_CACHE" "$dir"
  rm -rf "$dir/.git"
}

# Run PHP with a bootstrapped site. $1 = site dir, $2 = PHP code.
site_php() {
  (cd "$1" && "$PHP" -r '
    define("BACKDROP_ROOT", getcwd());
    $_SERVER["HTTP_HOST"] = "localhost";
    $_SERVER["REMOTE_ADDR"] = "127.0.0.1";
    $_SERVER["REQUEST_METHOD"] = "GET";
    $_SERVER["SCRIPT_NAME"] = "/index.php";
    require_once "core/includes/bootstrap.inc";
    backdrop_bootstrap(BACKDROP_BOOTSTRAP_FULL);
    '"$2")
}

prepare_site() {
  local dir="$1"
  site_php "$dir" '
    module_enable(array("simpletest"));
    config_set("system.core", "preprocess_css", 0);
    config_set("system.core", "preprocess_js", 0);
    config_set("system.core", "cache", 0);
  '
}

install_site() {
  local dir="$1" db="$2" profile="$3" port="$4"
  (cd "$dir" && "$PHP" core/scripts/install.sh "$profile" \
    --db-url="mysql://backdrop:backdrop@localhost/$db" \
    --account-name=admin --account-pass=admin \
    --site-name="Open Atrium test ($profile)" --url="http://localhost:$port" \
    >"$LOG_DIR/install-$db.log" 2>&1) || { cat "$LOG_DIR/install-$db.log"; exit 1; }
}

# Modules in this repo that can be enabled (have a .info file), as dirs.
repo_modules() {
  local d
  for d in "$REPO"/modules/panopoly/contrib/* "$REPO"/modules/panopoly/panopoly_* \
           "$REPO"/modules/contrib/* "$REPO"/modules/oa/*; do
    [ -d "$d" ] || continue
    ls "$d"/*.info >/dev/null 2>&1 && echo "$d"
  done
  return 0
}

copy_modules() {
  local d name
  mkdir -p "$SITE_B/modules"
  # Remove earlier copies so deleted files don't linger.
  for d in $(repo_modules); do
    name="$(basename "$d")"
    rm -rf "${SITE_B:?}/modules/$name"
    cp -a "$d" "$SITE_B/modules/$name"
  done
}

stop_servers() {
  local port pid
  for port in "$PORT_A" "$PORT_B"; do
    pid="$(cat "$LOG_DIR/server-$port.pid" 2>/dev/null || true)"
    if [ -n "$pid" ] && kill -0 "$pid" 2>/dev/null; then kill "$pid"; fi
    rm -f "$LOG_DIR/server-$port.pid"
  done
  sleep 1
}

start_server() {
  local dir="$1" port="$2"
  [ -d "$dir" ] || return 0
  # Several workers: a single-process server deadlocks when a page requests
  # its own site over HTTP (e.g. oEmbed/thumbnail fetches, cron, batch).
  PHP_CLI_SERVER_WORKERS="${PHP_CLI_SERVER_WORKERS:-4}" nohup "$PHP" -S "localhost:$port" -t "$dir" "$REPO/scripts/php-router.php" \
    >"$LOG_DIR/server-$port.log" 2>&1 &
  echo $! >"$LOG_DIR/server-$port.pid"
  for _ in $(seq 1 20); do
    curl -s -o /dev/null "http://localhost:$port/" && return 0
    sleep 0.5
  done
  log "Server on $port did not answer; see $LOG_DIR/server-$port.log"
  return 1
}

serve() {
  stop_servers
  start_server "$SITE_A" "$PORT_A"
  start_server "$SITE_B" "$PORT_B"
  log "Serving A (openatrium) http://localhost:$PORT_A, B (contrib) http://localhost:$PORT_B"
}

# Prints "class<TAB>site" for every test class in the repo's *.tests.info.
# Site is A when the class's test file sets $profile = 'openatrium'.
list_classes() {
  local info dir class file
  while IFS= read -r info; do
    dir="$(dirname "$info")"
    while IFS= read -r class; do
      file="$(sed -n "/^\[$class\]/,/^\[/{s/^file *= *//p}" "$info" | head -1)"
      if [ -n "$file" ] && grep -Eq "profile *= *['\"]openatrium['\"]" "$dir/$file" 2>/dev/null; then
        printf '%s\tA\n' "$class"
      else
        printf '%s\tB\n' "$class"
      fi
    done < <(sed -n 's/^\[\([A-Za-z0-9_]*\)\]$/\1/p' "$info")
  done < <(find "$REPO/modules" -name '*.tests.info' | sort)
  # Warn about test modules missing `type = module`.
  find "$REPO/modules" -name '*.info' ! -name '*.tests.info' -print0 |
    xargs -0 grep -L '^type *=' 2>/dev/null | sed 's/^/WARNING: no "type =" line: /' >&2 || true
}

run_tests() {
  local classes_a=() classes_b=() class site status=0
  if [ $# -eq 0 ]; then
    while IFS=$'\t' read -r class site; do
      if [ "$site" = A ]; then classes_a+=("$class"); else classes_b+=("$class"); fi
    done < <(list_classes 2>/dev/null)
  else
    local map
    map="$(list_classes 2>/dev/null)"
    for class in "$@"; do
      site="$(printf '%s\n' "$map" | awk -F'\t' -v c="$class" '$1==c{print $2}')"
      if [ "$site" = A ]; then classes_a+=("$class"); else classes_b+=("$class"); fi
    done
  fi
  run_on() {
    local dir="$1" port="$2"; shift 2
    [ $# -gt 0 ] || return 0
    log "Running $# class(es) on $dir"
    site_php "$dir" 'cache("page")->flush(); backdrop_flush_all_caches();' >/dev/null
    local rc=0 class missing=0 log="$LOG_DIR/tests-$port.log"
    (cd "$dir" && "$PHP" core/scripts/run-tests.sh --php "$PHP" \
      --url "http://localhost:$port" --concurrency "$CONCURRENCY" --verbose \
      --class "$(IFS=,; echo "$*")") 2>&1 | tee "$log" || rc=$?
    # A run that aborts early (fatal, killed, runner crash, unknown class)
    # leaves classes without a result line: count that as a failure.
    for class in "$@"; do
      if ! grep -Eq "\($class\) [0-9]+ pass(es)?," "$log"; then
        echo "ERROR: no result for $class (run aborted or class not found)" >&2
        missing=1
      fi
    done
    [ "$missing" -eq 0 ] || return 1
    # Read the summary lines rather than trust the exit code alone.
    # It prints "1 fail" / "1 exception" (singular) as well as "2 fails".
    # Exceptions only warn: EntityPlusMetadataTestCase has 3 known PHP 8.2
    # deprecation exceptions (PHP 8 work is deferred to the end).
    grep -E '(^|[^0-9])[1-9][0-9]* exceptions?([^a-z]|$)' "$log" | sed 's/^/WARNING: /' >&2 || true
    if grep -Eq '(^|[^0-9])[1-9][0-9]* fails?([^a-z]|$)' "$log"; then return 1; fi
    if grep -Eq 'Fatal error|FATAL [A-Za-z]' "$log"; then return 1; fi
    # run-tests.sh exits 1 when any test has fails or exceptions. Exceptions
    # alone only warn (above); any other non-zero exit is a crash.
    if [ "$rc" -ne 0 ] && ! grep -Eq '(^|[^0-9])[1-9][0-9]* exceptions?([^a-z]|$)' "$log"; then
      log "run-tests.sh exited with status $rc"; return 1
    fi
  }
  run_on "$SITE_A" "$PORT_A" "${classes_a[@]+"${classes_a[@]}"}" || status=1
  run_on "$SITE_B" "$PORT_B" "${classes_b[@]+"${classes_b[@]}"}" || status=1
  if [ $status -eq 0 ]; then log "All tests passed"; else log "Failures: see $LOG_DIR/tests-*.log"; fi
  return $status
}

setup() {
  start_db
  stop_servers
  log "Building site A (openatrium profile) in $SITE_A"
  reset_db backdrop
  fresh_core "$SITE_A"
  mkdir -p "$SITE_A/profiles"
  ln -s "$REPO" "$SITE_A/profiles/openatrium"
  install_site "$SITE_A" backdrop openatrium "$PORT_A"
  prepare_site "$SITE_A"
  log "Building site B (standard profile + repo modules) in $SITE_B"
  reset_db bdtest
  fresh_core "$SITE_B"
  install_site "$SITE_B" bdtest standard "$PORT_B"
  copy_modules
  prepare_site "$SITE_B"
  serve
}

cmd="${1:-}"; shift || true
case "$cmd" in
  setup) setup ;;
  sync) copy_modules; site_php "$SITE_B" 'backdrop_flush_all_caches();' >/dev/null; serve ;;
  serve) start_db; serve ;;
  test) run_tests "$@" ;;
  list) list_classes ;;
  stop) stop_servers ;;
  *) sed -n '2,/^set -euo/p' "$0" | sed '$d; s/^# \{0,1\}//'; exit 1 ;;
esac
