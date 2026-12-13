# D7 Open Atrium baseline learnings

- 2026-12-13: PHP 7.3 isn't installable in cloud containers (deb.debian.org
  and Launchpad PPAs blocked). `devwithlando/php:7.3-apache-4` from Docker Hub
  has PHP 7.3.33 with every extension D7 needs.
- 2026-12-13: That image doesn't enable mod_rewrite. Symptom: `/user/login`
  renders but returns 404 and login POSTs are silently dropped; `?q=user/login`
  works. `a2enmod rewrite` fixes it.
- 2026-12-13: drush.phar 8.5 + D7.88: `drush scr` dies at shutdown with
  "Unexpected file extension in phar://..." (D7's phar stream-wrapper guard).
  Install Drush with Composer instead.
- 2026-12-13: OA's standard install leaves Search API's database indexes
  without tables and queues failing deleteItems tasks; indexing then throws
  "important pending server tasks could not be performed". Re-add the indexes
  to the server and empty search_api_task (build.sh does it).
- 2026-12-13: Behat (drupal-extension 4.0.1) takes one path argument; to run a
  few features, loop. Its MailContext throws "not yet implemented for Drupal 7";
  FeatureContext captures mail with TestingMailSystem itself.
- 2026-12-13: In OA, `node/add/<type>?og_group_ref=<nid>` is 403 for
  non-admins until the space has been visited (space context comes from the
  session/URL, not the query string).
- 2026-12-13: Deleting the test users at scenario end (Drupal Extension's
  cleanup) also deletes everything they authored, so UI-created test content
  doesn't pile up.
