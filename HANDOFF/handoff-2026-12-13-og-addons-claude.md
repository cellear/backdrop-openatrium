# Handoff 2026-12-13: P1 task 3, OG add-ons (claude)

## Done

Ported from Open Atrium 7.x-2.652's copies (no backdrop-contrib ports exist):

- `modules/contrib/og_menu_single` (7.x-1.0-beta2): per-group menu subtree in
  one `og-menu-single` menu, node form integration, group admin pages, block,
  CTools "Group Menu" pane. Notes: its PORTING.md.
- `modules/contrib/og_session_context` (7.x-1.0): "Sessions" og_context
  provider, `$_SESSION['oa_space_id']`. Notes: its PORTING.md.

Tests (site B, `scripts/test-site.sh test ...`):
og_menu_singleMenuItemNodeCreateTest 72/0 (upstream test),
og_menu_singleApiTest 98/0 (new), OgSessionContextTestCase 47/0 (new, with a
hidden helper module in og_session_context/tests/). All OG classes still green.

## State / notes

- Full repo run: 35 classes in other vendored contrib (feeds, comment_alter,
  conditional_fields, entityreference_prepopulate, ...) fail on main already;
  checked two of them with these modules removed: same counts.
- Not added to openatrium.info (P2 task 1). oa_core must enable the Sessions
  provider in `og_context.settings` like D7 OA did.
- Per content type settings moved from variables to node type settings
  (update_1000 migrates).

## Files

modules/contrib/og_menu_single/*, modules/contrib/og_session_context/*,
DOC/dependency-catalog.md (row), LEARNINGS/porting.md.
