# TableField: Backdrop port of 7.x-3.6

Source: drupal.org tablefield 7.x-3.6, plus the two patches Panopoly's
`panopoly_widgets.make` applies (copies in `patches/`):

- 3128030 `tablefield-header-orientation-3128030-5.patch`
- 3137640 `tablefield-7008-fix-3137640-2.patch`

Why not backdrop-contrib/tablefield: that is the 2.x line. Panopoly's
`table_widget.feature` fills in the 3.x widget structure
(`FIELD[und][0][tablefield][tabledata][row_N][col_N]`,
`[tablefield][rebuild][count_cols|count_rows]`, "Header orientation",
"Rebuild Table").

## Changes

- `.info`: `backdrop = 1.x`, `type = module`.
- `drupal_*()` calls renamed to `backdrop_*()`; `misc/tableheader.js` is
  `core/misc/tableheader.js`; `drupal_sort_weight` (deprecated in Backdrop)
  replaced by a local `_tablefield_sort_weight()`.
- Variables `tablefield_csv_separator` and `tablefield_detect_encodings`
  moved to config `tablefield.settings` (`config/tablefield.settings.json`,
  `hook_config_info()`, settings form uses `#config`). `tablefield_update_1000()`
  migrates the D7 variables.
- `_tablefield_entity_access()` uses core `entity_access()` (FPP keeps its
  own access function).
- `entity_load()` with an id array is `entity_load_multiple()`.
- `hook_custom_theme()` reads the admin theme from `system.core` config.
- `tablefield_field_widget_form_validate()` had the wrong `#element_validate`
  signature (`&$form, &$form_state, &$element`); now
  `($element, &$form_state, $form)`. PHP 8 warned on every submit.
- D7 updates 7000-7008 removed; `hook_update_last_removed()` returns 7008, so
  a D7 site must be on 3.6 with its updates run before upgrading.

## Tests

D7 3.6 ships no tests. `tests/tablefield.test` (`TableFieldWidgetTestCase`)
covers the widget form structure Panopoly's Behat feature uses, save and
render, non-JS and AJAX "Rebuild Table", header orientation Vertical/Both,
paste import, CSV export (with config separator) and export access.

Run: `scripts/test-site.sh test TableFieldWidgetTestCase` (site B).

## Not done

- Views integration: 3.6 has none beyond the field itself.
- CSV upload import is untested (paste import is tested; both use the same
  rebuild path).
- PHP 8 cleanup beyond the warning above is deferred, as for the whole project.
