# Handoff 2026-12-13: P2 task 3, oa_sections + oa_teams

Done:
- oa_sections and oa_teams ported (modules/oa/oa_core/modules/, notes in
  each PORTING.md); profile enables oa_teams then oa_sections after
  oa_section_context.
- oa_core changes needed by sections (see oa_sections/PORTING.md): node
  grant priority emulation (`oa_core_node_access_records_alter()`), update
  access for unsaved group content (save_draft "Publish"), draft_enabled on
  oa_space/oa_group/oa_section, PHP 8.2 property declarations in
  OaGroupsSelectionHandler, null-safe section layout option.
- Tests: oa_sectionsAccess, oa_sectionsNodePrivateAccess,
  oa_sectionsNodePublicAccess (D7), oa_sectionsTeamsWeb (new: sections.feature
  and teams.feature, reachable parts), plus oa_access team tests and
  oa_core tests: results in the PR.
- By hand (site A): space manager creates a team and a section with
  "Publish"; team page lists members; add/remove member works.

Open / for later tasks:
- Task 6 (oa_buttons): profile order should become ... oa_buttons, then
  oa_sections (its thread asked for oa_sections after oa_buttons). Whoever
  merges second fixes openatrium.info. With oa_buttons,
  `oa_sections_get_best_section()` uses its command buttons again.
- sections.feature's "Discussion Section" type and discussion posts come
  with oa_discussion (P3).
- Path aliases for teams/sections are `content/<title>` here; D7 used the
  space alias (`[node:group-or-section-alias]` token, oa_core).
- Pre-existing exceptions remain: Panelizer "view modes" warnings,
  panels_renderer_ipe html_entity_decode(NULL) (modules/panopoly).
