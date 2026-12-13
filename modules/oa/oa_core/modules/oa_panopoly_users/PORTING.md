# oa_panopoly_users: Backdrop port notes

Source: oa_core 7.x-2.92 (`modules/oa_panopoly_users`). P2 task 5.

- The Features override of panopoly_users' login page handler
  (`pm_existing_pages_user_login_panel_context`: radix_boxton, pane title
  "Log In", hidden page title, `oa-login` body class) is a plain
  `hook_default_page_manager_handlers_alter()`. The `oa_styles_oa_pane`
  region style is only set once the oa_styles plugin exists (a missing region
  style renders the region as nothing and would hide the login form).
- `hook_install()` sets `system.core:user_login_appearance` to `default`:
  Backdrop's "simplified" login page would wrap the panel in Backdrop's own
  box with no theme around it; Drupal 7 rendered it in the themed page.
- Strongarm `panelizer_defaults_user_user`: already set the same way by
  panopoly_users; dropped. D7 files kept in `legacy/`.
- Dependency on oa_river dropped (nothing here uses it).
- Tested by `oa_usersWebTest::testLoginPage()`.
