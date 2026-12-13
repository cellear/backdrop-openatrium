# oa_theme: Backdrop port

Source: oa_theme 7.x-2.5 from openatrium-7.x-2.652-core.tar.gz. Ported
2026-12-13 with oa_basetheme (see ../oa_basetheme/PORTING.md for the shared
changes).

- `.info`: Backdrop keys, `base theme = oa_basetheme`, `settings[copyright]`.
- `template.php`: D7 `preprocess_html` (Google Open Sans font, `oa-no-page-title`
  body class when the Panels display has no `pane_oa_title`) moved to
  `preprocess_page`; the copyright setting is a header variable.
- `theme-settings.php`: Backdrop paths; default copyright text no longer names
  Drupal.
- CSS rebuilt from `scss/` with `../build/build-css.sh`; unused
  `assets/js/oa_theme.script.min.js` removed (the .info loads `js/`).
- `colorizer.inc` / `assets/css/colorizer.css` unchanged; used by colorizer or,
  without it, by oa_basetheme's default-scheme fallback.
