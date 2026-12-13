# panopoly_wysiwyg

**Status:** ported (Wave A, task A13); media button added in Wave B (task B8).

Backdrop port of Panopoly 7.x-1.x `panopoly_wysiwyg`. Provides Panopoly's two
text formats as config and puts core CKEditor 5 on the WYSIWYG one.

## What it provides

| D7 | Backdrop |
|---|---|
| `wysiwyg` + TinyMCE 3.5 (WYSIWYG format), markItUp (HTML format) | Core `ckeditor5` on `panopoly_wysiwyg_text`; `panopoly_html_text` has no editor (plain textarea) |
| `hook_filter_default_formats()` (Features) | `config/filter.format.panopoly_wysiwyg_text.json`, `config/filter.format.panopoly_html_text.json` |
| `wysiwyg_filter` (whitelist + allowed inline styles) | Core "Limit allowed HTML tags" (`filter_html`), then this module's `panopoly_wysiwyg_legacy_markup` filter (below) |
| `caption_filter` | Core `filter_image_caption` + `filter_image_align` |
| `image_resize_filter` | Same module, vendored at `modules/contrib/image_resize_filter` |
| `linkit` profile `content_editors` | Same CTools export (`panopoly_wysiwyg.linkit_profiles.inc`, unchanged); `linkit` button on the toolbar |
| defaultconfig permissions | `hook_install()` / `hook_modules_installed()` grant both formats to administrator and editor |
| `panopoly_wysiwyg_show_format_details` variable + compact "Editor" select | `panopoly_wysiwyg.settings` config, same process callback, form at `admin/config/content/panopoly-wysiwyg` |
| `panopoly_images_fix_captions` filter | Same filter; also handles core's `<figure class="caption">` |
| D7 Editor select lists Plain text | Backdrop core hides the fallback format when others exist; the same process callback adds `plain_text` back (Behat features select it) |
| PDW "kitchen sink" toggle, spellchecker, inlinepopups, cirkuit skin | Dropped: CKEditor 5 shows a two-row toolbar (row break `-`) instead |

Toolbar, in D7 order: Bold, Italic, Strikethrough | Bulleted, Numbered,
Block quote | Align left/center/right | Link to content (linkit), Link |
Maximize, Image — second row: Heading | Underline | Justify | Remove format |
Special characters | Outdent, Indent. Not in core CKEditor 5: undo/redo
buttons (keyboard only), font color, paste-as-text/Word buttons (paste
cleanup is automatic).

## Output compatible with Panopoly 7.x

`wysiwyg.feature` checks the **style attribute** of the rendered element (Drupal
Extension's "... CSS property set to ..." step), as TinyMCE wrote it. CKEditor 5
writes `<u>`, `<del>`/`<s>` and classes instead, so the
`panopoly_wysiwyg_legacy_markup` filter (after `filter_html`, which strips all
style attributes) converts on output:

- `<u>` → `<span style="text-decoration: underline;">`
- `<del>`, `<s>` → `<span style="text-decoration: line-through;">`
- `class="text-align-X"` → adds `style="text-align: X;"`
- `class="indent1..3"` → adds `style="padding-left: 30/60/90px;"`

Paragraph indent needs CKEditor's IndentBlock plugin, which core doesn't
enable (core indent only works on lists); `hook_ckeditor5_config_alter()` adds
it for formats whose machine name starts with `panopoly_`.

## Tests

`PanopolyWysiwygTestCase` (`tests/panopoly_wysiwyg.test`): formats, toolbar,
editor config, filters, caption classes, "Editor" select, permissions, and
media (button, filter, variables, fields, macro rendering with escaped
alt text, plugin and browser JS on the node form, tag map on edit, button
hidden without the browser permission).

Behat (`wysiwyg.feature`, `linkit.feature`) checked by hand with Playwright on
the panopoly profile site, 2026-12-12:

- `linkit.feature`: both scenarios pass.
- `wysiwyg.feature`: 11 of 12 formatting cases pass. **Align Left fails**:
  CKEditor 5 treats left as the default alignment in left-to-right text and
  stores no class, so there is no `text-align: left` to find.
- The "expand the toolbar" step has nothing to expand (both rows always show);
  the Behat step context should treat it as a no-op.

## Media (task B8)

| D7 | Backdrop |
|---|---|
| `drupal_media` button (wysiwyg plugin from media_wysiwyg) | `mediaWysiwyg` button ("Media browser") from media_wysiwyg's CKEditor 5 plugin, after Maximize |
| `media_filter` in both formats | Same, weight -47 (after `filter_html`, as in D7) |
| Dependencies media, media_internet, media_wysiwyg, media_youtube, media_vimeo | Same |
| Strongarm `media_wysiwyg_wysiwyg_allowed_types`, `media_wysiwyg_wysiwyg_browser_plugins` | `variable_set()` in `hook_install()` (media keeps D7 variables) |
| Defaultconfig `use media wysiwyg` (administrator, authenticated) | Granted in `hook_install()` |
| Image Alt Text / Title Text fields (from D7 file_entity) | Created in `hook_install()` if missing, with `wysiwyg_override` on |

The button needs `access media browser` too; D7 Panopoly granted that in
panopoly_widgets (task B2). Details of the plugin:
`modules/contrib/media/PORTING.md`.

## Not done here

- "Quarter Size" and the other Panopoly image formats, and the "Crop" button
  in the media browser, come from panopoly_images (B3).
- `wysiwyg_media.feature` also needs the Behat WYSIWYG step context to
  support CKEditor 5 (it still uses `Drupal.wysiwyg.instances` and TinyMCE's
  iframe) and the `panopoly_test_page` content type (B7).
