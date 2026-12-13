# media_colorbox: Backdrop port notes

Port of Drupal 7 **media_colorbox 7.x-1.0-rc4+1-dev**, exactly as shipped in
Open Atrium 7.x-2.652 (includes OA's
`media_colorbox_private-file-permission-2087565-1.patch`, see PATCHES.txt).
P1 task 9. The first commit in git is the unmodified D7 source.

## What changed

| D7 | Backdrop |
|---|---|
| Depends on file_entity | Depends on core `file` + `colorbox`. Core File already bridges field formatters to file displays (`file_field_media_colorbox`, `file_field_colorbox_link`), like D7 file_entity. Works with Panopoly's file_entity compat layer and its display chains |
| `media_colorbox/%file/...` access `file_entity_access` | `file_access` (core). The page callback ends the request with `backdrop_exit()` (D7's printed-then-NULL return would get a full page in Backdrop) |
| View-mode recursion guard via `ctools_export_load_object('file_display', ...)` | `_media_colorbox_view_mode_uses_formatter()` reads core's `file_display.TYPE` config, including file_entity chains |
| `hook_form_file_entity_file_display_form_alter()` | `hook_form_file_display_form_alter()` (core form; radio option removed for the default view mode) |
| `hook_form_field_ui_display_overview_form_alter()` | `hook_form_field_ui_display_form_alter()` |
| Variables `media_colorbox_<type>_caption_field_name` | `media_colorbox.settings:caption_fields` (type => field), helper `media_colorbox_caption_field_name()`; `media_colorbox_update_1000()` migrates |
| `colorbox_*` variables in the theme function | `colorbox.settings` config |
| `$items[0]{$name}` string offsets (fatal on PHP 8) | Helper `_media_colorbox_item_caption()` |
| `global $nid` (always reset to 1) | Local `$nid` |
| `Drupal.behaviors`, `$.isFunction`, `.bind()` | `Backdrop.behaviors`, `typeof`, `.on()`. The `cbox_complete` listener is bound once per page (D7 stacked one per attach) |

Bugs fixed while porting (behaviour differs from D7):

- Field formatter elements were keyed by fid; Field API renders by delta, so
  on a node field only items whose delta equalled their fid showed. Keyed by
  delta now.
- The field-edit caption checkbox saved the field as caption even when
  unchecked (D7 tested the form element, not the value).
- `data-mediaColorboxFixedWidth/Height/AudioPlaylist` were read with
  `.data('camelCase')`, which jQuery 3 maps to `data-camel-case`: fixed sizes
  and the audio playlist never applied. Read with `.attr()` now.
- `colorbox_link` with no `$field` (file display bridge) no longer runs the
  field branch (PHP 8 warnings).

## Tests

D7 had none. `MediaColorboxTestCase` (new, 114/0): node file field with the
formatter (link, Colorbox path, gallery, caption, fixed width), Colorbox
callback output and file access, file display bridge on a file view mode
(custom gallery), the default file display can't use the formatter, caption
from a file text field set through the field edit form.

Run: `scripts/test-site.sh test MediaColorboxTestCase`

## Gaps

- `hook_update_7101()` dropped (D7 {file_display} table doesn't exist);
  `hook_update_last_removed()` returns 7101.
- Opening the Colorbox in a browser isn't tested (the colorbox module owns
  that JS); OA uses the formatter in oa_media/oa_wiki/oa_related (P2/P3).
