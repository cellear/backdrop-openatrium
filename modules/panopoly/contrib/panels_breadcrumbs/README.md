# Panels Breadcrumbs (Backdrop port)

Port of Drupal 7 [panels_breadcrumbs](https://www.drupal.org/project/panels_breadcrumbs)
7.x-2.4 (the version Panopoly 7.x-1.x pins), commit `ea4e51a6`. Original
`README.txt` and `CHANGELOG.txt` are kept unchanged.

## Changes from D7

- `.info`: `backdrop = 1.x`, `type = module`. Still depends on `ctools`,
  `page_manager` and `panels`, which have no Backdrop port yet, so the module
  cannot be enabled on a real site until those land.
- `drupal_*()` calls renamed to their `backdrop_*()` equivalents
  (`static`, `alter`, `attributes`, `set/get_breadcrumb`, `build_form`,
  `set_message`, `goto`).
- Panelizer page callbacks return the render array instead of calling
  `drupal_set_page_content()` (removed in Backdrop).
- The Substitutions fieldset renders its table as a child element, since
  Backdrop's `theme_fieldset()` ignores `#value`.

## Tests

The D7 module ships no tests. `tests/smoke-test.sh` enables the module with
the CTools, Page Manager and Panels ports in `modules/contrib`, checks every
hook and callback except the Panelizer ones (26 checks, including the real
CTools plugin system picking up the `page_breadcrumb` override), uninstalls,
and fails on any PHP notice. Panelizer integration is still untested.
