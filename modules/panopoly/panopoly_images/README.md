# panopoly_images

**Status:** ported (Wave B, task B3). Provides scaling and cropping to images.

Backdrop port of Panopoly 7.x-1.x `panopoly_images`.

## What maps where

| D7 | Backdrop |
|---|---|
| Features `hook_image_default_styles()` (9 `panopoly_image_*` styles) | `config/image.style.*.json` (same labels, effects and weights) |
| Strongarm `manualcrop_file_entity_settings_image` (crop on the media upload form, `panopoly_image_full` only) | Written to `manualcrop.settings` under the same key in `hook_install()` (the key the manualcrop port reads) |
| Strongarm `focal_point_enabled_for` | `config/panopoly_images.settings.json`; only read if a focal_point port is installed |
| `hook_file_default_displays()` (`image__link__file_field_file_default`) and `_alter()` (image displays use `panopoly_image_original` / `_thumbnail` / `_quarter`, file-link fallback off) | Kept; file_entity imports them into core `file_display.image` chains on enable |
| `libraries_load('jquery.imagesloaded')` in `hook_init()` | `backdrop_add_library('imagesloaded', 'imagesloaded')` (vendored imagesloaded module, library 4.1.4) |
| Everything else in `.module` | Same hooks: form alters, `hook_file_displays_alter()` (run by file_entity's chain), image/image_style preprocess, file "Link" view mode, media_wysiwyg view mode labels |

Dependencies: file, file_entity, image, imagesloaded, manualcrop, media.
Dropped: ctools, features, strongarm, defaultconfig.

Not ported: D7's alter of `media_format_form` (preload derivatives, default
format). Media 2.x renamed that form to `media_wysiwyg_format_form`, so the
code never ran in Panopoly 7.x-1.x. D7's `hook_install()` deleted legacy
file_entity 2.0-alpha displays that Backdrop never has.

## Related change in file_entity

The Crop button sits on the upload wizard's "Configure file fields" step.
Backdrop core skips that step when the file type has no fields, and core's
image type has none; D7 file_entity created `field_file_image_alt_text` and
`field_file_image_title_text` there. This PR adds that to the file_entity
port (`file_entity_install()` + `file_entity_update_1000()`), which also gives
media the alt/title fields its tokens expect.

## Tests

`tests/panopoly_images.test` (`PanopolyImagesTestCase`): config after install,
CSS/JS on pages, the non-JS half of `image_crop.feature` (upload in the media
browser, pick the public destination, Crop button present, submit a crop
selection, derivatives of `panopoly_image_original`/`_half` are cropped,
selection shown again on the file edit form), image markup.

The JS half (Crop → Maximize selection → Save → "Crop (cropped)" → Remove
selection) was checked in Chromium on a panopoly-profile site. The full
`image_crop.feature` also needs panopoly_widgets' Image widget in the IPE.
