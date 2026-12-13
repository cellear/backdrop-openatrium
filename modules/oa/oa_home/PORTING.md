# oa_home: Backdrop port notes

Source: Open Atrium 7.x-2.652, oa_home 7.x-2.5 (first commit on this
directory is the unmodified D7 code). P3 task 12.

- The Features export (Page Manager page `oa_homepage` at `/home`, with an
  "Authenticated Home" and an "Anonymous Home" variant) stays a CTools
  default in `oa_home.pages_default.inc`; `oa_home.features.inc` is folded
  into the module. The role access rule uses the role machine name
  `authenticated` (D7: rid 2).
- `hook_install()` sets `system.core:site_frontpage` to `home` and marks the
  menu for rebuild (the page's route isn't registered in the same request
  when the module is enabled on a running site). `hook_uninstall()` puts the
  front page back to `node`. The openatrium profile also sets `home`, since
  it is installed after its modules.
- Update 7200 (enable oa_brand on old sites) dropped:
  `hook_update_last_removed()` = 7200.
- Pane `oa_home_default`: D7 rendered the login block with
  `block_load()`/`_block_render_blocks()`. Backdrop has neither; the pane
  renders `user_block_view('login')` inside the same
  `<div class="block block-user">` + `<h2>` markup the CSS expects.
- Added dependencies `panels` and `oa_core` (`oa_core_realname()`,
  `oa_core_body_classes()`).
- The "Create Content" button links to `sitemap` (oa_sitemap, P3 task 10).

Tests: `tests/oa_home.test` (`OaHomeBrandTestCase`, new; D7 had none): front
page, anonymous login from the home page, logged-in welcome, oa_brand's login
page CSS and the Powered by footer pane.
