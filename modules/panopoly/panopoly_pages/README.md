# panopoly_pages

**Status:** ported. Installs with the `panopoly` profile on Backdrop 1.35.2
and provides the **Content Page** (`panopoly_page`) and **Landing Page**
(`panopoly_landing_page`) content types.

Source: Drupal 7 Panopoly `7.x-1.x`, `modules/panopoly/panopoly_pages`.

## What maps where

| Drupal 7 | Backdrop |
|---|---|
| `.info` dependencies | Kept: ctools, image, list, options, page_manager, panelizer, panopoly_core, taxonomy, text (+ node, path). Dropped: features, strongarm, defaultconfig; menu_block (no code here uses it) |
| `hook_node_info()` | `config/node.type.*.json` |
| Field bases `body`, `field_featured_categories`, `field_featured_status` | `config/field.field.*.json` (not overwritten if they already exist). `field_featured_image` comes from panopoly_core |
| Field instances on `panopoly_page` | `config/field.instance.node.panopoly_page.*.json`. Image settings `min_resolution`/`max_resolution` renamed to Backdrop's `min_dimensions`/`max_dimensions`. The manualcrop widget settings are kept for when manualcrop lands |
| `field_bundle_settings_node__panopoly_page` | `config/field.bundle.node.panopoly_page.json` |
| `node_options_*`, `node_preview_*`, `node_submitted_*`, `menu_options_*`, `menu_parent_*` | `settings` in the node type config |
| `pathauto_node_panopoly_landing_page_pattern` | `path.settings` `node_panopoly_landing_page_pattern`, set in `hook_install()` |
| (Content Page used pathauto's global `content/[node:title]`) | `node_panopoly_page_pattern` = `content/[node:title]`, because Backdrop's global default is `[node:content-type]/[node:title]` |
| `panelizer_*` strongarm variables | Applied from `legacy/panopoly_pages.strongarm.inc` in `hook_install()` (the Panelizer port still uses variables) |
| Panelizer defaults (`panopoly_pages.panelizer.inc`) | Unchanged D7 export, loaded via `hook_ctools_plugin_api()` |
| Page Manager handler `node_edit_panel_context_landing_page` (`panopoly_pages.pages_default.inc`) | Unchanged D7 export |
| defaultconfig permissions + Panelizer permissions from `hook_modules_enabled()` | Granted to `administrator` and `editor` in `hook_install()` |
| IPE button alter for landing pages | Kept (`panopoly_pages_form_panels_ipe_edit_control_form_alter()`) |
| `date_popup_authored_*`, `save_continue_panopoly_page` | Dropped (modules not used on Backdrop) |
| Updates 7101–7102 | Dropped (`hook_update_last_removed()` returns 7102) |

## Waiting on other ports

- **Layouts / menu_block:** radix_layouts, panopoly_theme and menu_block
  are on main now; on the profile site Content Pages render in
  `radix_bryant` and the Landing Page edit form uses the `boxton` handler.
  Without the layout, Panels would render only the title.
- **"Editor" select.** The features pick the `plain_text` format in the
  "Editor" select; that select and the formats come from panopoly_wysiwyg.
- **`featured` view mode** comes from panopoly_theme.

## Tests

`tests/panopoly_pages.test` (`PanopolyPagesTestCase`) follows
`contentpage.feature` and `landingpage.feature` (including the featured image
too-small / alt-text scenarios) and checks the converted exports, aliases,
permissions and Panelizer defaults. It runs under the `testing` profile with
`setUp('panopoly_pages')`, because the `panopoly` profile's dependencies are
not resolved by SimpleTest (see LEARNINGS/porting.md). The profile install
itself is checked by `scripts/test-site.sh setup`.
