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
- 2026-12-13: Backdrop's `_field_write_instance()` keeps only the top-level
  instance keys in `field_defaults_instance()`. D7 modules that add their own
  top-level instance keys (reference_option_limit's `options_limit*`) lose them
  silently on save; store them in `$instance['settings']` instead.
- 2026-12-13: D7 `node_type_form_submit()` saved every extra form value as a
  `{key}_{type}` variable; Backdrop's only saves keys already in
  `$type->settings`. Modules that add fields to the node type form (fasttoggle)
  need their own submit handler.
- 2026-12-13: Modules with runtime-built variable names (fasttoggle) port
  easily by keeping the D7 names as keys of one config file behind a tiny
  get/set/del helper; `system_settings_form()` with `#config` then saves them.
- 2026-12-13: In a SimpleTest, Views data from modules enabled in `setUp()` is
  missing in the test runner process until `module_implements_reset();
  views_include_handlers(TRUE); views_invalidate_cache();`. A Views handler
  that calls helpers in its module's `.views.inc` must include that file
  itself: Backdrop loads it only while building Views data.
- 2026-12-13: `ajax_render()` prepends a `settings` command, so check AJAX
  responses by searching the commands, not `$commands[0]`.
- 2026-12-13: The full `scripts/test-site.sh test` run on this repo includes
  vendored projects whose tests already fail (comment_alter, conditional_fields,
  feeds, entityreference_prepopulate); pass class names to run what you touch.
