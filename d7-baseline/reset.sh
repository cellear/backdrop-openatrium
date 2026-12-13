#!/bin/bash
# Restore the freshly installed D7 baseline database (snapshot from build.sh).
# Usage: d7-baseline/reset.sh
set -euo pipefail
docker exec oad7 bash -c 'gunzip -c /work/fresh.sql.gz | mysql -uoa -poa -h127.0.0.1 openatrium'
docker exec -w /var/www/drupal oad7 drush cc all >/dev/null
echo "Database restored."
