# oa_sitemap: Backdrop port notes

Source: oa_sitemap 7.x-2.12 (Open Atrium 7.x-2.652). The first commit on this
module is the unmodified D7 code. P3 task 10. Needs oa_angular (P3 task 4).

- JSON API routes (`api/oa/sitemap*`) use `backdrop_json_deliver`. Callbacks
  must return arrays: a `stdClass` breaks
  `system_page_delivery_callback_alter()` (500). Access failures return
  `MENU_ACCESS_DENIED`.
- `js/oa_sitemap_app.js`: core `verticalTabs` and `collapse` behaviors use
  `window.location.hash` as a jQuery selector and throw on Angular routes
  (`#/space/4`); `Backdrop.attachBehaviors()` has no try/catch, so the
  wizard in the "New Section" modal never built. `oaSitemapGuardBehavior()`
  wraps them to run with the hash hidden.
- Known: the wizard modal logs a CKEditor 5
  `editor-source-element-not-attached` console error; the form still works.
- `sitemap_old` page refers to pane `oa_sitemap`, which doesn't exist on D7
  either. Kept as is.
- Page title is the site name on `sitemap` and `node/%/map` (Panels display
  hides the pane title), same as D7.
- Moving a subspace needs `oa_parent_space` from oa_subspaces (P3 task 9).

Tests: `tests/oa_sitemap.test` (OaSitemapWebTestCase): pages and settings,
the spaces tree per user, rename/move/delete callbacks with tokens. Space
admins are OG administrator members (OG strict node access denies others).
The test process's entity cache is stale after a request saves a node, so
the move is checked through the API.
