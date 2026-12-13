# Libraries API in Backdrop Panopoly

- Source: https://github.com/backdrop-contrib/libraries, tag `1.x-2.2.3`
  (commit e3745cf, 2024-08; tag = branch HEAD). Backdrop port of D7
  Libraries API 2.x. Panopoly 7.x-1.x pins D7 libraries 2.5.
- Vendored as-is, plus two local fixes so its own SimpleTests pass on
  Backdrop 1.35.2:
  1. `tests/modules/libraries_test_module/libraries_test_module.info` and
     `tests/themes/libraries_test_theme/libraries_test_theme.info`: added
     `type = module` / `type = theme`. Without them Backdrop never enables the
     test module, and 83 assertions fail.
  2. `tests/libraries.test` `assertLibraryFiles()`: expect `<script src="`
     instead of `<script type="text/javascript" src="`; Backdrop core no
     longer prints the type attribute. 4 assertions failed without it.
  Both are worth sending upstream.
- Tests: `LibrariesTestCase` 150 passes, `LibrariesUnitTestCase` 2 passes,
  0 fails (Backdrop 1.35.2, PHP 8.3, 2026-12-12).
