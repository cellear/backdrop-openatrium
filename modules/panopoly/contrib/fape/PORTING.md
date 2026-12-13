# FAPE: Backdrop port notes

Ported from Drupal 7 `fape` 7.x-1.2 (the version Panopoly 7.x-1.x pins, no
patches). The first commit of this folder is the unmodified D7 source, so
`git diff` against it shows every porting change.

## What changed

- **.info**: `backdrop = 1.x`, `type = module`. The D7 Entity API dependency
  is dropped: everything FAPE used from it is in Backdrop core
  (`entity_access()`, `$entity->save()`).
- **Loading**: Backdrop `entity_load($type, $id)` returns one entity.
- **Language**: no `entity_language()`; uses `$entity->langcode`, falling back
  to `LANGUAGE_NONE`.
- **Revisions**: D7's `node_options_[type]` variable became the node type's
  `revision_enabled` / `revision_default` settings. Revisions are offered when
  enabled; the checkbox defaults to "new revision by default" and only users
  with "administer nodes" see it. The log field uses core `#states` instead
  of CTools `#dependency`.
- **Page title** for the node title/author/created pseudo-fields: D7 read
  `['label']` from `TRUE`; the port names them explicitly.
- `drupal_*` calls renamed to `backdrop_*`; `variable_get('anonymous')` is
  `config_get('system.core', 'anonymous')`.

Unchanged: the `admin/field/edit/%/%/%` page, the subform callbacks that
panopoly_magic calls (`fape_field_edit_field_form()`), and
`hook_panels_pane_content_alter()` adding the "Edit field" contextual link to
`entity_field`, `node_title`, `node_author` and `node_created` panes.

## Tests

D7 FAPE had none. `tests/fape.test` (`FapeFieldEditTestCase`) covers field,
title, author and created editing, validation, cancel, access/404, revisions
and the Panels admin link. `tests/smoke.php` renders a real Panels display and
checks the links appear. Run: `scripts/test-site.sh test FapeFieldEditTestCase`.
