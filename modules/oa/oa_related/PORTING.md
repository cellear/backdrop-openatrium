# oa_related: Backdrop port notes

Port of Drupal 7 **oa_related 7.x-2.15** (Open Atrium 7.x-2.652). P3 task 13.
The first commit in git is the unmodified D7 source. The D7 Features
exports (field bases/instances, views) are kept in `legacy/` for reference;
nothing loads them.

oa_related adds a `field_oa_related` paragraphs field to OA content types,
with four paragraph bundles (Related Content, Media Gallery, Snippet, Text),
OA layouts for them, the "Referenced From" and "Attached Files" panes and the
references dialog search view.

## What changed

| D7 | Backdrop |
|---|---|
| Features: `hook_paragraphs_info()` | `config/paragraphs.type.*.json` (Backdrop paragraphs bundles are config) |
| Features field bases/instances | `config/field.field.*`, `config/field.instance.paragraphs_item.*` (converted by creating them from the D7 export on Backdrop and exporting). `field_oa_media` (base) stays in oa_core |
| `oa_related.views_default.inc` | `config/views.view.open_atrium_references_search.json` |
| Features Template (`hook_features_template_info()`, `features_template_revert()`) puts `field_oa_related` on the types from `hook_oa_related_allowed_default()` / the `oa_related_allowed_types` setting | `oa_related_sync_instances()`: on install, `hook_modules_enabled()`, `hook_node_type_insert()` and the settings form submit. Template unchanged (`oa_related_field_default_field_instances_template()`) |
| (D7: oa_comment's Features Template revert) | `oa_related_install()` and the settings submit also call `oa_comment_sync_related_instances()` when oa_comment is enabled, so comments of open-comment types get `field_oa_related` |
| `variable_get('oa_related_allowed_types' / 'oa_related_paragraph_bundles')` | `config oa_related.settings` (same keys; NULL = defaults) |
| `hook_preprocess_entity()` for paragraphs | `hook_preprocess_paragraphs_item()`; render templates' `base hook` is `paragraphs_item`, and they print `$classes_array` / `backdrop_attributes()` |
| Per-bundle paragraph *form* templates (`oa-related-paragraphs-<bundle>-form.tpl.php`) and their preprocess functions | dropped: written for the D7 paragraphs widget, whose element structure differs. `hook_paragraphs_field_widget_form_alter()` keeps the wording ("Text" instead of "Paragraph type: Text", "Remove Text") and the add buttons keep their icons |
| `(object) $item` file arrays, `$item['entity']` from formatters | `_oa_related_item_file()` (File entity, needed by `file_icon_url()`), `_oa_related_item_entity()` (loads the target if no formatter prepared it) |
| deps `features`, `features_template` | dropped; added `entity_plus` and `media_colorbox` (Media Gallery display; D7 had it excluded from the Features deps but used it) |

D7 bugs fixed:

- `oa_related_template_modules_enabled()` was never invoked (not a hook
  name); now `oa_related_modules_enabled()`.
- The settings form discarded `drupal_map_assoc()`'s result, so no default
  type was checked; and saving it dropped the types the form doesn't list
  (it lists group content types only, so `oa_space` until oa_subspaces).
  Unlisted types now keep their setting.
- `oa_related_get_paragraph_field_info()` read a cache entry it never wrote.

## Tests

`OaRelatedTestCase` (new; D7 had none, no acceptance feature): bundles,
fields and layout options, the field on spaces and sections (oa_core's
defaults), the settings form adding/removing the field and allowed bundles,
text (Callout) and related content (list) paragraphs rendering on the space
page, the "Referenced From" pane, adding a Text paragraph with the widget
(AJAX) and saving. 109/0.

## Gaps

- Snippet "lock revision" relied on OA's patched entityreference with
  revision IDs; Backdrop's entityreference has none, so the presave hook is
  a no-op and snippets always show the current revision.
- Media Gallery, Snippet, table/preview/full layouts and the "Attached
  Files" pane are ported but only covered by their rendering code paths,
  not by tests (they need oa_media/oa_wiki content, tasks 3 and 5).
- `hook_default_search_api_index_alter()` only affects indexes defined in
  code; oa_search (task 10) should add the paragraph fields to its index
  config.
- Without JavaScript the paragraph add buttons don't work (paragraphs
  itself needs AJAX in button mode).
