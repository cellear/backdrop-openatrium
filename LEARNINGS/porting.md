# Porting learnings

See also backdrop-panopoly's LEARNINGS/porting.md; everything there applies.

- 2026-12-13: On Backdrop `node_object_prepare()` requires a `Node` object;
  create it with `entity_create('node', $values)` first (D7 code passes a
  stdClass).
- 2026-12-13: Running the Backdrop test sites next to the D7 baseline: the
  baseline's MariaDB container listens on 3306 (host network), so start the
  local mysqld with `mysqld_safe --port=3307` (socket clients are unaffected)
  and use `PORT_A=8090 PORT_B=8091 scripts/test-site.sh ...`.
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
