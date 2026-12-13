# oa_files: Backdrop port notes

Source: oa_files 7.x-2.21 (Open Atrium 7.x-2.652,
`profiles/openatrium/modules/apps/oa_files`). The first commit is the
unmodified D7 code.

## Features → Backdrop

- Command button `add_file`: `hook_default_command_button()` returns the D7
  `entity_import()` JSON; command_buttons creates it on module enable.
- Panelizer default `node:oa_section:oa_section_files` stays a CTools export
  (`oa_files.panelizer.inc`).
- Strongarm: nothing to port (D7 only excluded
  `panelizer_node:oa_section_allowed_layouts`).
- `hook_install()` creates the "Files Section" section type
  (`oa_core_create_term()`). D7 update 7001 (same thing) dropped.
- New config `oa_files.settings:oa_files_include_js` (D7 variable, default on).

## Code

- `drupal_*` → `backdrop_*`; `variable_get()` for core/file_entity settings →
  config or the Backdrop equivalent (`file_download_uri()` for download
  tokens, `oa_core.settings:file_entity_default_allowed_extensions`).
- Vocabularies are identified by machine name: `$term->vid` →
  `$term->vocabulary`, tokens/settings keyed `vid:<machine_name>`; new folder
  terms are created with `entity_create('taxonomy_term')`. Fixed D7 bug:
  `oa_files_addterm_callback()` loaded `$parent_term` (always NULL) instead of
  `$parent_tid`.
- Documents created in code use `entity_create('node')`.
- JSON callbacks (`api/oa/files-addterm`, `api/oa/files-addmenu`) call
  `backdrop_exit()` after printing; access failures return
  `MENU_ACCESS_DENIED` instead of `ajax_deliver()`.
- `hook_page_alter()` doesn't exist: the upload JS is added from
  `hook_preprocess_page()`, and the `?render=oa-files-popup` dialog uses
  `layout_suppress()` from `hook_init()` (as the Media port does for
  `media-popup`).
- workbench_moderation branch dropped (not in the Backdrop port).
- `.info`: `media` and `og_menu_single` added (used directly), strongarm
  dropped.
- JS: `Drupal.*` → `Backdrop.*`. The treeview pane uses
  `backdrop.ajax` instead of adding `misc/ajax.js`.

## Tests

D7 had none. `oa_filesWeb` covers files.feature (single-file document opens
the file, attachments listed and downloadable, private file 403 for a
non-member) and oa_files itself (Files Section type, Add File button, the
Files & Folders pane with its document list and download link, the "New
folder" JSON callback).
