# oa_site_layout (+ oa_site_layout_defaults): Backdrop port notes

Source: oa_site_layout 7.x-2.4 (first commit is unmodified).

- Panels Everywhere site template. oa_site_layout_defaults' install enables
  the PE site template (not for the admin theme, not per theme), turns off
  the visibility panel (`oa_core.settings`) and rebuilds menus.
  PE `head_title` settings drop name/slogan, so the title pane shows the bare
  page title (D7 `<title>` includes the site name; only the H1 differs).
- `hook_page_alter()` removed (no Backdrop use); theme `process` → `preprocess`.
- `pane_oa_tabs`: Backdrop's `menu_local_tabs()` returns HTML, so the pane
  builds a `menu_local_tasks` render array. `pane_oa_action_links` takes
  `menu_local_tasks()['actions']['output']` (`menu_local_actions()` is HTML).
- Stand-ins (in `oa_site_layout_default_page_manager_handlers_alter()`) for
  when the P3 apps are disabled; since P3 task 11 the profile enables
  oa_toolbar and oa_contextual_tabs, so neither applies on a default install:
  - the oa_toolbar mini panels in the header become `pane_oa_site_header`
    (Backdrop's header block: logo, site name, user menu);
  - primary tabs, shown only on admin* in D7 (oa_contextual_tabs does it
    elsewhere), show on every page while oa_contextual_tabs is missing.
- Known gaps: the banner comes from oa_appearance (P3); the Default variant
  has a D7 FPP pane (fpid 33) that doesn't exist; footer mini panel renders only when
  `menu-footer` has links. IPE logs a PHP 8 deprecation for placeholders of
  panes whose plugin is missing (panels_renderer_ipe.class.php:219).
- Tests (new): `OaSiteLayoutWebTestCase` 68/0 (site A). `OaThemesTestCase`
  adjusted: header search block check moved to search/node, body layout
  is now the site template's.
