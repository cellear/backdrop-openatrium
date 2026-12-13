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
- 2026-12-13: Backdrop runs `hook_entity_delete()` after the entity's rows
  are deleted (D7 ran it before), so the deleted entity can't be loaded from
  the hook. D7 code that counts "still loadable references" there is off by
  one (found porting message's delete-on-reference cleanup).
- 2026-12-13: `scripts/php-router.php` used to overwrite `?q=` on `/`, so
  Backdrop's machine-name JS (`/?q=system/transliterate/...`) got the front
  page and machine names failed validation ("cannot be longer than 64
  characters"). Fixed; backdrop-panopoly's router has the same bug.
- 2026-12-13: D7 Entity API exportables port cleanly to Entity Plus's
  `EntityPlusControllerExportable`: `hook_default_<type>()` still works and
  defaults are created on module enable. In a module's own `hook_install()`
  call `entity_plus_defaults_rebuild(array('<type>'))` first if you need its
  default entities (e.g. as bundles for field instances).
- 2026-12-13: Converting a D7 views_default export to Backdrop config: include
  the .inc on a bootstrapped Backdrop site, `unset($view->core,
  $view->api_version, $view->disabled)`, set `$view->module`, `$view->save()`,
  and export `config('views.view.<name>')->get()` to the module's config/.
- 2026-12-13: SimpleTest setUp() on Backdrop runs cron once after installing
  (`backdrop_cron_run()`, as install.php does). Modules that record a
  "last run" time in cron (message_digest) look as if they already ran;
  reset that state in the test before calling the cron hook.
- 2026-12-13: Backdrop's test reporter strips HTML from assertion messages,
  so `<p>text</p>` shows as `text`. Rendered output from the `plain_text`
  format is wrapped in `<p>`; compare with `strip_tags()`.
- 2026-12-13: Backdrop's flag has no `fid`: `{flagging}` and `{flag_counts}`
  key on `flag_name`, flags are config, `import_roles`/`show_on_page` in
  default flags are ignored (use permissions and `show_in_links`).
- 2026-12-13: PHP 8.2+ flags `$this->foo = ...` in test setUp() as a
  deprecated dynamic property (counted as a test exception); declare the
  properties on the test class.
