#!/bin/bash
# Build and install the Drupal 7 Open Atrium baseline in Docker.
#
# Usage: d7-baseline/build.sh [workdir]     (default workdir: ~/oa-d7)
#
# Result: Open Atrium 7.x-2.652 (drupal.org "-core" tarball: Drupal 7.88 +
# Panopoly 1.87 + all OA apps, nothing else) on PHP 7.3.33 / Apache /
# MariaDB 10.6 / Drush 8.5, served at http://localhost:8080 (admin/admin),
# with dblog enabled. The repo is mounted at /repo in the web container so the
# acceptance features (tests/behat) run there: d7-baseline/run-behat.sh.
# Containers use --network host so they share the host's egress proxy.
set -euo pipefail

HERE=$(cd "$(dirname "$0")" && pwd)
REPO=$(cd "$HERE/.." && pwd)
WORK=${1:-$HOME/oa-d7}
OA_VERSION=${OA_VERSION:-7.x-2.652}
mkdir -p "$WORK"

# 0. Docker daemon (cloud containers don't start it).
if ! docker info >/dev/null 2>&1; then
  (dockerd >/tmp/dockerd.log 2>&1 &)
  until docker info >/dev/null 2>&1; do sleep 1; done
fi

# 1. Image: PHP 7.3 + Apache + Drush 8.5 (see Dockerfile).
if [ -f /root/.ccr/ca-bundle.crt ]; then cp /root/.ccr/ca-bundle.crt "$HERE/.proxy-ca.crt"; else : > "$HERE/.proxy-ca.crt"; fi
docker build --network host -t oa-d7 "$HERE"

# 2. Code: the full drupal.org release, unpatched.
if [ ! -f "$WORK/drupal/index.php" ]; then
  curl -sSfL -o "$WORK/openatrium.tar.gz" "https://ftp.drupal.org/files/projects/openatrium-$OA_VERSION-core.tar.gz"
  tar xzf "$WORK/openatrium.tar.gz" -C "$WORK"
  mv "$WORK/openatrium-$OA_VERSION" "$WORK/drupal"
fi

# 3. Containers: MariaDB 10.6 + web.
docker rm -f oadb oad7 >/dev/null 2>&1 || true
docker run -d --name oadb --network host -e MARIADB_ROOT_PASSWORD=root \
  -e MARIADB_DATABASE=openatrium -e MARIADB_USER=oa -e MARIADB_PASSWORD=oa \
  mariadb:10.6 --max-allowed-packet=256M >/dev/null
docker run -d --name oad7 --network host \
  -e HTTPS_PROXY="${HTTPS_PROXY:-}" -e https_proxy="${HTTPS_PROXY:-}" -e NO_PROXY=localhost,127.0.0.1 \
  -v "$WORK/drupal:/var/www/drupal" -v "$WORK:/work" -v "$REPO:/repo" oa-d7 >/dev/null
until docker exec oadb mariadb -uoa -poa -h127.0.0.1 -e 'select 1' openatrium >/dev/null 2>&1; do sleep 1; done
X="docker exec -w /var/www/drupal oad7"

# 4. Install. The default "install from database dump" crashes under drush si
# (PDOException 1103 Incorrect table name ''), so use the standard install.
$X bash -c '
  set -e
  mkdir -p sites/default/private/files sites/default/private/temp
  drush si openatrium install_from_db_form.quickstart=standard -y \
    --db-url=mysql://oa:oa@127.0.0.1/openatrium --account-pass=admin --site-name="Open Atrium"
  drush en -y dblog
  drush vset -y file_private_path sites/default/private/files
  drush vset -y file_temporary_path sites/default/private/temp
  # The install leaves the Search API database indexes without their tables
  # and a queue of failing tasks (also for the disabled Solr server); every
  # indexing run then fails. Re-add the indexes to the server.
  drush sqlq "DELETE FROM search_api_task"
  drush ev "\$s = search_api_server_load(\"database_server\"); foreach (array(\"user_index\", \"database_node_index\") as \$n) { \$i = search_api_index_load(\$n); \$s->removeIndex(\$i); \$s->addIndex(\$i); \$i->reindex(); }"
  drush cc all
  chown -R www-data sites/default/files sites/default/private
'

# 5. Snapshot for d7-baseline/reset.sh.
$X bash -c 'mysqldump -uoa -poa -h127.0.0.1 openatrium | gzip > /work/fresh.sql.gz'

# 6. Behat.
docker exec -w /repo/tests/behat -e COMPOSER_ALLOW_SUPERUSER=1 oad7 composer install --no-interaction

echo "Done: http://localhost:8080 (admin/admin). Run the features with d7-baseline/run-behat.sh"
