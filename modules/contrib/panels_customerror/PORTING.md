# Panels Customerror: Backdrop port notes

Source: panels_customerror 7.x-1.0 as shipped by Open Atrium 7.x-2.652. No
backdrop-contrib port exists.

- Features/Strongarm removed: `hook_ctools_plugin_api()` moved into the
  .module; `site_403` = `access-denied` and `site_404` = `page-not-found` are
  set in `system.core` by `hook_install()` and cleared by `hook_uninstall()`
  (only if still pointing at this module's pages). `hook_install()` also resets
  CTools' page/plugin-API caches and rebuilds menus so the default pages get
  their routes.
- The two Page Manager pages (`panels_customerror_403` twocol with the
  "Access Denied Message" block + user login; `panels_customerror_404` onecol
  with "Page not found Message") are unchanged D7 exports.
- `DRUPAL_CACHE_PER_PAGE` → `BACKDROP_CACHE_PER_PAGE`.
- Backdrop's `backdrop_deliver_html_page()` runs the 403/404 path through the
  menu route handler, so with Panels Everywhere the error pages are wrapped in
  the site template; without it, in the default Layout.

Tests (new; D7 had none): `tests/panels_customerror.test`: settings set and
reset, 404 page with path, 403 page with login form and a login from it, both
inside the Panels Everywhere site template. 2026-12-13: 0 fails.
