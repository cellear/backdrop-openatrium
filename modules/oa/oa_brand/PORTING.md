# oa_brand: Backdrop port notes

Source: Open Atrium 7.x-2.652, oa_brand 7.x-2.5 (first commit on this
directory is the unmodified D7 code). P3 task 12.

- `hook_preprocess_html()` → `hook_preprocess_page()` (Backdrop has no
  html.tpl.php; page.tpl.php prints `backdrop_get_css()` after preprocess).
  Adds `oa_brand_login.css` + the Source Sans Pro web font on `user/*` pages;
  the login panel gets the `oa-login` body class from oa_panopoly_users.
- `hook_theme_registry_alter()` still overrides `oa-home-default.tpl.php`
  (oa_home's pane) with oa_brand's branded version, unless a theme overrides
  it (`backdrop_find_theme_templates()`).
- `hook_oa_core_brand()`, `hook_oa_core_banner_default()` (the theme's
  `assets/images/atrium.png` if it has one, which oa_theme does, else
  `images/atrium.png`) and `hook_oa_core_add_panes()` (the "Powered by" pane,
  `oa_brand_powered_by`, in the `oa_footer_panel` mini panel) are unchanged.
- Fonts still load from fonts.googleapis.com, as in D7.

Tests: covered by oa_home's `OaHomeBrandTestCase`.
