# Handoff 2026-12-13: P3 task 11, toolbar and contextual tabs (claude)

## Done
- Ported oa_toolbar 7.x-2.19 (`modules/oa/oa_toolbar`), oa_contextual_tabs
  7.x-2.33 (`modules/oa/oa_contextual_tabs`) and contextual_tabs 7.x-1.0
  (`modules/contrib/contextual_tabs`); first commit is the unmodified D7
  source. Added to `openatrium.info` (after the P2 modules).
- The four mini panels (oa_toolbar_panel, oa_toolbar_modern_panel,
  oa_admin_minipanel, oa_edit_minipanel) exist, so oa_site_layout's
  `pane_oa_site_header` stand-in and "primary tabs everywhere" no longer apply.
  The Modern site template now shows: Recent Spaces menu, space switcher
  (oa_space_nav), user badge (Dashboard / Edit profile / Log out + Settings,
  Activity, Spaces, Groups), space menu (og_menu_single links + Space home),
  space config menu in the left tray, contextual tab buttons + Configure
  drop-down and visibility button in the bottom tray.
- Group permissions/List extract lines (oa_access handoff) are in
  `contextual_tabs.settings`, written by oa_contextual_tabs' hook_install().
- New `OaToolbarWebTestCase` (site A) 167/0: dashboard.feature (both
  scenarios), membership.feature scenario 3, river.feature "Activity" link,
  space navigation/menu/config, contextual tabs + settings.
- Adjusted for the new chrome: OaSiteLayoutWebTestCase (toolbar instead of
  stand-in, no primary tabs on node pages), OaThemesTestCase (navbar is the
  toolbar slice), oa_usersWebTest (badge has the viewer's own Dashboard link),
  OaWidgetsWebTestCase (visibility toolbar button vs panel), OaAppearanceTestCase
  ("no banner by default" now checks the space banner pane only; the toolbar's
  navigation pane shows the default menu banner, as on D7), OaRelatedTestCase
  (its AJAX post names the node form: the toolbar search form comes first).
- Fixes outside these modules: `oa_core_get_banner_default()` uses
  `backdrop_get_logo()`; `oa_core_visibility_data()` handles nodes outside a
  space; oa_buttons' add_space_content cache key includes the pane settings
  (toolbar and test panes with different settings shared one entry).

## For other tasks
- oa_appearance (task 12): oa_toolbar reads oa_mainmenu, oa_menu_banner,
  oa_breadcrumb_menu, oa_site_banner, oa_banner_stretch, oa_banner_default
  from `oa_appearance.settings` when that module is enabled; the
  `oa_space_banner` pane in the mini panels comes from oa_appearance.
- oa_search (task 10): `oa_toolbar_search` pane is in the toolbar mini panels.
- oa_favorites (task 13): `oa_favorites_favorites_button` pane in
  oa_toolbar_panel; Recent Spaces shows favorites when the module exists.
  oa_archive: the "archive-content" tab is defined only with oa_archive.
- oa_sitemap: Recent Spaces adds "Site map" when oa_sitemap exists.
- The profile sets `node_admin_theme` TRUE, so node edit forms use Seven
  without the site template (no toolbar/contextual tabs there). D7 OA
  edited in the front theme. P4 may want to revisit (files/wiki features
  edit content).
- Viewing a node whose comments are open as a user who may post comments
  logs 8 comment.module warnings: CTools' node_comment_form pane (Panopoly
  port) builds the form with a stdClass comment. Panopoly fix.
- The activity view on user/% logs `views_handler_filter_numeric` "Undefined
  array key value" warnings (pre-existing, not from these modules).

## Files
modules/oa/oa_toolbar/*, modules/oa/oa_contextual_tabs/*,
modules/contrib/contextual_tabs/*, openatrium.info, the four test files
above, oa_core.util.inc, oa_core.access.inc, oa_buttons add_space_content.inc,
oa_site_layout/PORTING.md. Notes: each module's PORTING.md.
