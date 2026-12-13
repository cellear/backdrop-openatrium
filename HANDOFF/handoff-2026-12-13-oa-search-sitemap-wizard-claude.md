# Handoff 2026-12-13: oa_search, oa_sitemap, oa_wizard (P3 task 10)

Done:
- Ported oa_search 7.x-2.10, oa_wizard 7.x-2.3, oa_sitemap 7.x-2.12 into
  modules/oa/; profile enables them after oa_files. Notes in each PORTING.md.
- search.feature behavior: search/site/<term> → search/node/<term>, private
  content hidden from non-members, Space facet. Site map (sitemap,
  node/%/map) renders the AngularJS app; "New Section" wizard creates a
  section (checked in a browser).
- Tests: OaSearchWebTestCase 85/0, OaWizardWebTestCase 123/0,
  OaSitemapWebTestCase 141/0.

Open:
- oa_toolbar (task 11) should keep `oa_toolbar_style` in config
  `oa_toolbar.settings` (read by oa_search's toolbar search pane).
- CKEditor 5 console error in the wizard modal (form works).
- P4 Behat: search.feature needs the index built (cron) after content is made.
