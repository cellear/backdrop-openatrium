# Handoff 2026-12-13: P3 task 12, look-and-feel apps (oa_styles, oa_brand, oa_appearance, oa_home, oa_admin)

Done:
- Ported to modules/oa/: oa_styles 7.x-2.1, oa_brand 7.x-2.5, oa_appearance
  7.x-2.7, oa_home 7.x-2.5, oa_admin 7.x-2.3 (first commit = unmodified D7
  source; PORTING.md in each).
- Profile enables all five (after oa_media). Front page is now `home`
  (oa_home's Page Manager page) instead of `node`.
- oa_site_layout test: "outside the space" check now uses a node page, not
  the front page (oa_home's home page has no title).
- New tests (D7 had none): OaStylesTestCase 31/0 (site B),
  OaHomeBrandTestCase 61/0, OaAppearanceTestCase 153/0, OaAdminTestCase 73/0.
- Checked in Chromium: anonymous home with login box, logged-in welcome,
  branded login page, Powered by footer, site/space banners, per-space
  Colorizer form (in oa_theme), admin/content with Space filter and VBO.
- oa_core: `oa_core_configure_form()` loaded `misc/collapse.js` and
  `misc/vertical-tabs.js` (404 on Backdrop, which logged warnings);
  now `core/misc/...`.

For other tasks:
- P3 oa_toolbar (task 11): oa_appearance settings are config
  `oa_appearance.settings` with the D7 variable names as keys (oa_mainmenu,
  oa_menu_banner, oa_breadcrumb_menu, oa_site_banner, oa_banner_stretch,
  oa_banner_default, ...); use `oa_appearance_get_setting()` or `config_get()`.
  Banner image arrays have `uri` (and still `path`). Until the toolbar mini
  panels exist, a space banner renders twice (header.tpl.php's `$oa_banner`
  in the stand-in pane plus the oa_space_banner pane).
- Content apps (discussion, wiki, events, ...): oa_admin's Section column and
  filter appear once a node type has `oa_section_ref`.
- oa_sitemap (task 10): the home page "Create Content" button links to
  `sitemap`.
- oa_subspaces (task 9): banner/colors inheritance from parent spaces is
  ported unchanged but untested.

Open questions: none.

Regression (after merging main with tasks 5 and 7): all 24 site-A classes plus
OaStylesTestCase and OaResponsiveRegionsWebTestCase, 0 fails. Exceptions only
in OpenAtriumAccess(All), oa_usersWebTest (views numeric filter
accept_exposed_input) and OaNotificationsWebTestCase (comment.module
stdClass); the same counts on origin/main.
