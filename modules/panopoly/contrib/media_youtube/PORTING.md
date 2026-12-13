# Porting notes: media_youtube (and media_vimeo)

Ported from Drupal 7 **media_youtube 7.x-3.10** and **media_vimeo 7.x-2.1**
plus Panopoly's two media_vimeo patches
([2446199](https://www.drupal.org/node/2446199) no exception handling,
[2913855](https://www.drupal.org/node/2913855) https), as pinned in
`panopoly_widgets.make`. Both modules share the same structure, so these
notes cover both; `media_vimeo/PORTING.md` points here.

## Dependencies

- **media_internet** (submodule of the media port, `modules/contrib/media`):
  `MediaReadOnlyStreamWrapper`, `MediaInternetBaseHandler`,
  `MediaInternetValidationException`, `hook_media_internet_providers()`,
  `hook_media_parse()`, the `file/add/web` form, `MediaInternetTestHelper`,
  `media_file_uri_to_object()`.
  The media port keeps all D7 names.
- **file_entity** port (`modules/contrib/file_entity`): collects
  `hook_file_default_displays()` (D7 export objects) into core's
  `file_display.<type>` config as a weighted formatter chain, and provides
  `file_uri_to_object()`. Formatters themselves use core's
  `hook_file_formatter_info()`, which has the same keys as D7.

## D7 → Backdrop changes

| D7 | Backdrop |
|---|---|
| `files[]` in `.info` | `hook_autoload_info()` |
| `hook_ctools_plugin_api()` to find `*.file_default_displays.inc` | `.module` `require_once`s the file (no CTools exportables in core) |
| `drupal_http_request()`, `drupal_json_*`, `drupal_html_id()`, `drupal_dirname()`, … | `backdrop_*` equivalents |
| `$classes_array` in preprocess; `$classes` string in template | `$classes` array; template prints `implode(' ', $classes)` |
| `global $language; $language->language` | `$language->langcode` |
| `theme('image_style', array('path' => …))` | `'uri' => …` (Backdrop's `theme_image_style()` reads `uri`) |
| `file_icon_path($mimetype_string, …)` (vimeo) / stdClass file | `file_icon_path()` needs a core `File` entity; `media_*_file_uri_to_object()` returns one (uses media's `media_file_uri_to_object()` or file_entity's `file_uri_to_object()` when present), falling back to core icons if media's icon set is missing |
| D7 `hook_update_N()` (7001–7204 / 7200–7201) | dropped; `hook_update_last_removed()` |
| SimpleTest `drupal*()` methods, `variable_del('file_private_path')` | `backdrop*()` methods, `config_set('system.core', 'file_private_path', '')` |

Behaviour fixes made while porting:

- media_vimeo: `MediaInternetVimeoHandler::parse()` calls `static::validId()`
  instead of `self::validId()`, so a test subclass can override it.
- media_vimeo: an empty color option no longer adds `color=` to the player URL.

## Tests

- media_youtube: D7's `MediaInternetYouTubeTestCase` (web UI, file/add/web),
  plus a new `MediaYouTubeStreamWrapperTestCase` (URL parsing, stream wrapper,
  embed markup).
- media_vimeo had no tests in D7. Added `media_vimeo_test` (fake oEmbed
  endpoint, like media_youtube_test) and two classes mirroring YouTube's.

All tests use a local fake oEmbed endpoint. youtube.com and vimeo.com are
blocked from the cloud environment, so anything that really talks to them
(the two D7 Behat scenarios in `youtube.feature`/`video_widget.feature`, real
thumbnail downloads) can't be checked there. Thumbnail downloads fail over to
the file icon, as in D7.
