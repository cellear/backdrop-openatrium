# oa_teams: Backdrop port notes

Source: oa_core 7.x-2.92 (Open Atrium 7.x-2.652). The first commit on this
module is the unmodified D7 code.

## Features → config / code

- `config/`: node type oa_team (comments off, save_draft on), field base
  field_oa_team_users, instances body / field_oa_team_users / og_group_ref
  on oa_team, field bundle settings, views oa_team_list and
  open_atrium_team_filters.
- Panelizer default (`oa_teams.panelizer.inc`) and the "Team Edit Page"
  page manager handler (`oa_teams.pages_default.inc`) stay as CTools
  exports. `panelizer_defaults_node_oa_team` is set in hook_install().
- Team permissions (panelizer etc.) are applied by oa_permissions when
  oa_teams is enabled.
- D7 exports are kept in `legacy/`, unused.

## Code

- Entity Reference selection plugin "oa_teams" (used by field_oa_team_ref)
  is declared with `hook_entityreference_selection_plugins()`; the class
  implements `EntityReferenceSelectionHandlerInterface` and is autoloaded.
- `oa_teams_add_member()` / `oa_teams_remove_member()` set the field values
  and `node_save()` instead of `entity_metadata_wrapper()`.
- The "Add Team Member" pane reloads the team before saving: the node in
  the form (from the Panels context) had lost its og_group_ref values, so
  saving it removed the team from its space and the team page went blank.
- The remove-member callback returns 404 for a bad team or user.
- D7's `oa_core_form_oa_team_node_form_alter()` (declared here) is now
  `oa_teams_form_oa_team_node_form_alter()`.
- `oa_users_picture()` (oa_users, task 5) is optional in the members pane.
- `oa_teams_install()` clears Entity Plus's property info cache (see
  oa_sections/PORTING.md).

## Tests

D7 had none. Covered by oa_sections' `oa_sectionsTeamsWeb` and the oa_access
team tests (`OpenAtriumAccessTestCase`).
