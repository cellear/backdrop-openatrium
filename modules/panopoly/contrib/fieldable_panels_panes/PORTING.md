# Fieldable Panels Panes: Backdrop port notes

Ported from Drupal 7 `fieldable_panels_panes` 7.x-1.13 (the version Panopoly
7.x-1.x pins, no patches). The first commit of this folder is the unmodified
D7 source, so `git diff` against it shows every porting change.

## What changed

- **Entity**: new `FieldablePanelsPane` entity class (Backdrop requires one).
  `PanelsPaneController` now extends `DefaultEntityController`; `save()` still
  accepts plain objects and copies `fpid`/`vid` back to the caller's object,
  as D7 code expects.
- **Pane types (bundles)**: were CTools exportables in the
  `{fieldable_panels_pane_type}` table. Now config files
  `fieldable_panels_panes.type.[name].json`. The default "Panels Pane" type
  ships in `config/`. The CTools Export UI plugin is replaced by plain pages at
  the same paths (`admin/structure/fieldable-panels-panes`, `/add`, `/import`,
  `/[type]/edit|delete|export|list|add`). Import needs the
  "synchronize configuration" permission.
- **Settings**: `fpp_*` variables are now `fieldable_panels_panes.settings`
  config. `update_1000()` migrates D7 types and variables.
- **Default views**: exported to `config/views.view.*.json`.
- **CTools and Panels are optional**. With CTools, per-pane access rules use
  `ctools_access()` and the access UI; without it, the `role` and `perm`
  access plugins are evaluated by `fieldable_panels_panes_check_access_rules()`
  and any other plugin denies access. The Panels content type plugin
  (`plugins/content_types`) and Panelizer entity plugin are unchanged D7 code
  that only loads when CTools/Panels/Panelizer are enabled. The Panels
  content type is exercised by the Panels tests; with CTools enabled,
  `ctools_access()` decides per-pane access, so D7 numeric role IDs in saved
  access rules depend on how the CTools port maps roles.
- **Path module clash**: Backdrop core Path implements hook_entity_insert/
  update for every entity and treats `$entity->path` as an alias array; FPP's
  `path` is the title-link URL. The controller hides it while generic entity
  hooks run.
- **Title element**: Backdrop has no `html_tag` theme hook; the `<h2>` title
  is built by `fieldable_panels_panes_title_pre_render()`.
- **Removed** (no Backdrop counterpart in Panopoly's scope): Services, Migrate,
  Inline Entity Form, Entity Translation and entitycache integrations.

## Tests

Registered in `fieldable_panels_panes.tests.info`; all 7 classes pass on
Backdrop 1.35.2 (659 assertions, 0 fails, 0 exceptions, 2026-12-12):
permissions, entity form, locale, file access, path aliases (D7 "Pathauto"
test; Pathauto is in Backdrop core's Path module), with Panels, and with
Panels + Entity Plus. The two Panels classes ran against the in-progress
CTools (branch claude/project-thread-gvc726) and Panels
(claude/project-thread-faufup, 3463b50) ports, with one local fix to Panels'
flexible.inc (`${row}` string interpolation is deprecated on PHP 8.2+ and
SimpleTest counts it as an exception; reported to the Panels port).

Test changes are limited to Backdrop API renames plus:
- Devel Generate image → SimpleTest's own PNG test image.
- `variable_set()` → `config_set()`, `entity_language()` → `$fpp->language`.
- file access test: `field_info_cache_clear()` after creating the field over
  HTTP (the runner process had a stale field cache).
- path test: link to the created node instead of hard-coded `node/1`
  (Backdrop's standard profile already creates node 1).
- Panels test module `fpp_with_panels_test` now depends on `panels` itself
  (FPP no longer does); the Entity test enables `entity_plus`.

`fpp.with_panelizer.test` has no test methods upstream (a @todo), so it is
not registered. `fpp.services.test` and `fpp.with_revisioning.test` were
dropped.

## Running the tests

Backdrop's test runner uses the standard profile, so a copy of this folder
must be in `<backdrop>/modules/` (and not also under `profiles/panopoly/`, or
the runner rejects the test list). `php -S` needs a router script that sets
`$_GET['q']`, otherwise single-segment paths like `/user` render the home page
and every login fails.

Last updated: 2026-12-12 by claude
