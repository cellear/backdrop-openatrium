# Handoff 2026-12-13: og_variables shim (P1 task 4)

## Outcome
New module `modules/contrib/og_variables` (not a port, decision 5): per-group
overrides of config values. Details, API and gaps in its PORTING.md.
SimpleTests: OgVariablesApiTestCase 41/0, OgVariablesSubgroupsTestCase 12/0,
OgVariablesContextTestCase 92/0 (site B, `scripts/test-site.sh test ...`).

## What worked
- Group values applied to plain `config_get()` in an OG context via the global
  `$config` override array; checked with a real page request (og_context node
  handler): page `<title>` shows the space's site name.
- D7 Variable API wrappers (`variable_realm_get/set/del`,
  `variable_store_list_all`, `variable_get_value`) so oa_variables, oa_clone,
  oa_site_layout, oa_worktracker and oa_basetheme calls work unchanged.

## What didn't / gotchas
- `og_variables_enable()` collided with hook_enable(); API renamed to
  `og_variables_allow()/disallow()/allowed()`, info getter to
  `og_variables_get_info()` (hook stays `hook_og_variables_info`).

## For P2 (oa_core / oa_variables)
- Convert each OA `*.variable.inc` (hook_variable_info) to
  `hook_og_variables_info()` with `config`/`key` mappings, and the
  `variable_realm_list_og` strongarm + `hook_strongarm_alter`s to
  `og_variables_allow()` calls in hook_install.
- `oa_layouts_form_variable_realm_edit_variables_form_alter` → alter
  `og_variables_group_form`.
- Not added to openatrium.info (P2 task 1 does that).

## Files
modules/contrib/og_variables/*, DOC/dependency-catalog.md (og_variables row),
LEARNINGS/porting.md (2 bullets), this file.
