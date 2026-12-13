# Drupal 7 exports

Unmodified copies of Drupal 7 panopoly_core export files.

- `panopoly_core.strongarm.inc` and `panopoly_core.features.defaultconfig.inc`
  are read once by `_panopoly_core_install_panels_settings()` in
  `../panopoly_core.install`, which applies the CTools / Page Manager / Panels /
  Panelizer variables and the Panels permissions. The CTools, Panels and
  Panelizer ports still use `variable_get()`, so the values apply unchanged.
  The other entries (apps, jquery_update, pathauto, date formats, roles) are
  skipped: they are handled in `panopoly_core_install()` or by config/.
- The Panelizer default displays moved to `../panopoly_core.panelizer.inc`
  (loaded through `hook_ctools_plugin_api()`).

When the ports move their settings to Backdrop config, convert these into
config files and delete this folder.
