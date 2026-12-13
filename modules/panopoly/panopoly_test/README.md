# panopoly_test

**Status:** ported. Hidden module with the fixtures Panopoly's Behat features
use: three test content types, two text formats, four Panopoly Magic test
views, Panelizer defaults, two test panes and a pane style. Enable it on a
test site (`module_enable(array('panopoly_test'))`, or `drush en` via
`tests/behat/bin/drush`).

Source: Drupal 7 Panopoly `7.x-1.x`, `modules/panopoly/panopoly_test`.

## What maps where

| Drupal 7 | Backdrop |
|---|---|
| `.info` dependencies | Kept: ctools, image, list, node, options, panopoly_core, taxonomy, text, views, views_content. `entity` → `entity_plus` (its "Rendered entity" Views row plugin is used by `panopoly_test_magic_view_modes`). Added: page_manager, panelizer, panopoly_pages (D7 excluded them from the .info but needed them at runtime: the Panelizer exports, and the `body`/`field_featured_categories`/`field_featured_status` field bases come from panopoly_pages). Dropped: features, strongarm |
| `hook_node_info()` + `node_*`/`menu_*` strongarm variables | `config/node.type.*.json` |
| `panopoly_test.features.field_instance.inc` | `config/field.instance.node.*.json`. Image `max_resolution`/`min_resolution` renamed to `max_dimensions`/`min_dimensions` |
| `field_bundle_settings_node__*` | `config/field.bundle.node.*.json` |
| `panopoly_test.features.filter.inc` (formats `_panopoly_custom`, `_panopoly_custom_kitchen`, no filters) | `config/filter.format.*.json` |
| `panopoly_test.features.wysiwyg.inc` (TinyMCE profiles) | Core CKEditor 5 `editor_settings` on those formats, buttons mapped (TinyMCE `forecolor`, `unlink` and `pdw_toggle` have no CKEditor 5 equivalent; `unlink` → the link button) |
| `panopoly_test.views_default.inc` (4 views) | `config/views.view.*.json`, converted by saving the D7 export on Backdrop (see LEARNINGS/porting.md) |
| `panopoly_test.panelizer.inc` | Unchanged D7 export, loaded via `hook_ctools_plugin_api()` |
| `panelizer_*` strongarm variables | Applied from `legacy/panopoly_test.strongarm.inc` in `hook_install()`, removed on uninstall |
| `date_popup_authored_*` variables | Dropped (module not used on Backdrop) |
| `panopoly_test.features.user_permission.inc` | Granted to the `authenticated` role in `hook_install()` (as in D7: node CRUD for the three types, Panelizer breadcrumbs/content/context/layout/settings for the two panelized ones) |
| `plugins/content_types/` (Simple Pane, Advanced Pane), `plugins/styles/` (Style with settings), `panopoly-test.css`, IPE button alter for test landing pages | Unchanged |
| `behat/` (step subcontexts, fixtures, features) | Not here: `tests/behat/` (`upstream/` unchanged, ported steps in `steps/`). Keeping them out of the module avoids the Drupal Extension finding the subcontexts twice (DOC/behat.md) |

## Waiting on other ports

- **panopoly_magic** (Wave B): the four views are its fixtures
  (`display_type.feature`, `view_modes.feature`, `livepreview.feature`). The
  `allow` options `panopoly_magic_display_type`/`panopoly_magic_view_mode` in
  the view exports only take effect once it is ported.
- **WYSIWYG steps**: `linkit.feature` creates its `panopoly_test_page` fine
  (steps 1-8 pass) but then fails in `WysiwygSubContext`, which still calls
  TinyMCE's `tinyMCE.instances` JS. That is the Behat steps' CKEditor 5
  adaptation, not this module.
- **Media**: nothing in this module depends on it.

## Tests

`tests/panopoly_test.test` (`PanopolyTestTestCase`, 186 assertions) checks
the converted exports (types, fields, formats, Panelizer defaults and
variables, permissions), that the four views validate with no broken
handlers and list Test Pages, that the panes and pane style render, and that
an authenticated user can add each test type (the Test Page renders through
its `radix_bryant` Panelizer default). Runs under the `testing` profile with
`setUp('panopoly_test', 'panopoly_theme')`.
