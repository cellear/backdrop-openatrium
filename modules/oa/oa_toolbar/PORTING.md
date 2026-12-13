# oa_toolbar: Backdrop port notes

Source: oa_toolbar 7.x-2.19 (first commit is unmodified).

- Mini panels `oa_toolbar_panel`, `oa_toolbar_modern_panel` (header of the
  Default / Modern site template variants), `oa_admin_minipanel` (left tray)
  and `oa_edit_minipanel` (bottom tray) stay as `hook_default_panels_mini()`
  code (oa_toolbar.panels_default.inc), as oa_layouts does. With them present
  oa_site_layout no longer substitutes its `pane_oa_site_header` stand-in.
  Role access rules used D7 rid 2: now `authenticated`.
- Panes in the mini panels from apps not ported yet render nothing:
  `oa_toolbar_search` (oa_search, P3 task 10), `oa_favorites_favorites_button`
  (task 13), `oa_space_banner` (oa_appearance, task 12), `oa_tour_custom_pane`
  (deferred). `oa_drupal_admin` renders only with the navbar module (not on
  Backdrop, which has its admin bar).
- Variables → `oa_toolbar_setting($name, $default)` /
  `oa_toolbar_setting_set()`, stored in `oa_core.settings` (the Open Atrium
  settings form saves `hook_oa_settings_form()` values there). This covers
  the toolbar's own settings, `oa_toolbar_style` and per-space `oa_space_menu_<nid>` / `oa_space_menu_home_<nid>`
  (oa_basetheme reads the same key). `oa_toolbar_mouseover` defaults to TRUE
  (D7 defaultconfig). `oa_user_config_pages` comes from oa_contextual_tabs.
  oa_appearance's settings (`oa_mainmenu`, `oa_menu_banner`,
  `oa_breadcrumb_menu`, `oa_site_banner`, `oa_banner_stretch`,
  `oa_banner_default`) are read from `oa_appearance.settings` when that
  module is enabled (P3 task 12).
- `hook_preprocess_html()` → `hook_preprocess_page()` (no html template).
- Block `cache` settings dropped. User badge: no longer replaces the global
  `$user` with `user_load()`; links sorted with `backdrop_sort()`. Badge and
  space-config task links skip paths whose router item is only an ancestor
  (user/%: e.g. user/X/bookmarks without oa_favorites would show "Activity").
- Jump links ("Create new <space type>"): terms queried by
  `taxonomy_term_data.vocabulary` (Backdrop vocabularies are config).
- Group menu form alter takes the space from the form arguments
  (group/node/%/admin/menu) before the space context.
- JS: `Drupal.behaviors` → `Backdrop.behaviors`.
- Tests (new): `OaToolbarWebTestCase` (site A): dashboard.feature (spaces on
  "user", "Edit profile"), membership.feature scenario 3, river.feature
  "Activity" link, space switcher / Recent Spaces / space menu / space config
  menu, contextual tab buttons and settings.
