# Linkit: Backdrop port notes

Ported from Drupal 7 `linkit` 7.x-3.6 (the version Panopoly 7.x-1.x pins, no
patches). The first commit of this folder is the unmodified D7 source, so
`git log`/`git diff` against it shows every porting change. No backdrop-contrib
port of Linkit existed on 2026-12-12.

## What changed

- **Profiles stay CTools exportables** (`{linkit_profiles}` table,
  `hook_default_linkit_profiles()`, CTools Export UI at
  `admin/config/content/linkit`). The CTools port supports export/export_ui, and
  panopoly_wysiwyg and panopoly_widgets ship their profiles as
  `hook_default_linkit_profiles()`, so those exports work unchanged.
- **Entity API dropped**: Linkit only used core-equivalent functions
  (`entity_label()`, `entity_uri()`, `entity_access()`, `EntityFieldQuery`).
  `.info` depends on ctools only.
- **Editor integration**: the D7 CKEditor 4 and TinyMCE plugins (`editors/ckeditor`,
  `editors/tinymce`) and the wysiwyg/ckeditor module hooks are replaced by a
  core CKEditor 5 plugin, `editors/ckeditor5/linkit.js`:
  - `hook_ckeditor5_plugins()` defines `linkit.Linkit` with toolbar button
    `linkit` ("Link to content"). It depends on core's
    `backdropLink.BackdropLink`, which stores title/target/class/id/rel.
  - `hook_ckeditor5_config_alter()` passes the first enabled editor profile
    whose `text_formats` include the format.
  - The button opens the unchanged Linkit dashboard (`js/linkit.js`) through a
    `ckeditor5` dialog helper. A collapsed selection inserts the chosen
    result's title as link text, as D7 did.
  - To use it: add `linkit` to a CKEditor 5 format's toolbar
    (`$format->editor_settings['toolbar'][] = 'linkit'`) and tick the format
    in an editor-type Linkit profile.
- **Field integration** (`#linkit` on textfields, link fields, menu item
  path) is unchanged and works.
- `hook_library()` → `hook_library_info()`; library dependency
  `drupal.ajax` → `backdrop.ajax` (a missing dependency silently drops the
  whole CKEditor 5 library chain, so no editor appears at all).
- `hook_image_default_styles()` → `config/image.style.linkit_thumb.json`.
- Classes registered with `hook_autoload_info()`; `#[\AllowDynamicProperties]`
  on `LinkitProfile` and `LinkitSearchPlugin` (CTools export sets properties).
- Entity search plugins: Backdrop entity types have no `uri callback`; an
  `entity class` qualifies instead. Taxonomy terms use the `vocabulary`
  (machine name) column directly, so the D7 vid translation is removed.
  Entity language is `->langcode`.
- `variable_get('site_frontpage')`, `variable_get('file_public_path')` →
  `config_get('system.core', ...)`.
- jQuery UI 1.13 dialog: position object instead of `['center', 50]`, no
  `zIndex` option (CSS already sets it).
- D7 update hooks 7300–7305 removed (`hook_update_last_removed()` = 7305).
- PHP 8: comparison callback in the profile form returns an int.

## Not ported / left as is

- IMCE file picker code is still there but inert (no IMCE on Backdrop).
- `entity:file` search links to the file URL unless file_entity provides a
  file page.

## Tests

`linkit.tests.info`, 4 classes, all pass on Backdrop 1.35.2 (2026-12-12):
Profile CRUD (111 passes), Node (61), Taxonomy term (25), User (46). The
abstract base classes live in `test/linkit.test`, required by each test file.
Test changes, each marked "Backdrop port" where not a plain rename:
`drupal*()` → `backdrop*()`; setUp merges `$extra_modules` (D7's `+=` dropped
them); node test creates the `article`/`page` types (the testing profile has
none); vocabulary/term/user creation uses Backdrop entity classes.

Browser smoke test (Playwright, standard profile site, CKEditor 5): both
`linkit.feature` scenarios done by hand (internal link with title via search,
external URL with title), plus the menu-item field integration.
