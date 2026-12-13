# oa_sections: Backdrop port notes

Source: oa_core 7.x-2.92 (Open Atrium 7.x-2.652). The first commit on this
module is the unmodified D7 code.

## Features → config

- The oa_section node type, section_type vocabulary, the body / og_group_ref
  instances on oa_section and field_oa_section_layout live in oa_core
  (see its PORTING.md). This module adds the rest as JSON in `config/`:
  field bases field_oa_group_ref, field_oa_team_ref, field_oa_user_ref,
  field_oa_section, field_oa_section_weight, field_oa_section_type_menu,
  field_oa_icon_class, field_oa_icon_image; their instances on oa_section and
  section_type; field_oa_section_override on oa_section; the "Space" field
  group; field bundle settings; views oa_sections_section_types (the
  `node/add/oa-section` chooser, an admin_views system display) and
  open_atrium_section_pages.
- reference_option_limit settings (`options_limit*`) are in
  `$instance['settings']`: Backdrop drops unknown top-level instance keys.
- The Views filter on `taxonomy_vocabulary.machine_name` became
  `taxonomy_term_data.vocabulary`.
- Strongarm: comment and node type options are oa_core's
  node.type.oa_section config (now with `menu_options` main-menu, as D7, and
  save_draft on). Panelizer settings are set by oa_core.
  `date_popup_authored_*`, `diff_*` (oa_diff, task 7), `og_menu_enable_*`
  (og_menu isn't used) and `additional_settings__active_tab_*` are not
  carried over.
- D7 exports are kept in `legacy/`, unused.

## Code

- OA_GROUP_FIELD / OA_TEAM_FIELD / OA_USER_FIELD are wrapped in
  `if (!defined())` (oa_core defines them too).
- `oa_sections_get_icons()` filters terms on `vocabulary` (no vid).
- `oa_sections_get_best_section()` works without oa_buttons (task 6): with
  no command buttons it returns the current section.
- `oa_sections_install()` clears Entity Plus's property info cache: OG adds
  `og_group_ref__og_membership` properties per bundle, and instances
  installed from config don't clear it ("Unknown data property" on the first
  node save).
- Dependencies: oa_buttons dropped (optional, as D7's features_exclude);
  features/strongarm/features_template replaced by config.

## Changes made in oa_core for sections

- `oa_core_node_access_records_alter()`: Backdrop dropped grant priority,
  so a restricted section's priority-1 `oa_access` grant no longer replaced
  og_access's grant for every member of a private space. oa_core now keeps
  only the highest-priority grants, running last
  (`oa_core_module_implements_alter()`) because og_subgroups' alter adds
  og_access grants too.
- `oa_core_node_access()`: 'update'/'delete' on an unsaved group content
  node checks the OG permissions of the spaces in its audience field, so
  Backdrop's save_draft shows "Publish" / "Save as draft" to space members
  as Drupal 7 did (D7 save_draft only checked the 'save draft' permission).
- node.type.oa_space / oa_group / oa_section get `draft_enabled`
  (save_draft's install only covers types that exist when it is enabled).
  oa_coreSpacesWeb now presses "Publish".
- `OaGroupsSelectionHandler` declares its properties (PHP 8.2).

## Tests

- D7 tests ported: oa_sectionsAccess, oa_sectionsNodePrivateAccess,
  oa_sectionsNodePublicAccess (they need oa_teams too).
- New `oa_sectionsTeamsWeb` covers sections.feature and teams.feature as
  far as P2 reaches: team-restricted section 200/403, the section type
  chooser (one type redirects, several are listed), creating a section and
  a team with "Publish", team members pane, adding and removing members.
  Discussion posts and the "Discussion Section" type come with P3 apps.
- Remaining exceptions are pre-existing: Panelizer "view modes" warnings
  and panels_renderer_ipe `html_entity_decode(NULL)` (both in
  modules/panopoly).

## Later changes

- P3 task 1 (oa_discussion): `oa_sections_query_entityreference_alter()`
  uses `$query->getMetaData()`; Backdrop's `alterMetaData` is protected, so
  every form with an `oa_section_ref` select fataled.
