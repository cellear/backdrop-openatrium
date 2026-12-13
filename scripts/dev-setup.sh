#!/usr/bin/env bash
# Spin up a throwaway Backdrop site with this profile, for cloud sessions.
# Usage: scripts/dev-setup.sh [backdrop-version] [site-dir]
# Needs PHP 8.x with mysqli/pdo_mysql, git, and MariaDB (installs it via apt
# if missing). Serves the site at http://localhost:8080 (admin / admin).
set -euo pipefail

BACKDROP_VERSION="${1:-1.35.2}"
SITE_DIR="${2:-/opt/backdrop}"
PROFILE_DIR="$(cd "$(dirname "$0")/.." && pwd)"

if ! command -v mysqld >/dev/null; then
  apt-get update -qq
  DEBIAN_FRONTEND=noninteractive apt-get install -y -qq mariadb-server
fi
if ! mysqladmin ping >/dev/null 2>&1; then
  (mysqld_safe >/tmp/mysqld.log 2>&1 &)
  for _ in $(seq 1 30); do mysqladmin ping >/dev/null 2>&1 && break; sleep 1; done
fi
mysql -e "DROP DATABASE IF EXISTS backdrop; CREATE DATABASE backdrop;
  CREATE USER IF NOT EXISTS 'backdrop'@'localhost' IDENTIFIED BY 'backdrop';
  GRANT ALL ON backdrop.* TO 'backdrop'@'localhost';"

rm -rf "$SITE_DIR"
git -c advice.detachedHead=false clone -q --depth 1 --branch "$BACKDROP_VERSION" \
  https://github.com/backdrop/backdrop.git "$SITE_DIR"
mkdir -p "$SITE_DIR/profiles"
ln -s "$PROFILE_DIR" "$SITE_DIR/profiles/openatrium"

cd "$SITE_DIR"
php core/scripts/install.sh openatrium \
  --db-url=mysql://backdrop:backdrop@localhost/backdrop \
  --account-name=admin --account-pass=admin \
  --site-name="Open Atrium dev" --url=http://localhost:8080

echo "Installed. Start a server with:"
echo "  php -S localhost:8080 -t $SITE_DIR $SITE_DIR/profiles/openatrium/scripts/php-router.php"
