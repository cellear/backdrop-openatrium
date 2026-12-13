# Handoff 2026-12-13: P1 task 6, Panels Everywhere + Panels Customerror (claude)

## Outcome
- `modules/contrib/panels_everywhere` (D7 7.x-1.0 as shipped by OA 2.652) and
  `modules/contrib/panels_customerror` (7.x-1.0) ported to Backdrop 1.35.2.
  No backdrop-contrib ports existed.
- Tests: 5 ported PE classes + new PanelsEverywhereBackdropTestCase +
  new PanelsCustomerrorTestCase, all 0 fails. All 46 CTools/Panels/Panelizer/
  FPP/menu_block/PE classes in this repo: 0 fails.
- How PE coexists with Layout: own menu route handler that wraps a page in
  the site template or hands it to Layout (never both). Details in
  `modules/contrib/panels_everywhere/PORTING.md`.
- CTools fix in backdrop-panopoly (PR 68: block panes queried D7's `{block}`
  table), merged; `modules/panopoly` synced to backdrop-panopoly 0c39a62.

## Not done / open
- Modules not added to openatrium.info (P2 task 1). OA's settings for P2:
  site template enabled, not for admin theme, not per theme; head title
  without name/slogan (oa_site_layout).
- Not tried in a browser: the variant "Template" operation form, IPE on pages
  inside the site template, CTools page tokens in the site template output.

## Files
modules/contrib/panels_everywhere/, modules/contrib/panels_customerror/,
modules/panopoly/ (sync), PANOPOLY_COMMIT, LEARNINGS/porting.md,
DOC/dependency-catalog.md.
