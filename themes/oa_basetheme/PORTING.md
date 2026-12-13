# oa_basetheme: Backdrop port

Source: oa_basetheme 7.x-2.9 as shipped in openatrium-7.x-2.652-core.tar.gz
(`profiles/openatrium/themes/oa_basetheme`). Ported 2026-12-13 (P1 task 12).

## What changed

- **.info**: `type = theme`, `backdrop = 1.x`. Regions dropped: Backdrop
  themes have none; regions come from the layout (Layout module).
- **Page structure**: Backdrop's `page.tpl.php` is D7's `html.tpl.php`
  (`templates/system/page.tpl.php`). D7 `page.tpl.php`'s chrome (navbar with
  logo, site name, main-menu dropdown, user badge; OA toolbar mini panel;
  space banner; space menu) is now `templates/system/header.tpl.php`, the
  template of Backdrop's "Header block", with variables from
  `oa_basetheme_preprocess_header()`. The OA footer mini panel is added to the
  layout's footer region in `oa_basetheme_preprocess_layout()`. Page title,
  tabs, messages and breadcrumb come from the layout. In Open Atrium the real
  chrome is the Panels Everywhere site template (oa_site_layout, P2); this is
  the fallback D7 also had.
- **OA module hooks are guarded**: toolbar (oa_toolbar), mini panels
  (panels_mini + `oa_layouts.settings` `minipanel_header`/`minipanel_footer`,
  were D7 variables), banner/space menu (oa_core ctools content types;
  per-space switch read from `oa_core.settings` `oa_space_menu_<nid>`, was a
  D7 variable). They render nothing until those modules are ported (P2/P3);
  revisit the config names then.
- **Bootstrap JS**: shipped at `assets/vendor/bootstrap/bootstrap.min.js`
  (3.4.1, MIT). D7 loaded it from netdna.bootstrapcdn.com unless
  bootstrap_library was enabled; that rule stays (library wins when enabled).
- **Colors without colorizer**: D7 relied on the colorizer module to emit
  `colorizer.css`. When colorizer is not enabled, the theme now inlines the
  active theme's `assets/css/colorizer.css` with the default scheme from
  `colorizer.inc` (`_oa_basetheme_default_colorizer_css()`). With colorizer
  (P1 task 11) enabled, colorizer does it as before. `colorizer.inc` is
  unchanged (colorizer's format).
- **CSS**: built from `scss/` with Dart Sass (see `../build/README.md`); D7's
  gulp/bower toolchain, `kits/` and the drush sub-theme generator are dropped.
  `assets/css/backdrop.css` holds Backdrop-only fixes (header block layout,
  admin bar vs Bootstrap `.alert`/list margins).
- **Theme functions** (includes/): `drupal_*` → `backdrop_*`; form overrides
  rebased on Backdrop 1.35's versions (keep `#wrapper_attributes`,
  `#description_display`, `#indentation`, `#label_for`) with OA's Bootstrap
  markup; descriptions via `theme_form_element_description` (+`help-block`);
  table classes via `preprocess_table` plus a `table-responsive` wrapper
  around core's `theme_table()` (D7 copied the whole function); status
  messages keep Backdrop's `messages TYPE` classes next to `alert alert-*`;
  pager passes Backdrop's `fragment`. `classes_array`/`title_attributes_array`
  → `classes`/`title_attributes`. Comment permalink uses `$comment->uri()`.
- **Admin**: compact-mode link and the `user_admin_permissions` override
  dropped (Backdrop has no compact mode and admin pages use Seven).
- **Templates**: ported to Backdrop variables (`implode(' ', $classes)`,
  `backdrop_attributes()`, `$comments` on nodes, `$user_picture`/
  `$title_classes` on comments). Dropped as identical to core/Panels:
  views-view.tpl.php, panels-pane.tpl.php; dropped D8 `.html.twig` leftovers;
  search-block-form.tpl.php became `oa_basetheme_form_search_block_form_alter()`.
  The `oa_basetheme_modal/tabs/grid/alert` theme hooks pointed at a
  `templates/other/` directory D7 never shipped; they now use
  `templates/radix/radix-*.tpl.php`.
- **JS**: `$(window).load()` → `.on('load')` (jQuery 3); radix's hover
  dropdown skips Backdrop's admin bar (`#admin-bar .dropdown`).
- **Panels**: `plugins[panels][layouts|styles]` kept. The D7 directories only
  hold README placeholders; OA's own layouts are in oa_layouts (P2). CTools
  scans these directories for enabled themes (verified on the openatrium site;
  SimpleTest checks the .info keys).

## Gaps

- No OA toolbar/banner/space menu until oa_core/oa_toolbar/oa_layouts exist.
- `oa_basetheme_module_implements_alter()` and `oa_basetheme_element_info_alter()`
  are theme-level alters as in D7; Backdrop only runs them once the theme is
  initialised (same as D7).
- field_slideshow templates kept but untested (module not in the stack).
- Default theme selection in the openatrium profile is P2 task 1.

Tests: `modules/oa/oa_themes_test` (OaThemesTestCase).
