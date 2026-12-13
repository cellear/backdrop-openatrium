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
- 2026-12-13: A page callback that prints output and returns NULL (D7's way
  to skip page rendering, e.g. JSON autocomplete callbacks) gets a full HTML
  page appended on Backdrop. Call `backdrop_exit()` after printing, or use a
  JSON delivery callback (select2widget).
- 2026-12-13: Backdrop Flag no longer invokes the Flag 2.x `hook_flag($action, ...)`;
  use `hook_flag_flag()` / `hook_flag_unflag()`. `hook_flag_unflag()` runs
  *before* the flagging row is deleted, so `is_flagged()` is still TRUE there
  (trash_flag works around it when rebuilding node grants).
- 2026-12-13: The vendored backdrop-contrib `select2` module turns every
  select and autocomplete textfield into Select2 by default. Elements that set
  up Select2 themselves need class `no-select2`.
- 2026-12-13: Field API fills in default widget/formatter settings only at the
  top level: an instance that sets part of a nested settings array loses the
  other nested defaults. Merge them in code.
- 2026-12-13: jQuery 3 `.data('fooBar')` reads `data-foo-bar`, not
  `data-fooBar` (which HTML lowercases). D7 code with camelCase data
  attributes needs `.attr('data-fooBar')`.
- 2026-12-13: Converting a D7 `hook_views_default_views()` export: run the
  export's PHP (`$view = new view(); ...`) on a Backdrop site with the module
  enabled, `$view->save()`, dump `config('views.view.NAME')->get()` to JSON,
  then add `_config_name`, `module`, `storage: 4`, `core: 0` and ship it in
  the module's `config/` (trash_flag).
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
