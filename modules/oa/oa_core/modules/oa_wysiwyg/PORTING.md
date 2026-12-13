# oa_wysiwyg: Backdrop port notes

Source: oa_core 7.x-2.92 (first commit is the unmodified D7 code).

D7 used features_override on Panopoly's `panopoly_wysiwyg_text` format and
TinyMCE profile. Panopoly's Backdrop port puts core CKEditor 5 on that format
(modules/panopoly/panopoly_wysiwyg/README.md), so the overrides map to:

| D7 override | Backdrop |
|---|---|
| TinyMCE `table` / `tablecontrols` button | `insertTable` appended to the toolbar (end of row 2, as D7 appended it) and `<table> <thead> <tbody> <tfoot> <tr> <th> <td> <caption>` added to "Limit allowed HTML tags", in `oa_wysiwyg_apply_format_settings()` (run at install, idempotent) |
| TinyMCE `advlist` (list style picker) | `hook_ckeditor5_config_alter()` turns on CKEditor 5 list styles for that format with `useAttribute`, so styles are stored as `<ol type="a">` |
| wysiwyg_filter `valid_elements`: `style` on most tags; `border`, `border-color`, `border-style`, `background-color`, `list-style-type` styles | Not carried over. Backdrop's filter_html always strips `style` (Panopoly's legacy-markup filter adds back only alignment/indent/underline/strike). That is why list styles use the `type` attribute. Table border/background colors from CKEditor's table properties are dropped on save. `class` attributes are kept by core already. |
| dependency features_override | dropped |

Uninstalling oa_wysiwyg leaves the format as it is.

Tests: `OaWysiwygTestCase` (format config, idempotence, CKEditor config,
filtered output keeps tables and `<ol type>`, settings on the node form).
Checked in Chromium on node/add/oa-space: Table button shows, the list
buttons get style dropdowns, no JS errors.
