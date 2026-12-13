# oa_worktracker: Backdrop port notes

Source: oa_worktracker 7.x-2.11 (Open Atrium 7.x-2.652). The first commit on
this module is the unmodified Drupal 7 code.

## Features → config

- `config/`: node type oa_worktracker_task (title label "Name", comments open,
  threaded, no subject, revisions on, no preview, save_draft on), field bases
  field_oa_worktracker_assigned_to / _priority / _task_status / _task_type,
  their instances plus body ("Description"), field_oa_media, oa_section_ref,
  og_group_ref, og_vocabulary on the Task, comment_body on its comments, the
  message instances of oa_worktracker_task_update, field groups, field bundle
  settings, view oa_worktracker, and `oa_worktracker.settings`.
- comment_alter's per-instance flag moved from the top-level `comment_alter`
  key into `$instance['settings']` (Backdrop drops unknown top-level keys).
- View: the task_list display's `field_oa_worktracker_duedate` column is
  dropped (oa_worktracker_duedate isn't ported, see below).
- Message type oa_worktracker_task_update stays a `hook_default_message_type()`
  export (`oa_worktracker.message_types.inc`); hook_install() creates it and
  re-applies its display settings, as oa_messages does.
- Panelizer defaults (`oa_worktracker.panelizer.inc`: Tasks Section layout,
  Task page, Task featured) and the "Task Edit Page" Page Manager handler
  stay CTools exports. `panelizer_defaults_node_oa_worktracker_task` is set in
  hook_install().
- defaultconfig permissions are granted in hook_install(): comment
  permissions to authenticated and administrator, "view comment alterations
  in oa_worktracker_task" to anonymous and authenticated. Task OG/node
  permissions for administrators come from oa_adminrole, called explicitly
  (its hook_modules_installed() only sees hook_node_info() types).
- D7 exports are kept in `legacy/`, unused.

## Variables

- `hook_variable_info()` → `hook_og_variables_info()` (config
  `oa_worktracker.settings`), so spaces can override them on the og_variables
  group form. hook_install() allows the five names for groups (D7:
  hook_strongarm_alter() on variable_realm_list_og; oa_variables already
  listed four of them).
- `oa_worktracker_variable_get()` replaces `variable_get_value()`: it reads
  the value for the Task's space, or for `oa_core_get_space_context()`. The
  og_variables shim only applies an OG context found in hook_init(), and
  node/add has none.
- Settings page `admin/openatrium/worktracker` (D7: Variable's group form) is
  `oa_worktracker.admin.inc`; the allowed-values variables use core's
  `options` element (options_element is in core since Backdrop 1.12, so the
  dependency is now `options`), stored as D7's
  `array('options' => ..., 'default_value' => ...)`.
- The allowed values callback marks its result uncacheable: Backdrop's
  `list_allowed_values()` would otherwise keep one space's values for the
  whole request.

## Code

- Entity Reference selection plugin `oa_worktracker_assigned` is declared
  with `hook_entityreference_selection_plugins()`; the class implements
  `EntityReferenceSelectionHandlerInterface` and is autoloaded. Local members
  are read from {og_membership} directly (D7 used an EntityFieldQuery).
- The "Rendered entity" pane (`entity_view`) used by the Task page came from
  D7 Entity API; this module carries a port in `plugins/content_types/`.
- Form alters read field languages from the widgets (`#language`); Backdrop
  forms have `langcode`, not `language`.
- "Copy for multiple" copies Tasks with oa_clone (a dependency, as in D7);
  `testCopyForMultiple` covers it.
- The comment_alter diff theme override renders its table with
  `backdrop_render()` (D7 passed render-array keys to `theme('table')`).
- `hook_node_view()` themes the author account (Backdrop nodes have no
  `name`).
- Not ported: oa_worktracker_duedate (optional D7 submodule; in `legacy/`).

## Changes elsewhere

- oa_sections: `oa_sections_query_entityreference_alter()` used
  `$query->alterMetaData` (protected on Backdrop) and `condition('1', '0')`
  (Backdrop quotes it as a column). First hit by the Task's Section field.
- oa_core: `oa_core_node_insert()` resets the node cache for all group
  content, not only spaces/sections. OG loads the node while its fields are
  being inserted (cardinality check on og_group_ref), so Backdrop's
  persistent node cache kept a copy without the fields saved after it.
- oa_sectionsTeamsWeb: apps add section types, so the "one section type"
  check deletes all but the profile's first type.
- backdrop-panopoly PR 72 (views panes: NULL exposed values, PHP 8.1) and
  PR 71 (comment panes need a Comment entity), synced.

## Tests

D7 had none. New `oa_worktrackerWeb` (OA - Work Tracker) covers
worktracker.feature: a space manager creates and assigns a task with
"Publish" (members only in "Assigned to", configured defaults, "Task ... has
been created.", High / Open shown), the Tasks section lists open tasks and
hides closed ones; plus a status change from a comment (comment_alter, one
"Task update" message referencing the comment, no generic comment message),
the settings form (saving, numeric-key validation) and per-space overrides.
