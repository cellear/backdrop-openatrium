# panopoly_admin

**Status:** ported from Drupal 7 Panopoly 7.x-1.x (Wave B, B5).

Administrative dashboard and related editing interfaces: the Panopoly admin
section (`admin/panopoly`) with the layout, page and pane libraries and the
Panopoly settings pages, the Panels-based node edit page, node form
improvements, and Panopoly's default administrator/editor permissions.

## What maps to what

| Drupal 7 | Backdrop |
|---|---|
| `panopoly_admin_*` variables (strongarm/settings form) | `panopoly_admin.settings` config (`machine_name`, `front_page_and_sticky`, `link_description`, `advanced_plugins`) |
| `hook_apps_app_info()` "configure form" → `admin/panopoly/settings/<module>` | Unchanged: any module with package "Panopoly" that implements it gets a settings page |
| Page Manager pages (layout/page/pane libraries) and `node_edit_panel_context` | Unchanged D7 exports in `panopoly_admin.pages_default.inc` |
| CTools content type plugins (`plugins/content_types/`) | Ported: Backdrop role names, vocabulary machine names, `path_get_pattern_by_entity_type()`, `$entity->uri()` |
| defaultconfig permissions + `panopoly_admin_install()` (all permissions to administrator, `user_admin_role`) | `_panopoly_admin_grant_permissions()` in `hook_install()` and `hook_modules_installed()`; `system.core:user_admin_role = administrator`, so core grants later modules' permissions |
| Pathauto: hidden `path[pathauto]` checkbox, "magically generated" placeholder | Core's `path[auto]` checkbox, decided in a validate handler (node buttons have their own `#submit`) |
| `date_popup_authored` tweaks | Applied to core's `html_datetime` "Authored on" element |
| Save Draft "Save" label for published content | Backdrop save_draft says "Update"; relabelled "Save" as in D7 (features press "Save") |
| navbar, admin, admin_menu, breakpoints, backbone/underscore | Dropped: core admin bar. Editor gets "access administration bar" instead of "access navbar" |
| jquery_update, defaultconfig, features, strongarm | Dropped |
| `admin_toolbar` variable | Dropped (D7 Admin module setting) |
| `panopoly_admin_menu_link_alter()` (reparent settings links) | Dropped: Backdrop parents them by path |

The profile (`panopoly.info`) now enables panopoly_admin plus module_filter,
save_draft and simplified_menu_admin (D7 enabled those from the profile), and
`panopoly.install` sets Pathauto's D7 default node pattern
`content/[node:title]`.

## Tests

`tests/panopoly_admin.test` (`PanopolyAdminWebTestCase`, panopoly profile):
permissions for both roles, admin section pages and settings form, layout
enable/disable callback, the advanced-plugin filter of the Add content modal,
node form changes, and the scenarios of `pathauto_administrator.feature` and
`pathauto_editor.feature` on the Content Page type.

Behat: `pathauto_*.feature` and `advanced_widgets.feature` need panopoly_test
(the `panopoly_test_page` type and the "Panopoly Test Advanced" pane
category). The steps for "Panopoly admin 'Use Advanced Panel Plugins' is
enabled/disabled" now set `panopoly_admin.settings:advanced_plugins` through
`setPanopolyConfig()` in `tests/behat/steps/panopoly_test.behat.inc`.

## Known gaps

- Default Content (`machine_name_fs`) has no Backdrop port; the alter is kept
  and does nothing.
- Panels IPE logs a PHP 8 deprecation (`html_entity_decode(NULL)` in
  `panels_renderer_ipe::render_pane_content()`) for empty panes without an
  admin title. That is in the Panels port, not this module.
