# panopoly_widgets

**Status:** ported. Provides Panopoly's "Add text", "Add image", "Add file",
"Add links", "Add map", "Add table", "Add video", "Add spotlight",
"Add submenu", "Add content item" and "Add content list" panes for the Panels
IPE, on Backdrop 1.35.2.

Source: Drupal 7 Panopoly `7.x-1.x`, `modules/panopoly/panopoly_widgets`.
The D7 Features exports used for the conversion are kept in `legacy/` for
reference (not loaded).

## What maps where

| Drupal 7 | Backdrop |
|---|---|
| `.info` dependencies | Kept: ctools, fieldable_panels_panes, file, file_entity, image, link, list, media, media_vimeo, media_youtube, menu_block, number, options, page_manager, simple_gmap, tablefield, text, views, views_autocomplete_filters, views_content. Dropped: features, defaultconfig |
| FPP bundles added in `hook_entity_info_alter()` | Pane types `config/fieldable_panels_panes.type.*.json` (so FPP's admin and Field UI pages work); `hook_entity_info_alter()` still adds the pane category, top-level flag and icon |
| Field bases / instances (Features) | `config/field.field.*.json`, `config/field.instance.fieldable_panels_pane.*.json`. Image `min_resolution`/`max_resolution` → `min_dimensions`/`max_dimensions`; spotlight `uri_scheme` fixed to `public` |
| View `panopoly_widgets_general_content` | `config/views.view.panopoly_widgets_general_content.json` (converted with Views; D7 role ids 1/2 in `remember_roles` → `anonymous`/`authenticated`). The `panel_pane` displays come from the views_content port |
| `hook_field_default_field_instances_alter()` (file extensions, Linkit off when Linkit is missing) | `hook_install()` and the settings form submit (`panopoly_widgets_apply_file_extensions()`) |
| Variables `panopoly_widgets_file_extensions`, `_spotlight_pause_play_buttons`, `_spotlight_rotation_time` | Config `panopoly_widgets.settings` |
| Apps "configure" form | `admin/config/panopoly/widgets` |
| defaultconfig permissions | Granted in `hook_install()` to administrator, editor, authenticated and anonymous, filtered to permissions that exist (D7 file_entity names Backdrop core doesn't have are skipped) |
| strongarm `media_wysiwyg_alignment`, `media_wysiwyg_default_render` | `variable_set()` in `hook_install()` (the media port keeps variables) |
| `panopoly_widgets.file_default_displays.inc`, `panopoly_widgets.linkit_profiles.inc` | Unchanged; the file_entity port imports the file displays into core's `file_display.*` config, Linkit loads the profile through CTools |
| `hook_page_build()` adding the spotlight JS to every page | The spotlight formatter attaches its JS and CSS; `panopoly-widgets.js` (an Overlay fix) dropped, Backdrop has no Overlay |
| Submenu: matched the menu title "Main menu"; admin CSS/JS paths `menu-block-admin.css`, `menu-block.js` in the module root | Matches the menu name `main-menu` (Backdrop's title is "Primary navigation"); paths fixed to menu_block's `css/menu-block.admin.css` and `js/menu-block.js` |
| "Add content item" row plugin check (`entity_views_plugin_row_entity_view`) | entity_plus's `entity_plus_views_plugin_row_entity_view` or core's node row plugin |
| `hook_views_default_views_alter()` (language filter when locale is on) | Not ported: default views are config in Backdrop. Add the filter to the View if a multilingual site needs it |
| Spotlight field (`panopoly_widgets.spotlight.inc`) | Same field type, widget and formatter. Image style `panopoly_image_spotlight` (from panopoly_images) falls back to the original image when missing; `theme('image_style')` takes `uri`. The `panopoly_widgets_default_<bundle>_fid` fallback (removed by D7 update 7005) is gone |
| Updates 7001–7026 | Dropped (`hook_update_last_removed()` returns 7026) |

## Fixes in other ports (found here)

- **Panels**: Backdrop has no theme "process" phase, so the IPE "Add new
  pane" categories (e.g. "Reusable Content") were empty. Fixed in Panels by
  the panopoly_magic port (`panels_theme_registry_alter()` runs
  `template_process_panels_add_content_modal()` as a preprocess function).
- **Media** `media_field_formatter_view()`: the large-icon formatter passed
  `(object) $item` to `file_icon_path()`, which requires a `File`; the media
  browser's Library tab returned a 500 as soon as a non-image file existed.
- **Media** `hook_library()` → `hook_library_info()` (same change as the
  wysiwyg media button branch): without it the media browser never opens.

## Tests

`tests/panopoly_widgets.test`, 3 classes under the `testing` profile with
`setUp('panopoly_widgets')`:

- `PanopolyWidgetsInstallTestCase`: pane types, fields, View, settings form,
  permissions, Linkit profile, file displays, CTools subtypes.
- `PanopolyWidgetsRenderTestCase`: spotlight slides (and "Image field is
  required"), image link, links/map/text, table form, panes whose required
  file is gone.
- `PanopolyWidgetsContentTestCase`: "Add content item" title → node ID,
  "Add content list", submenu maximum expanded depth.

Browser check (Playwright, panopoly profile site, Panels IPE on a Landing
Page): every widget was added, saved and rendered: text, links, map, table,
file (media browser upload), image (with and without link), spotlight,
submenu, content list, content item, a reusable text widget placed on a
second page and changed while adding, and the video widget's media browser
"Web" tab (YouTube/Vimeo are blocked in the cloud, so no video was added).

## Left for other modules / the Behat run

- **panopoly_test** provides `panopoly_test_landing_page`, used by "I am
  viewing a landing page" in every widget feature.
- **panopoly_magic** renames the IPE "Finish" button to "Add", adds
  `widget_title`, the "Display Type"/view mode radios, live preview, and
  moves `admin_title` into the reusable fieldset (reusable_widgets.feature).
- **panopoly_images**: image styles (`panopoly_image_full`, `_spotlight`,
  `_video`, ...) and the "Crop" step in the media browser.
- The features expect a "Destination" step with "Public local files served by
  the webserver." in the upload wizard. Backdrop (like D7) skips that step
  when only one file scheme exists, so it appears only once a private file
  path is configured.
- submenu_widget.feature selects `<Main menu>` in the node form's menu
  parent; Backdrop's main menu is titled "Primary navigation".

Last updated: 2026-12-12 by claude
