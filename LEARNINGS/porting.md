# Porting learnings

See also backdrop-panopoly's LEARNINGS/porting.md; everything there applies.

- 2026-12-13: On Backdrop `node_object_prepare()` requires a `Node` object;
  create it with `entity_create('node', $values)` first (D7 code passes a
  stdClass).
- 2026-12-13: Running the Backdrop test sites next to the D7 baseline: the
  baseline's MariaDB container listens on 3306 (host network), so start the
  local mysqld with `mysqld_safe --port=3307` (socket clients are unaffected)
  and use `PORT_A=8090 PORT_B=8091 scripts/test-site.sh ...`.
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
- 2026-12-13 (theme helpers): Backdrop 1.27+ no longer renders IE
  conditional comments: `backdrop_add_css()` ignores `browsers` and drops
  IE-only items. conditional_styles renders them itself from a `#post_render`
  on the `styles` element.
- 2026-12-13 (theme helpers): D7 modules that add CSS in
  `hook_preprocess_html()` must use `hook_preprocess_page()` on Backdrop
  (no html.tpl.php; page.tpl.php calls `backdrop_get_css()` at render time).
- 2026-12-13 (theme helpers): D7 color math (`_color_unpack`/`_pack` copies)
  throws PHP 8 deprecations: `hexdec('#fff')` (strip the `#`) and implicit
  float→int in `<<` (round first; D7's truncation was also off by one).
- 2026-12-13 (theme helpers): a module that defines hook implementations on
  behalf of other modules (D7 colors' `node_colors_info()` in an include)
  should load those files unconditionally from its .module: checking
  `module_exists()` at load time fails when it is enabled in the same
  `module_enable()` call as the other module, and the menu is built without
  them.
- 2026-12-13 (theme helpers): in SimpleTests, values the child site saved
  aren't visible through the test runner's statics: reset `colorizer_load`-style
  `backdrop_static()` caches and reload config (`backdrop_static_reset('config')`)
  before asserting.
- 2026-12-13 (small UI C): Backdrop's `node_access('create', $type)` also
  needs 'access content'; the `testing` profile doesn't grant it, so test
  users need it explicitly or every create check is FALSE.
- 2026-12-13 (small UI C): menu links saved in code with `customized` 0 to a
  path that has no default menu item (e.g. `filter/tips`, any node path) are
  deleted by the next `menu_rebuild()` / cache flush. Save them with
  `'customized' => 1` (the menu UI does). Matters for og_menu_single/oa_wiki.
- 2026-12-13 (small UI C): fields created in a test's setUp() after Views is
  enabled are missing from Views data until `views_invalidate_cache()` plus
  `backdrop_static_reset()`; a view using them silently drops the handler.
- 2026-12-13 (small UI C): the vendored search_api_facetapi (1.x-1.29.5)
  keys active searches by `facet@searcher` and facet results by facet name,
  not by facet name / field as in D7 1.x: D7 query type plugins built
  against older search_api_facetapi find no results until adapted.
- 2026-12-13 (small UI C): `drupal_sort_weight` exists only in Backdrop's
  D7 compatibility layer and isn't a valid `uasort()` callback name there;
  use `backdrop_sort($array, array('weight' => SORT_NUMERIC))`.
- 2026-12-13 (small UI C): Backdrop core menus only put `class="menu"` on the
  top-level `<ul>`; D7 JS selecting nested `ul.menu` must use descendant
  selectors (`ul.menu li ...`).
