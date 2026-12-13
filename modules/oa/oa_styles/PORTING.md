# oa_styles: Backdrop port notes

Source: Open Atrium 7.x-2.652, oa_styles 7.x-2.1 (first commit on this
directory is the unmodified D7 code). P3 task 12.

- Panels styles unchanged in behaviour: **Open Atrium Pane**
  (`oa_styles_oa_pane`, region + pane), **Bootstrap Well** (`oa_styles_well`),
  **Bootstrap Menu Styles** (`bootstrap_pane_styles_menus`: tabs, pills,
  buttons, split-button dropdowns, stacked, inverse, wrapper style). The
  `oa_styles_modal` theme hook is unchanged.
- `hook_ctools_plugin_directory()` now answers only for Panels styles (D7
  returned the directory for every owner and plugin type).
- Menu style: D7 appended to `#attributes['class']` as a string; Backdrop
  menu trees may have no class or an array, so `_bootstrap_pane_styles_menus_add_class()`
  handles both. Pane CSS class and the nav classes are now space-separated.
- `oa_styles_oa_pane_style_settings_form()` returned an undefined `$form`
  (PHP 8 warning); returns `array()`.
- `hook_preprocess_flag()`: Backdrop Flag's `$flag_classes` is an array (D7
  built a string from `$flag_classes_array`).
- `drupal_*` → `backdrop_*`. Added `panels` dependency (the plugins are
  Panels styles).
- Exports elsewhere in OA that use these styles now render with them:
  oa_core's `_oa_core_panels_drop_missing_styles()` and oa_panopoly_users'
  `panels_get_style('oa_styles_oa_pane')` check keep working (they only drop
  styles that don't exist).

Tests: `tests/oa_styles.test` (`OaStylesTestCase`, new; D7 had none), site B.
