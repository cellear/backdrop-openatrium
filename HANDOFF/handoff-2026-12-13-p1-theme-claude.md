# Handoff 2026-12-13: P1 task 12, Open Atrium themes (claude)

## Done
- Ported oa_basetheme 7.x-2.9 and oa_theme 7.x-2.5 (from openatrium
  7.x-2.652) to `themes/`. Details and gaps in each theme's PORTING.md.
- CSS compiled once from the D7 Sass with Dart Sass + bootstrap-sass 3.4.1
  (`themes/build/`), committed; no build step needed to run.
- Without the colorizer module the theme applies its default color scheme
  itself; Bootstrap JS is shipped locally (no CDN).
- `modules/oa/oa_themes_test` (hidden): OaThemesTestCase, 147 passes, 0 fails
  (enable both themes on the openatrium profile, front + node page as anon and
  admin, Bootstrap form/message markup, Panels plugin dirs, theme settings).
- Live check on site A: front page and a Content Page node render with no PHP
  messages or JS errors; CTools lists `oa_basetheme/panels/layouts` and
  `oa_theme/panels/layouts`. Screenshots in project files
  `openatrium/theme/`.

## Not done / for later
- The profile still defaults to Bartik: P2 task 1 should
  `theme_enable(array('oa_basetheme','oa_theme'))` and set `oa_theme` default.
- OA chrome (toolbar, banner, space menu, footer mini panel) appears once
  oa_core/oa_toolbar/oa_layouts (P2) and Panels Everywhere's site template
  (oa_site_layout) exist. Config names assumed: `oa_layouts.settings`
  minipanel_header/minipanel_footer, `oa_core.settings` oa_space_menu_<nid>.
- The D7 themes ship no Panels layouts of their own (README placeholders only).

## Files
themes/oa_basetheme, themes/oa_theme, themes/build, themes/README.md,
modules/oa/oa_themes_test, LEARNINGS/porting.md.
