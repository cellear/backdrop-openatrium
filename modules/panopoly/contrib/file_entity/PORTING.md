# file_entity: Backdrop port notes

Port of Drupal 7 **file_entity 7.x-2.30** (the version Panopoly pins), Wave A
task A1 (see `DOC/wave-plan.md`). The first commit in git is the unmodified D7
source; the next commit replaces it with this module.

## Why the module is small

Backdrop core's File module *is* a port of file_entity 7.x-2.x (merged around
Backdrop 1.2–1.14): file types (`file.type.*` config), the `file/add` upload
wizard, `file/%file/manage`, `file/%file/usage`, `file/%file/download`,
file displays (`file_display.*` config), `file_view_file()`,
`hook_file_formatter_info()`, per-type file permissions, the admin file list
(a View at `admin/content/files`) and core's own port of `file_entity.test`
(`core/modules/file/tests/file.test`). It also keeps
`file_entity_access()` and `file_displays_load()` as deprecated wrappers.

So this module keeps only what core lacks and maps the rest onto core.

## What it adds

| Area | D7 file_entity | Here |
|---|---|---|
| API functions core renamed | `file_entity_match_mimetypes()`, `file_entity_get_download_token()`, `file_entity_download_uri()`, `file_entity_type_get_names()`, `file_entity_file_is_local()`, `file_entity_get_filetype_candidates()`, `file_entity_upload_destination_uri()`, `file_entity_get_upload_validators()`, `file_entity_list_permissions()`, `file_entity_permissions_get_configured_types()`, `file_entity_is_page()`, `file_entity_view_mode_label(s)()`, stream wrapper helpers, ... | Thin wrappers over core's `file_*()` equivalents |
| API functions core dropped | `file_uri_to_object()`, `file_type_load_all()`, `file_type_load_multiple()`, `file_type_get_enabled_types()`, `file_type_get_disabled_types()`, `file_type_is_enabled()`, `file_type_is_disabled()`, `file_type_enable()`, `file_type_disable()`, `file_display_new()`, `file_entity_has_file_changed()` | Reimplemented on core file types/config |
| Paths | `file/%file/edit`, `admin/content/file`, `admin/config/media/file-settings` | Edit = core manage form; the other two redirect to `admin/content/files` and `admin/structure/file-types/settings` (query string kept) |
| Form IDs | `file_entity_add_upload`, `file_entity_edit`, `file_entity_delete_form`, ... | `hook_forms()` aliases of core forms, and core forms also run `hook_form_<D7 id>_alter()` (media and Panopoly alter `file_entity_edit`), as do forms whose base form is one of them (media_internet's `media_internet_add_upload`) |
| Image alt / title | `$file->alt` / `$file->title` from `field_file_image_alt_text` / `field_file_image_title_text` (or the `file_entity_alt` / `file_entity_title` token variables); image field items with empty alt/title fall back to the file's | Ported (`hook_file_load()`, `hook_entity_load()`) |
| Upload wizard "Destination" labels | Stream wrapper descriptions ending in a period | Period restored on `file_add_form`'s scheme radios |
| "Teaser" view mode | Custom display settings by default | Same (`hook_entity_info_alter()`); Panopoly offers it as "Quarter Size" in the WYSIWYG |
| File display chain | Per type + view mode, several displays with weight/status; the first formatter that returns something wins; `hook_file_displays_alter()` | Core stores one formatter. New file formatter **`file_entity_chain`** holds the D7 list and runs the D7 loop (including `hook_file_displays_alter()` and MIME checks). Its settings form in core's "Manage file display" UI lists every formatter with enabled/weight/settings |
| `hook_file_default_displays()` (+ `_alter`) | CTools exportables, `MODULE.file_default_displays.inc` | file_entity's own D7 defaults are kept (`file_entity.file_default_displays.inc`, so alters like panopoly_images' find them). Collected (the .inc is loaded too) and written into `file_display.TYPE` config as chains on module enable and cache flush. A display changed after import is left alone (like an overridden exportable); `file_entity_import_default_displays(TRUE)` forces |
| D7-style display lists | `file_displays($type, $view_mode)` | `file_entity_displays()` / `file_entity_displays_save()` (core's `file_displays()` keeps its single-display meaning) |
| Download token | `file/%/download` required `?token=` unless `file_entity_allow_insecure_download` | Core builds tokenized links but never checks the token: this module restores the check (`file.settings:allow_insecure_download` skips it) |
| Views | `link`, `download`, `usage` fields and `schema_type` filter | Ported (classes renamed `views_handler_*_file_entity_*`: core's autoloader already claims `views_handler_field_file_link`, without shipping the file) |
| Tokens | `[file:type:*]`, `[file:download-url]`, `file-type` type | Ported (`file_entity.tokens.inc`). The D7 `file_field` token type (needs contrib token) is not |

Core bugs worked around (also in LEARNINGS):

- `file/%file/download` sends `Content-Disposition` through
  `mime_header_encode()`, which folds long non-ASCII names onto several lines;
  PHP rejects that header. Fixed in `hook_file_download_headers_alter()` with
  an RFC 6266 `filename*`.
- The manage form shows "Authored by" only with the D7 permission
  `administer files`, which Backdrop renamed to `manage files`. The form
  alter grants it to `manage files` too.

## Not ported (core covers it, or nothing in Panopoly uses it)

Admin pages, upload wizard, type CRUD, CTools content types `file_content`/`file_display` and the Panelizer file entity plugin (Panopoly uses neither), `{file_metadata}`, pathauto, search, devel generate, archive upload, CTools
exportables, Features integration, row plugins `file`/`file_rss`, the
`file_field` token type, D7 variables (now `file.settings` config).

## Tests

`tests/file_entity.test` is D7's `file_entity.test` + `file_entity_views.test`
ported, run through the D7 entry points (D7 paths, functions, form IDs).
Where core deliberately changed behavior, assertions follow core's own port
of the same test: permission `administer files` → `manage files` (which also
grants update), file type `label` → `name`, messages (`File: X has been
updated.`, `@type %name was uploaded.`), `files[upload][]` field name, the
admin list is core's View, usage page shows the module name instead of
"(entity not loaded)", attribute overrides land in `#item`. D7's
classification-on-cron test became classification-on-save plus
`file_entity_type_determine()`. Two classes are new:
`FileEntityApiTestCase` (helper functions, form ID aliases, redirects) and
`FileEntityDisplayChainTestCase` (default display import, chain rendering,
settings form), with support module `tests/file_entity_test`.

Run: `scripts/test-site.sh test $(scripts/test-site.sh list | grep ^FileEntity | cut -f1)`
— 15 classes, all pass on Backdrop 1.35.2 / PHP 8.3.

## For other ports

- Declare formatters with core `hook_file_formatter_info()` (same keys as
  D7). View callbacks keep the D7 signature `($file, $display, $langcode)`.
- Keep `hook_file_default_displays()`; enabling the module imports them.
- `file_entity_access()` works (core's deprecated wrapper) but logs a
  deprecation; prefer `file_access()`, which needs a `File` entity.
