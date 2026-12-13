# oa_buttons: Backdrop port notes

Source: oa_core 7.x-2.92 (modules/oa_buttons).

- Features → config/: `field_oa_node_types` + 4 instances (space, section,
  space_type and section_type terms), 2 conditional_fields deps. legacy/ has
  the D7 exports.
- Dependency on oa_sections dropped (circular in D7). Code that touches
  `field_oa_section_override` / `field_oa_section` checks the instance exists.
- og_vocab: vocab machine names in og_permission checks.
- Cache table schema via `backdrop_get_schema_unprocessed('system', 'cache')`.
- Profile order: command_buttons, oa_buttons, then oa_teams/oa_sections.
- Tests (new): `OaButtonsWebTestCase` 122/0 (site A).
