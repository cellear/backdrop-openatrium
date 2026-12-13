# oa_markdown: Backdrop port notes

Port of Drupal 7 **oa_markdown 7.x-2.2** (Open Atrium 7.x-2.652). P3 task 13.
The first commit in git is the unmodified D7 source.

| D7 | Backdrop |
|---|---|
| Features `hook_filter_default_formats()` (oa_markdown.features.filter.inc) | `config/filter.format.markdown.json` (Markdown filter `filter_markdown`, weight -46, no editor) |
| `hook_apps_app_info()` permission `use text format markdown` → administrator | `oa_markdown_install()` grants it to the `administrator` role |
| deps `features`, `markdown` | `filter`, `markdown` (backdrop-contrib markdown 1.x-1.6.2, vendored) |

## Tests

`OaMarkdownTestCase` (new; D7 had none): format installed and enabled,
administrators have the permission, Markdown renders (heading, emphasis,
link), the format is offered on a node form. 24/0.

## Gaps

- As in D7, switching an existing text between Markdown and a WYSIWYG format
  is not handled (the module description warns about it).
