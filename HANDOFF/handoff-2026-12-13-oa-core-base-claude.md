# Handoff 2026-12-13: P2 task 1, oa_core base + profile

Done:
- oa_core + oa_config, oa_variables, oa_update, oa_section_context ported
  (modules/oa/oa_core, notes in its PORTING.md).
- Profile enables all P1 modules and oa_core; oa_theme default, seven admin;
  colorizer settings; Panels Everywhere site template on (not admin, not per
  theme); og_context sessions provider via oa_config.
- Tests: oa_coreSpacesWeb 74/0, oa_corePermissionWeb 21/0,
  section unit tests 4/0 + 4/0, OaThemesTestCase 151/0 (updated for
  bootstrap_library/colorizer being enabled).
- By hand (site A): create public/private space works, redirect to blueprint
  form, space page renders.

Next (tasks 2–7):
- Space page still misses oa_recent_activity view (task 4),
  open_atrium_section_pages (task 3), oa_widgets panes (task 6).
- oa_coreSmoke test to be enabled once tasks 3, 4, 6 land.
- Subspace listing needs oa_subspaces (P3).
