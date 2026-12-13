# oa_core: Backdrop port notes

Source: Open Atrium 7.x-2.652, oa_core 7.x-2.92 (first commit on this
module is the unmodified D7 code). P2 task 1 ports the base module and the
submodules oa_config, oa_variables, oa_update, oa_section_context. The other
submodules (oa_buttons, oa_sections, oa_teams, oa_users, oa_widgets,
oa_subspaces, oa_layouts, ...) are ported by later P2 tasks.

## Features → config

- Node types oa_space, oa_group, oa_section; vocabularies space_type and
  section_type; field bases/instances; image styles; views
  (oa_core_space_types, open_atrium_content, open_atrium_groups,
  open_atrium_user_filters) are JSON in `config/`.
- The D7 export files are kept, unused, in `legacy/` for reference
  (field_base, field_instance, filter, taxonomy, strongarm, views_default,
  oa_layouts panelizer strongarm).
- Strongarm variables became config set in `oa_core_install()`
  (og.settings, path.settings patterns, mimemail.settings) or
  `oa_core.settings` (see `oa_core_config_info()`): oa_use_ajax,
  oa_default_path_alias, oa_core_group_reference_default_current,
  file_entity_default_allowed_extensions,
  login_destination_preserve_destination. `hook_oa_settings_form`
  implementers should store their settings there too.
- Default terms (space/section types) are created by
  `oa_core_create_default_terms()` at install; features_template revert
  helpers in oa_core.util.inc are no-ops.

## Moved here from other D7 modules (later tasks must not re-export)

- Panelizer defaults for oa_space, oa_group, oa_section (D7
  oa_layouts.panelizer.inc) are in `oa_core.panelizer.inc`. Panelizer
  per-bundle variables are set by `oa_core_set_panelizer_variables()`.
  Task 6 (oa_layouts) must not export them again.
- The oa_section node type, section_type vocabulary and the
  field_oa_section_layout / og_group_ref fields on oa_section live here
  so a space page renders. Task 3 (oa_sections) adds the remaining section
  fields and settings.

## OG

- Field instances installed from config don't fire
  `hook_field_create_instance()`, so OG never creates default roles or the
  `og_user_node` field. `oa_core_install()` calls
  `og_field_create_instance()` for the group_group instances. Task 5
  (oa_users) must not ship a conflicting og_user_node config.
- og_context negotiation (oa_core_url, node, sessions) is set by
  oa_config's install.

## API changes

- Constants (OA_PARENT_SPACE, OA_GROUP_FIELD, OA_TEAM_FIELD,
  OA_USER_FIELD, OA_SESSION_SECTION) are wrapped in `if (!defined())`:
  submodules that also define them must do the same.
- Entityreference selection plugins: `hook_entityreference_selection_plugins()`
  + classes in `plugins/entityreference/selection/` (og_subspaces,
  oa_groups_selection), autoloaded.
- Queries touching fields owned by later tasks (og_user_inheritance,
  field_oa_section_weight, field_oa_team_users, OA_USER_FIELD /
  OA_TEAM_FIELD) are guarded with `field_info_field()`.
- Flag joins use `flag_name` (Backdrop {flagging} has no fid).
- `install_task` is read with `state_get()`.
- `hook_preprocess_html` → `hook_preprocess_page` (`$vars['classes']`).
- `_oa_core_panels_drop_missing_styles()` drops pane/region styles whose
  plugin doesn't exist yet (oa_styles comes with task 6), so regions still
  render.
- The "You are the group manager" OG markup is left as D7 shows it.

## Dependencies dropped

- paragraphs: oa_related (P3) needs it; the vendored paragraphs runs a DB
  query in `hook_requirements('install')` and breaks profile install.
- oa_buttons, oa_sections, oa_teams, oa_subspaces: D7 cycles, enabled by
  the profile instead once ported.

## Tests

- `tests/oa_coreBase.test` (profile openatrium, test mail collector in
  state). New `oa_coreSpacesWeb` covers creating public/private spaces,
  manager role, private access. oa_corePermissionWeb and the two unit tests
  are ported. oa_coreSmoke is not listed yet (needs tasks 3, 4, 6).
- Each test file declares `$profile = 'openatrium'` so test-site.sh runs it
  on site A.
- Exceptions in web tests were the Panelizer warning
  ("Undefined array key view modes", PanelizerEntityDefault.class.php): gone
  since task 4 added `comment` to the profile.

## Added by P2 task 4 (messages + river)

- `config/filter.format.full_html.json`: the D7 export's Full HTML format
  (no filters), used by oa_messages and mimemail.
- `oa_core_views_handler_filter_node_access` replaces core's node access
  Views filter (Backdrop leaves gid/realm unqualified; ambiguous next to
  og_membership, so OA views were empty for non-admins).
- `views_handler_filter_entityreference_autocomplete` wraps a single exposed
  id in an array (PHP 8 TypeError in the many-to-one helper).
- `oa_core_configure_form()` sets `#config` = oa_core.settings
  (system_settings_form() saves nothing without it on Backdrop).
- See modules/oa_messages/PORTING.md.

## Later changes

- P2 task 5: `oa_core_default_page_manager_pages_alter()` drops missing
  styles from Page Manager *pages* too (node/%/members logged a Panels
  render_region warning).
