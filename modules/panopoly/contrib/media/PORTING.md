# Media 7.x-2.27 → Backdrop port notes

Source: D7 `media` 7.x-2.27 (drupal.org). Wave A task A2. Ported submodules:
`media_internet`, `media_wysiwyg`. Tests: 18 SimpleTest classes, all pass on
Backdrop 1.35.2 (PHP 8.3).

## Not ported (dropped from the tree)

| D7 piece | Why |
|---|---|
| `media_bulk_upload`, `media_migrate_file_types`, `media_wysiwyg_view_mode`, `mediafield`, `media_wysiwyg_settings` | Not used by Panopoly; core `file_add_form` already takes multiple uploads. |
| Features / UUID / entity_translation integration (`*.features.inc`, `*.uuid.inc`, `MediaEntityTranslationHandler.inc`) | Those modules aren't ported; Backdrop has config instead of Features. |
| `media_dialog_page` template | Popups use `layout_suppress()` instead (see below). |
| D7 `views/` default view + `hook_views_default_views()` | Shipped as `config/views.view.media_default.json`. |
| WYSIWYG editor plugin (`media_wysiwyg/wysiwyg_plugins`, `js/wysiwyg-media.js`) | Kept for reference, unused. Backdrop's core CKEditor 5 gets its own plugin, `js/ckeditor5/media-wysiwyg.js` (button `mediaWysiwyg`, "Media browser"); see "CKEditor 5 media button" below. |

## file_entity → Backdrop core file module

Media does **not** depend on file_entity. Backdrop core `file` has most of
D7 file_entity built in; this port calls core directly:

| D7 (file_entity) | Backdrop core |
|---|---|
| `file_entity_add_upload` form, `file/add` | `file_add_form` (same multi-step wizard; `values['upload']` is a comma fid string) |
| `file_entity_edit` form, `file/%/edit` | `file_manage_form`, `file/%/manage` |
| `file_entity_access()` | `file_access()` (returns FALSE for non-`File` objects) |
| `file_entity_type_get_names()` etc. | `file_type_get_names()`, `file_type_get_types()` (objects with `->name`, not `->label`) |
| `file_entity_get_filetype_candidates()`, `file_entity_upload_destination_uri()` | `file_get_filetype_candidates()`, `file_upload_destination_uri()` (in `file.pages.inc`) |
| `file_entity_*` variables (allowed extensions, max filesize, wizard skips) | `config('file.settings')`: `default_allowed_extensions`, `max_filesize`, `upload_wizard_skip_*` |
| `administer files` permission | `access file overview` (code and tests) |
| `hook_file_displays_alter()` (media's browser fallback icon, wysiwyg field overrides) | No such hook. `media_get_thumbnail_preview()` falls back to `file_field_media_large_icon` itself; media_wysiwyg applies overrides in `_media_wysiwyg_apply_field_overrides()` before `file_view_file()`. |
| `file_uri_to_object()` | `media_file_uri_to_object()` (in media.module). file_entity's port also provides `file_uri_to_object()`. |
| `admin/content/file/thumbnails` (alter of `file_entity_admin_file`) | `admin/content/files/thumbnails`, own form `media_admin_thumbnails_form()` beside core's files view |

Other Backdrop changes:

- `media_init()` calls `layout_suppress(TRUE)` (and suppresses admin_bar) for
  popup pages; `media_preprocess_page()` adds status messages, which a
  suppressed layout doesn't print.
- `media_modules_enabled()` resets Views' module-API list, plugin cache and
  `module_implements()`. Without it, the media browser display/style plugins
  aren't registered after enabling media (Views caches its plugins and
  doesn't rebuild them on module enable), so the Library tab shows
  "No files available".
- Browser options are cached in the `cache` bin, not `cache_form`
  (Backdrop has no `cache_form` table; `cache_set()` to it fails silently).
- Image style `media_thumbnail` and the view ship as config JSON
  (`hook_config_info()`); classes via `hook_autoload_info()`.
- Views plugin `theme path` / `theme file` set explicitly (Backdrop's
  defaults are `<module>/templates` and `<module>.views.inc`).
- media_internet: hooks onto `file_add_form`; drops core's
  `file_add_form_validate` (no upload element) and puts the saved fid into
  `values['upload']`. `MediaInternetBaseHandler` declares `public $embedCode`
  (PHP 8.2 dynamic properties). Providers register classes with
  `hook_autoload_info()`.
- media_wysiwyg: filter settings callback takes Backdrop's signature
  `($form, &$form_state, $filter, $format)`; the D7 `tips callback` is
  removed (Backdrop fatals on a missing callback); updates replaced by
  `hook_update_last_removed()`.
- `variable_get()` kept for media's own settings (as in the CTools/Panels
  ports; `backdrop_drupal_compatibility` is on).

## Test changes (D7 → Backdrop)

Tests are the D7 ones with only environment changes, each commented:

- `standard` profile uses `post`, not `article`; field display paths are
  `.../display/default`; `backdropGetNodeByTitle()` (the D7 wrapper is broken).
- Test files are `File` entities (`entity_create('file')`); `file_save()`
  returns a status, not the file; `file_delete()` takes a fid.
  `getTestFile()` reuses an already-saved record for the same URI, as the
  cached D7 object did.
- Backdrop's standard profile installs three sample card images; tests that
  count or sort all files delete them first (`deleteProfileSampleFiles()`).
- Backdrop doesn't grant `view files` to every role (D7 file_entity did), so
  browser-library test users get it explicitly.
- Deleted fields keep their table until purged: `field_purge_batch()` before
  re-creating a field with the same name.
- No `token` module; alt/title text fields created in media_wysiwyg's setUp
  (D7 got them from file_entity).
- `README.txt` → `LICENSE.txt` as a remote document (Backdrop ships
  README.md). Private files disabled via `config_set('system.core',
  'file_private_path', '')`.
- Core's upload message is built before `file_save()` assigns a type, so
  when the type step is skipped the message has an empty type name.

## CKEditor 5 media button (Wave B, B8)

`media_wysiwyg` provides `hook_ckeditor5_plugins()` plugin
`mediaWysiwyg.MediaWysiwyg` (library `media_wysiwyg/ckeditor5`) with the
toolbar button `mediaWysiwyg`, labelled with the D7 variable
`media_wysiwyg_wysiwyg_title` ("Media browser").

- Stored text is unchanged from D7: `[[{"type":"media","fid":...}]]` macros,
  with `&`, `<` and `>` HTML-escaped as D7's jQuery serialization wrote them.
  `media_filter` renders them (and `decode_entities()` the alt/title).
- In the editor a macro is an inline widget (model element `mediaWysiwyg`,
  attribute `mediaMacro`). The plugin swaps macros for
  `<span data-media-macro="...">` on `editor.data` `init`/`set` and back on
  `get`, so the content round-trips exactly and core's "content was
  modified" check stays quiet.
- Previews: `Backdrop.settings.tagmap` (server-rendered for existing content
  by `media_wysiwyg_pre_render_text_format()`), or the style selector's
  rendered format for new embeds. The macro is built with D7's
  `Backdrop.media.filter.create_element()` / `create_macro()`.
- Button: opens the media browser, then the style selector; with a media
  widget selected it reopens the style selector with that embed's fields
  (D7 `isNode()` behaviour). `hook_ckeditor5_config_alter()` removes the
  button for users without `use media wysiwyg` and `access media browser`.

Also fixed while wiring it up (found in the browser, not by the tests):

- `media_library()` was the D7 hook name; Backdrop calls
  `hook_library_info()`, so `media_browser`, `media_browser_settings` etc.
  were never registered and the browser popup JS never loaded.
- The browser page lacked the `#media-browser-tabset` wrapper (D7's dialog
  page template supplied it), so the Upload/Web/Library tabs never became
  tabs. `media.browser.js` now reads the active tab from the tabs widget
  (the tab list sits inside a `<nav>` in Backdrop) and also stores it on
  `beforeActivate`, so a form submitted right after switching tabs reopens
  on that tab.
- 2026-12-13: the media browser dialog sometimes stayed open after an upload
  (always after a Manual Crop round trip in image_crop.feature; now and then
  in image_widget/wysiwyg_media). jQuery 3 runs document-ready handlers
  asynchronously, so the iFrame's `load` event can fire before
  `Backdrop.behaviors.MediaBrowser` copies `Backdrop.settings.media.selectedMedia`
  into the browser, and `mediaBrowserOnLoad()` saw no selection.
  `mediaBrowserOnLoad()` now takes the selection from the iFrame's settings
  when the behavior hasn't run yet.
