# Menu Block: Backdrop port notes

Ported from Drupal 7 menu_block 7.x-2.8
(ftp.drupal.org/files/projects/menu_block-7.x-2.8.tar.gz). No backdrop-contrib
port exists. Panopoly uses it through the `menu_tree` CTools content type
(panes in panopoly_pages / panopoly_test) and `hook_menu_block_tree_alter()`
(panopoly_widgets).

## What changed

- **Blocks are Layout blocks.** One configurable block, "Menu block"
  (delta `menu_block`); each block instance keeps its settings in the layout.
  D7's "Add menu block" / delete pages, `menu_block_ids` and the
  `menu_block_DELTA_*` variables are gone. `hook_block_save()` normalizes the
  settings (derives `menu_name` / `parent_mlid` from `parent`, stores `follow`
  as `active`/`child`, drops form-only keys). Blocks from
  `hook_menu_block_blocks()` are still offered as read-only blocks.
- `menu_block_get_config($delta, $settings)` takes the instance settings as a
  second argument. Exported (code) configuration wins over them, as in D7.
- **Config:** `menu_block.settings` holds `menu_order`.
  `menu_block_suppress_core` was dropped (it only hid blocks on D7's block admin
  page). `menu_block_update_1000()` moves the D7 variables over; D7 block
  placements must be re-created in a layout.
- The settings form is nested under `block_settings` in Layout, so `#states`
  selectors and the `follow`/`parent` validators are parent-aware.
- `menu_block_tree_output()` sets `#depth` (Backdrop's
  `template_preprocess_menu_tree()` requires it).
- `menu_block_clean_css_identifier()` is a copy of D7's cleaner: Backdrop's
  version turns a leading digit into `_`, which would change `parent-mlid-0`.
- The menu form's "include in the menu selected by the page" checkbox is saved
  by a submit handler: Backdrop's `menu_save()` strips unknown keys, so
  `hook_menu_insert/update()` never see it.
- Contextual links: `hook_block_view_alter()` (invoked by the Layout renderer)
  and the CTools content type both use `menu_block_add_contextual_links()`.
- Not ported: `menu_block_export` (Features exporter), block/node table cleanup
  on delete.
- JS: `Backdrop.behaviors`, `.length`/`.on()` instead of `.size()`/`.bind()`.

## Tests

D7 menu_block had no tests. `tests/menu_block.test` adds 4 classes (tree
options, Layout block UI, API/settings, CTools content type) with a
`menu_block_test` helper module. Run with
`scripts/test-site.sh test MenuBlockTreeTestCase MenuBlockLayoutTestCase MenuBlockApiTestCase MenuBlockCtoolsTestCase`.
