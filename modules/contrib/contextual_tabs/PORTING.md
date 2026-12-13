# contextual_tabs: Backdrop port notes

Source: contextual_tabs 7.x-1.0 (first commit is unmodified). Shipped with
Open Atrium (profiles/openatrium/modules/contrib); used by oa_contextual_tabs.

- Variables `contextual_tabs_pages` / `contextual_tabs_extract` → config
  `contextual_tabs.settings` (same keys; empty by default, oa_contextual_tabs
  writes Open Atrium's values on install). Settings form sets `#config`.
- `hook_theme()` declared D6-style `arguments`; now `variables`.
- `hook_preprocess_page()`: Backdrop's page template has no `$tabs`, so it
  only provides `$primarytabs`. Under Panels Everywhere the tabs come from
  the "Contextual tab buttons" pane (plugins/content_types/contextual_tabs).
- `drupal_*` → `backdrop_*`. No CTools dependency (as on D7): the pane is
  only available when CTools is.
- Tests: none upstream; covered by oa_toolbar's OaToolbarWebTestCase.
