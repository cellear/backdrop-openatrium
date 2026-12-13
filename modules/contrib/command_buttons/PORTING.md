# command_buttons: Backdrop port notes

Source: command_buttons 7.x-1.15 (first commit in this repo is unmodified).

- Entity: `CommandButton` (extends core `Entity`) with `ButtonController`
  (extends `EntityDatabaseStorageController`): access(), timestamps in
  preSave(), save() returns the entity (D7 callers rely on it), create()
  defaults, export() as D7-style JSON. Entity API dependency dropped.
- Exportable defaults: `hook_default_command_button()` still works. Items may
  be objects, arrays or D7 `entity_import()` JSON. `command_buttons_defaults_rebuild()`
  creates missing ones (by machine name) on every `hook_modules_enabled()`;
  deleting a module-provided button re-creates it (D7 exportable behaviour).
- node/add buttons: created for every node type on install and on every
  `hook_modules_enabled()` (types installed from config don't always reach
  `hook_node_type_insert()`); `hook_node_type_delete()` uses `$info->type`.
- Features → config/: 9 fields, 10 instances, field_group `group_icons`,
  2 conditional_fields dependencies, the admin view
  `views.view.command_buttons_entities`. D7 exports kept in legacy/.
  Link instances needed `attributes.configurable_class` (Backdrop link warns).
- `command_buttons_get_bundle_labels()` reads hook_entity_info() directly:
  entity_get_info() recursed from hook_permission()/field_extra_fields.
- Kept D7 quirk: the per-command CSS class is lost when an item class is
  given (array `+` merge).
- Tests (new; D7 had none): `CommandButtonsWebTestCase` 145/0 (site B),
  with hidden `command_buttons_test` module.
