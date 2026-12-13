# panopoly_theme

Backdrop port of Panopoly Theme (Panopoly 7.x-1.x): layouts, an accordion
pane style and a Featured view mode.

**Status:** ported. Tests: `PanopolyThemeWebTestCase` (site A, panopoly
profile).

What it provides:

- The 31 old Panopoly layout names (`burr`, `boxton`, …, category
  "Panopoly", marked deprecated). radix_layouts rewires them to the Radix
  templates, as in D7.
- `panopoly_accordion` Panels region style (jQuery UI accordion).
- A Featured view mode for nodes, users and taxonomy terms
  (panopoly_core's `taxonomy_term:panopoly_categories:default:featured`
  Panelizer default uses it).
- `field--quick-links.tpl.php` via a theme registry alter.
- `panopoly_theme.profile.inc`: the "Choose a theme" installer task, added by
  `panopoly.profile`. Defaults to core **Bartik** (D7 used contrib
  Responsive Bartik) and sets the Panopoly logo when Bartik is chosen.

Changes from D7:

- D7 updates 7001-7003 dropped (`hook_update_last_removed()` = 7003).
- `features.inc` stub dropped (it was empty and deprecated in D7).
- `templates/date_views_pager.tpl.php` dropped: the registry alter only adds
  hooks that don't exist yet, so it never overrode core Date's pager in D7
  either.
- Logo: Backdrop has one site-wide logo setting (`system.core`
  `site_logo_theme` / `site_logo_path`), not D7's per-theme `logo_path`.

D7 dependencies: panels, radix_layouts (both under `modules/contrib/`).
