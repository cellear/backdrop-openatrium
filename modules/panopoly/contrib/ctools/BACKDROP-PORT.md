# CTools: Backdrop port notes

Source: CTools 7.x-1.19 (the version Panopoly 7.x-1.x pins) plus Panopoly's
two patches (#1910608 views_content keyword substitution, #1000146
views_panes more link text). Target: Backdrop 1.35.x.

## Included

- `ctools` (plugins, contexts, object cache, modal/AJAX, export/export_ui,
  CSS cache, math expressions, wizard, content types, access, etc.)
- `page_manager`
- `views_content`
- Test modules: `ctools_plugin_test`, `ctools_export_test`, `views_content_test`

## Left out for now (not needed by Panopoly core)

bulk_export, ctools_access_ruleset, ctools_ajax_sample, ctools_custom_content,
ctools_plugin_example, stylizer (module; `includes/stylizer.inc` is kept),
term_depth, drush integration.

## What changed for Backdrop

- `.info`: `backdrop = 1.x`, `type = module`; `files[]` removed.
- Classes autoload through `hook_autoload_info()` (ctools, views_content).
- **Plugin classes**: D7 fed plugin class files to the registry
  (`hook_registry_files_alter`). Backdrop has none, so ctools registers an
  `spl_autoload_register()` autoloader (`ctools_plugin_class_autoload()`) backed
  by a cached class map (`ctools_plugin_class_map()` in `includes/registry.inc`),
  and `ctools_plugin_get_class()` also loads the class file directly.
  Downstream modules (Panels etc.) get their plugin classes autoloaded the same
  way, as long as the files follow CTools' `Class.class.php` / `file` conventions.
- **CSS cache**: Backdrop picks cache backends from settings, so ctools.module
  sets `$settings['cache_class_ctools_css'] = 'CToolsCssCache'` unless
  settings.php already does; the class now extends `BackdropNullCache` and only
  `flush()` deletes generated CSS (not cron).
- Updates 6xxx and 7000 removed (`hook_update_last_removed()` = 7000).
- Removed D7 APIs replaced: `field_info_field_by_id()` → `field_info_field()`,
  `locale_language_list()` → `language_list(TRUE, TRUE)`, `language_types()` →
  `language_types_info()`, `_comment_per_page()` → literal list,
  `menu_main_menu()`/`menu_secondary_menu()` → `menu_navigation_links('main-menu'/'user-menu')`,
  language objects and nodes `->language` → `->langcode`,
  `drupal_json()` → `backdrop_json_output()`, `entity_load_single()` →
  `entity_load()`, `views_add_block_contextual_links()` →
  `views_add_contextual_links()`, `_user_categories()` guarded.
- views_content_test's default view converted to a config file
  (`tests/modules/config/views.view.views_content_more_link.json`).
- Tests: `*.tests.info` files; `$this->drupal*()` → `$this->backdrop*()`.
  Backdrop-specific test adjustments, each marked "Backdrop port" in a comment:
  role keys are machine names (ctools.test), head_links creates a `page` type
  and a node without an automatic alias, views_content test rebuilds Views
  plugin caches after enabling modules in-process.
- PHP 8 items that the tests hit (the container runs PHP 8.3):
  `#[\AllowDynamicProperties]` on ctools classes, an optional-before-required
  parameter, `preg_match()` on NULL, numeric comparison in
  `ctools_context_next_id()`. No wider PHP 8 sweep yet.

## Known gaps / not verified

- Only code paths covered by the SimpleTests and a smoke test of
  `admin/structure/pages` were exercised. Many content type, access and
  relationship plugins reference D7 assumptions (e.g. `$node->langcode`,
  numeric role IDs, D7 blocks table) and will need fixes as Panels/Panopoly
  hit them.
- Backdrop core Layout overlaps with Page Manager (both override paths such as
  `node/%node`); running both on the same path is untested.

## Running the tests

The testing profile can't see modules inside the panopoly profile, and a module
present twice makes run-tests.sh reject its test list. Use a separate Backdrop
site with `modules/ctools` symlinked to this folder, served with a router
script for `php -S` (single-segment clean URLs break otherwise), then:

    php core/scripts/run-tests.sh --php /usr/bin/php --url http://localhost:8081 \
      --concurrency 8 --class CtoolsContextIDTestCase,...   # see ctools.tests.info

Result 2026-12-12: 15/15 test classes pass, 430 assertions, 0 fails, 0 exceptions.
