# oa_layouts: Backdrop port notes

Source: oa_core 7.x-2.92 (modules/oa_layouts).

- Panelizer defaults (space/section/group) are NOT exported here: they live
  in oa_core since P2 task 1. features.inc only declares pages_default,
  pipelines and panels_default (mini panels: header/footer).
- Per-space header/footer mini panel and layout name: og_variables
  (`hook_og_variables_info()`, `og_variables_allow()` in install) mapped to
  config `oa_layouts.settings` keys `minipanel_header`, `minipanel_footer`,
  `layout_name` (what oa_theme reads).
- `menu-footer` menu created in hook_install (D7 menu_custom export).
- Comment panes only offered when oa_comment exists.
- Depends on panels_mini (ported in backdrop-panopoly PR 69).
- Tests (new): `OaLayoutsWebTestCase` 51/0 (site A), hidden `oa_layouts_test`
  module renders any CTools pane at `oa-layouts-test/pane/<type>`.
