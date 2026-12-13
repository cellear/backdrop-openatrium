# Porting learnings

See also backdrop-panopoly's LEARNINGS/porting.md; everything there applies.

- 2026-12-13: On Backdrop `node_object_prepare()` requires a `Node` object;
  create it with `entity_create('node', $values)` first (D7 code passes a
  stdClass).
- 2026-12-13: Running the Backdrop test sites next to the D7 baseline: the
  baseline's MariaDB container listens on 3306 (host network), so start the
  local mysqld with `mysqld_safe --port=3307` (socket clients are unaffected)
  and use `PORT_A=8090 PORT_B=8091 scripts/test-site.sh ...`.
- 2026-12-13: Backdrop's equivalent of D7's `hook_page_build()` page override is the menu route handler (`system.core:menu_route_handler`, set to `layout_route_handler` by Layout). Panels Everywhere installs its own handler that falls back to Layout's; to hand Layout content you already built, swap the router item's page callback and `menu_set_item(NULL, $item)` (Layout's main-content block calls the page callback itself). See modules/contrib/panels_everywhere/PORTING.md.
- 2026-12-13: Backdrop's standard profile front page `home` is a Layout page (`layout_page_callback`), not D7's `node` listing; tests that check the front page need `site_frontpage` = `node`. The default theme is Basis, not Bartik.
- 2026-12-13: `module_exists('block')` is TRUE on Backdrop (Custom blocks) but there's no `{block}` table; CTools' block pane queried it (fixed in backdrop-panopoly PR 68).
