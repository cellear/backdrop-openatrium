# Entity API compatibility (entity_compat)

Backdrop replacement for Drupal 7 **Entity API** (`entity` 7.x-1.9) as used by
Panopoly. Backdrop core already has a module named `entity`, so this one has a
different machine name.

## Where Entity API went

| D7 Entity API | Backdrop |
|---|---|
| Entity classes, controllers, `entity_create()`, `entity_access()`, `entity_load_unchanged()`, `entity_delete_multiple()` | Core Entity module (same names) |
| `entity_view($type, $entities, ...)` | Core `entity_view_multiple()` (core `entity_view()` takes one entity object) |
| `entity_metadata_wrapper()`, property info, `entity_load_multiple_by_name()`, CRUD controller (`EntityPlusController`), exportables | Entity Plus, `modules/contrib/entity_plus` (vendored 1.x-1.0.23, unmodified) |
| `entity_load_single()`, `entity_save()`, `entity_delete()`, `entity_id()`, `entity_import()`, `entity_export()`, `entity_type_is_fieldable()`, `entity_form()`, `entity_metadata_view_single()`, `entity_metadata_language_list()`, `entity_property_verbatim_get/set()` | **This module** (thin wrappers) |

What Panopoly and its Panels-family dependencies (CTools, Panelizer,
Fieldable Panels Panes) call from Entity API was surveyed on 2026-12-12; only
the functions above are used. None of them extend Entity API's classes.

## For porters

- Add `dependencies[] = entity_compat` and keep calling the D7 names above.
- Change `entity_view($type, $entities, ...)` to `entity_view_multiple(...)`.
- `entity_access()` and `entity_build_content()` exist in core; core's
  `entity_access()` needs an `EntityInterface` (or NULL) and a `User` (or NULL).
- `EntityAPIController` → `EntityPlusController`;
  `EntityAPIControllerInterface` → `EntityPlusControllerInterface`.

## Tests

`tests/entity_compat.test` (group "Panopoly"), plus Entity Plus's own tests.
