# oa_wizard: Backdrop port notes

Source: oa_wizard 7.x-2.3 (Open Atrium 7.x-2.652). The first commit on this
module is the unmodified D7 code. P3 task 10.

- Entity: `oa_wizard` is an Entity Plus exportable entity (class `OaWizard`
  in `includes/oa_wizard.entity.inc`, `EntityPlusControllerExportable`).
  Default `section_wizard` / `space_wizard` come from
  `hook_default_oa_wizard()` via `entity_plus_import()`; install and
  `hook_modules_enabled()` call `entity_plus_defaults_rebuild()`. As on D7,
  deleting a default wizard reverts it to code.
- Features field bases/instances (`field_wizard_steps`, `field_wizard_type`)
  and the `oa_wizard_entities` admin view → `config/`. Originals in `legacy/`.
- Title callbacks `oa_wizard_entities_title()` / `oa_wizard_entity_title()`
  were referenced but missing in D7: added.
- Modal callback: `entity_create('node')` + `node_object_prepare()`; prints
  `ajax_render()` then `backdrop_exit()`; returns `MENU_ACCESS_DENIED`.
- Delete confirm used `command_buttons_entities_title()`: now `t('Wizard')`.

Tests: `tests/oa_wizard.test` (OaWizardWebTestCase): defaults, admin pages,
the space wizard modal (title, steps setting, 403s).
