# Porting learnings

See also backdrop-panopoly's LEARNINGS/porting.md; everything there applies.

- 2026-12-13: On Backdrop `node_object_prepare()` requires a `Node` object;
  create it with `entity_create('node', $values)` first (D7 code passes a
  stdClass).
- 2026-12-13: Running the Backdrop test sites next to the D7 baseline: the
  baseline's MariaDB container listens on 3306 (host network), so start the
  local mysqld with `mysqld_safe --port=3307` (socket clients are unaffected)
  and use `PORT_A=8090 PORT_B=8091 scripts/test-site.sh ...`.
- 2026-12-13: Backdrop vocabularies are config with no numeric ID. D7 modules
  that store or key by `vid` (og_vocab) should use the machine name; terms
  carry it in `$term->vocabulary`, and `TaxonomyVocabulary` isn't an entity,
  so use `hook_taxonomy_vocabulary_delete()`, not `hook_entity_delete()`.
- 2026-12-13: Backdrop's taxonomy admin pages and forms check site-wide
  permissions (`edit terms in X`, `administer taxonomy`) inside the page code,
  so changing a menu item's access callback isn't enough for group admins.
  og_vocab wraps the page callback and adds the permissions to
  `backdrop_static('user_access')` for that request.
- 2026-12-13: `og_context('node', $node)` doesn't set the context a later
  `og_context()` returns: OG (D7 2.x and Backdrop) caches it per group ID.
  In tests, set context with a `hook_og_context_negotiation_info()` provider
  enabled by `og_context_negotiation_set()`.
- 2026-12-13: Backdrop's test runner runs as user 1 in the test process (like
  D7), so `og_user_access()`/`user_access()` calls made directly in a test
  method pass for any permission unless you swap `$GLOBALS['user']`.
- 2026-12-13: Backdrop's `_menu_parents_recurse()` ignores the `$indent`
  passed for deeper levels (always appends `· `); D7 code that passes its own
  indent and checks option titles needs a local copy (og_menu_single did).
- 2026-12-13: Backdrop saves extra node type form values only if the key
  exists in `$type->settings`: declare them in `hook_node_type_load()` (default
  NULL works) instead of D7's `variable_set($key . '_' . $type)`.
- 2026-12-13: OG group admin overview is `node/<nid>/group`, not
  `group/node/<nid>/admin` (that prefix is only for sub-pages).
- 2026-12-13: PHP 8: D7 `$x = FALSE; $x['a'][] = ...` raises "Automatic
  conversion of false to array is deprecated", which SimpleTest reports as an
  exception. Build the array explicitly.
- 2026-12-13 (theme port): Backdrop SimpleTest only discovers `*.tests.info`
  in module directories, so theme tests live in a hidden test module
  (`modules/oa/oa_themes_test`). CTools' `_ctools_list_themes()` caches the
  enabled themes in a plain `static`, so a test that enables themes in setUp()
  can't see their Panels plugin dirs via `ctools_plugin_get_directories()`.
- 2026-12-13 (theme port): D7 themes' gulp-sass-glob imports
  (`@import "dir/**/*";`) need expanding before Dart Sass;
  `themes/build/build-css.sh` does it. Bootstrap 3 CSS clashes with Backdrop's
  admin bar (`a.alert` badge, `ul` margins, Radix hover-dropdown JS on its
  `.dropdown` lists): fixed in oa_basetheme's backdrop.css / radix.script.js.
- 2026-12-13 (theme port): with Bartik's replacement, `user/login` renders in
  the admin theme (Seven) on the openatrium profile, so front-end theme tests
  must use another page.
