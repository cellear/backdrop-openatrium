# Handoff 2026-12-13: P2 task 6, layouts/widgets/buttons/site layout

Done:
- backdrop-panopoly PR 69: panels_mini ported (PanelsMiniWebTestCase 54/0).
- command_buttons, oa_responsive_regions (modules/contrib), oa_buttons,
  oa_widgets, oa_layouts (oa_core submodules), oa_site_layout +
  oa_site_layout_defaults (modules/oa). PORTING.md in each.
- Profile enables them (order: ... command_buttons, oa_responsive_regions,
  oa_buttons, oa_teams, oa_sections, oa_widgets, oa_layouts, oa_site_layout,
  oa_site_layout_defaults). Profile installs; front end uses the OA "Modern"
  site template on oa_theme.
- oa_core select2widget AJAX callback now calls backdrop_exit().
- New tests: OaLayouts 51, OaSiteLayout 68, OaWidgets 89, OaButtons 122,
  CommandButtons 145, OaResponsiveRegions 52 (all 0 fails). Regression after
  merging main: all oa_* classes, OaThemes, PE, PanelsCustomerror,
  Select2Widget, og_variables green.
- Screenshots: project files openatrium/layouts/.

For other tasks:
- P3 oa_toolbar: provide mini panels `oa_toolbar_panel` /
  `oa_toolbar_modern_panel`; the site_template alter then stops substituting
  `pane_oa_site_header`.
- P3 oa_contextual_tabs: once enabled, primary tabs return to admin* only
  (the alter checks module_exists).
- oa_appearance: banner/space menu panes. FPP fpid 33 in the Default variant.
