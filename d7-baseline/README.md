# Drupal 7 Open Atrium baseline

The reference site for the port: Open Atrium **7.x-2.652** exactly as
drupal.org ships it (the `-core` tarball: Drupal 7.88, Panopoly 1.87, oa_core
2.92, every OA app), installed with the standard install path.

- PHP **7.3.33** + Apache in `devwithlando/php:7.3-apache-4` (Debian packages
  can't be installed from cloud containers; this image already has gd, imagick,
  pdo_mysql, zip, …). PHP 7.4 prints notices on every OA page.
- MariaDB **10.6** in its own container.
- Drush **8.5.0** (Composer install, not the phar: D7's phar guard breaks it).
- dblog enabled, private files in `sites/default/private/files`.

## Use

    d7-baseline/build.sh [workdir]   # ~5 min; default workdir ~/oa-d7
    d7-baseline/run-behat.sh         # all acceptance features (tests/behat)
    d7-baseline/run-behat.sh features/discussion.feature
    d7-baseline/reset.sh             # back to the freshly installed database

Site: http://localhost:8080, admin / admin. Containers: `oad7` (web, repo
mounted at `/repo`, workdir at `/work`), `oadb` (database). Drush:
`docker exec -w /var/www/drupal oad7 drush ...`.

## What build.sh does beyond a plain install

- `drush si openatrium install_from_db_form.quickstart=standard`: the default
  "install from database dump" path crashes under drush si.
- Enables `mod_rewrite` (the image doesn't): without it clean URLs are served
  as Apache 404s that Drupal still renders, so every form POST is lost.
- Re-adds the Search API database indexes to their server and empties
  `search_api_task`: the install leaves them without tables, and every
  indexing run then fails with "important pending server tasks".
- `sendmail_path=/bin/true`; the features capture mail with
  `TestingMailSystem` (scenarios tagged `@mail`).

Expected status-report warnings (from Luke's local site): no Geofield Map API
key, writable settings.php, no update data, three unset e-mail templates.

Last updated: 2026-12-13 by claude
