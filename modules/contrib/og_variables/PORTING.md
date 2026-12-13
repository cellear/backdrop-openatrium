# og_variables (Backdrop shim)

**Not a port.** Decision 5 of `DOC/open-atrium-plan.md`: don't port Variable /
variable_realm / variable_store or the D7 og_variables realm. This is a new,
small module with the same name, so `dependencies[] = og_variables` and
OA's calls keep working.

Reference: og_variables 7.x-1.0 as shipped in openatrium-7.x-2.652, plus its
callers: oa_variables (`oa_variable_get/set`), oa_layouts, oa_wiki,
oa_worktracker (`variable_get_value`, `hook_strongarm_alter` of
`variable_realm_list_og`), oa_clone (`variable_store_list_all`), oa_site_layout
(`variable_realm_get('og', 'node_N', ...)`), oa_basetheme
(`variable_get_value(..., array('defaults' => ...))`).

## What it does

- Storage: table `{og_variables}` (group_type, gid, name, serialized value).
  Names are the D7 variable names.
- Site-wide values: `hook_og_variables_info()` maps a name to a config
  file/key (`site_name` → `system.core:site_name`). Unmapped names fall back to
  the declared default.
- Lookup: group → ancestors (og_subgroups, first parent with user
  inheritance, nearest first, as D7) → site config → caller default →
  declared default.
- `og_variables.settings:variables` = D7 `variable_realm_list_og` (which
  variables groups may override: per-group form + context overrides). Modules
  add names with `og_variables_allow()` in hook_install instead of
  strongarm_alter.
- Group context: in hook_init, if `og_context()` is set, the group values of
  the allowed, config-mapped variables are written to the global `$config`
  override array (the settings.php override mechanism) and the `config()`
  static is reset, so plain `config_get()` sees them, like D7 `variable_get()`
  under variable_realm. Stored config is never written.
  `og_variables_get_global()` returns the non-group value.
- UI: `admin/config/group/variables` (choose variables; perm
  `administer og variables`) and `group/%/%/admin/variables` (per-group
  form, OG perm `manage variables`, linked from the OG group admin page).
- Overrides are deleted with their group entity.

## API

`og_variables_get($name, $default, $gid, $group_type)`,
`og_variables_set($name, $value, $gid, $group_type)`,
`og_variables_del($name|NULL, $gid, $group_type)`,
`og_variables_list($gid, $group_type, $inherited)`,
`og_variables_get_global()`, `og_variables_lineage()`,
`og_variables_allowed()/allow()/disallow()`, `og_variables_apply_context()`.
`$gid` NULL = current OG context. Hooks in `og_variables.api.php`.

D7 compatibility (og_variables.compat.inc, each defined only if missing):
`variable_realm_get/set/del` (realm 'og', key 'node_123'),
`variable_store_list_all`, `variable_get_value`, `variable_set_value`,
`variable_cache_clear`.

## Differences / gaps

- No AJAX autosave or per-tab save/reset buttons on the group form (D7 altered
  variable_realm's form); one Save + one Reset. `hook_form_variable_realm_edit_variables_form_alter`
  (oa_layouts) has no target: alter `og_variables_group_form` instead.
- No hook_variable_info / variable groups: OA modules' `*.variable.inc` must
  become `hook_og_variables_info()` with config mappings (P2, oa_core).
- Only the 'og' realm. Other realms in the compat functions read/write the
  site-wide value.

## Tests

`tests/og_variables.test` (+ `og_variables_test` module): API get/set/del,
defaults, fallback, compat wrappers, subgroup inheritance, context overrides,
a real page request in node group context (title shows the group site name),
both forms and access. 3 classes, 145 passes, 0 fails.
