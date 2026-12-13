# bootstrap_library: Backdrop port notes

- Source: Drupal 7 bootstrap_library as shipped in Open Atrium 7.x-2.652
  (`7.x-1.0+2-dev`; its .info also carries 7.x-1.1/1.4 packaging lines), with
  OA's patch `bootstrap_library-jquery_version_check-2244553-8.patch`. No
  backdrop-contrib port existed (backdrop-contrib/bootstrap_lite is a theme).
- Bootstrap **3.4.1** (MIT) is bundled in `libraries/bootstrap/` (the copy OA
  ships in `profiles/openatrium/libraries/bootstrap`, minus `js/npm.js`; a
  LICENSE file was added).
- Still uses Libraries API (Panopoly's port, `modules/panopoly/contrib/libraries`),
  because oa_core alters the definition with `hook_libraries_info_alter()`
  (moves the JS before jQuery UI and drops the CSS).

## What changed

- `bootstrap_library_settings` variable → `bootstrap_library.settings` config
  (same nested structure: visibility, theme, minimized, files);
  `bootstrap_library_update_1000()` migrates it. `bootstrap_library_settings_get()`
  returns the settings with defaults filled in.
- Library path: if no `libraries/bootstrap` directory is found by
  `libraries_get_path()`, the bundled copy is used (`library path`).
- Settings form saves to config itself (was `system_settings_form()`) and
  clears the `cache_libraries` cache so the definition follows the settings.
  The menu item is a normal item (was a lone `MENU_LOCAL_TASK`).
- `hook_requirements()` moved to .install; the jQuery check now requires
  1.9.1 ≤ jQuery < 4 (Bootstrap 3's own check) and is a warning. Backdrop
  1.35 ships jQuery 3.7.1, which passes.
- `$_GET['q']` → `current_path()`; drupal_* → backdrop_*.
- `_bootstrap_library_get_files()` no longer returns undefined variables
  when CSS or JS is unchecked.

## Tests

The D7 module had none. `tests/bootstrap_library.test` (BootstrapLibraryTestCase)
covers detection (version, bundled path, status report), page and theme
visibility, the CSS-only/JS-only/non-minimized variants (including OA's
JS-only config) and the settings form.

## Open Atrium notes (for P2)

- OA's oa_config strongarm sets: all pages, all themes (theme visibility 0
  with no themes), minimized, JS only. Put that in the profile/oa_config as
  `bootstrap_library.settings` config.
- oa_basetheme's template.php falls back to a CDN copy of bootstrap.min.js
  when this module is absent.
