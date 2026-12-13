# panopoly_core

**Status:** ported. Installs with the `panopoly` profile on Backdrop 1.35.2,
with the Panels-family ports in `../contrib/` (see "Panels family" below).

Source: Drupal 7 Panopoly `7.x-1.x`, `modules/panopoly/panopoly_core`.

## What maps where

| Drupal 7 | Backdrop |
|---|---|
| `panopoly_core.info` dependencies | `taxonomy` stays first (tested). date/date_api/date_popup/date_views → core `date`; entity → core `entity`; entityreference, field_group, field_sql_storage, image, list, menu, views → core; pathauto → core `path`; token, transliteration → core APIs (no module) |
| features, strongarm, defaultconfig | Dropped. Exports became files in `config/` or settings in `hook_install()` |
| jquery_update (+ `jquery_update_jquery_version`) | Dropped; core ships current jQuery |
| apps (`hook_apps_app_info`, `hook_apps_servers_info`, `apps_allow_voting`) | Dropped. The Apps "configure" form is now `admin/config/panopoly/core` |
| `panopoly_core_configure_form` variables | `config/panopoly_core.settings.json` (`breadcrumb_title`, `override_jquery_ui_theme`) |
| Taxonomy export `panopoly_categories` | `config/taxonomy.vocabulary.panopoly_categories.json` |
| Field base + instance `field_featured_image` | `config/field.field.*.json`, `config/field.instance.*.json` |
| `field_bundle_settings_taxonomy_term__panopoly_categories` | `config/field.bundle.taxonomy_term.panopoly_categories.json` |
| Roles `administrator`, `editor` | `config/user.role.*.json` |
| View `panopoly_taxonomy` | `config/views.view.panopoly_taxonomy.json`. The `panel_pane` display became a `block` display that takes the term ID from the URL |
| `date_format_*`, `date_first_day`, `hook_date_format_types/formats` | Set in `system.date` by `hook_install()` |
| `pathauto_update_action`, Categories URL pattern | Set in `path.settings` by `hook_install()` |
| `hook_preprocess_page()` breadcrumb title | `hook_preprocess_breadcrumb()` (breadcrumb is a Layout block in Backdrop) |
| `hook_library_alter()` jQuery UI theme | `hook_library_info_alter()`, paths now `core/misc/ui/...` |
| `panopoly_core.profile.inc` install tasks | Dropped; Backdrop's installer handles locale and dependency resolution |
| Update hooks 7001–7111 | Dropped (`hook_update_last_removed()` returns 7111) |
| Migrate demo-content helpers | Kept; no-op unless the `migrate` module is enabled |

## Panels family

All D7 dependencies are declared again: ctools, page_manager, views_content,
panels, panels_ipe, panelizer, fieldable_panels_panes, panels_breadcrumbs,
pm_existing_pages, views_autocomplete_filters, libraries (ports in
`../contrib/`).

- `panopoly_core.panelizer.inc`: Panelizer default displays for Categories
  terms (layouts `radix_burr`, `radix_boxton`, `radix_phelan`, which come with
  panopoly_theme; until it is ported, term pages render empty).
- `_panopoly_core_install_panels_settings()` (in the .install file) applies the
  CTools / Page Manager / Panels / Panelizer variables from the D7 exports in
  `legacy/` and grants the Panels / Page Manager permissions to administrator
  and editor. The ports still use `variable_get()`; convert to config when
  they do.
- Not restored yet: D7 `hook_modules_enabled()` granted `administer panelizer
  taxonomy_term panopoly_categories *` permissions.

## Tests

`panopoly_core_dependencies.feature` (taxonomy at dependency position 0)
passes when its step logic is run against the installed site. There is no
Backdrop Behat driver yet, so it was run as a PHP script, not through Behat.
