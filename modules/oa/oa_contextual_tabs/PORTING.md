# oa_contextual_tabs: Backdrop port notes

Source: oa_contextual_tabs 7.x-2.33 (first commit is unmodified).

- Strongarm/defaultconfig exports removed (with features/app/make files):
  - `contextual_tabs_extract` and `contextual_tabs_pages` are contextual_tabs'
    config: `hook_install()` writes them to `contextual_tabs.settings`. The
    extract list includes the two lines D7 oa_access added in
    `hook_strongarm_alter()` ("groups:Group permissions,icon-user",
    "List,icon-th-list"); see `oa_contextual_tabs_default_extract()`.
  - Own settings (`oa_contextual_move_ipe`, `oa_contextual_restrict`,
    `oa_space_config_pages`, `oa_tasks_contextual`, `oa_user_config_pages`,
    `oa_show_visibility`) are read with `oa_contextual_tabs_setting()` from
    `oa_core.settings` (where the Open Atrium settings form saves them), with
    the D7 defaultconfig values as defaults. oa_toolbar's user badge reads
    `oa_user_config_pages` through it.
- Declares dependency on oa_core (D7 used oa_core functions without one).
- Space config pane: `og_ui_get_group_admin()` gets the space id as a string
  (its `ctype_digit()` check is FALSE for integers on PHP 8.1+) and may return
  FALSE. Space task paths whose router item is only an ancestor (node/%, e.g.
  node/X/map of an app that isn't enabled) are skipped: Backdrop's
  `menu_get_item()` falls back to the ancestor, so D7 would have listed them
  with the node's title.
- With this module enabled oa_site_layout shows primary tabs only on admin*
  again (its stand-in alter checks `module_exists()`).
- Archive tab (`node/%node/archive-content`) needs oa_archive (P3 task 13).
- Tests: none upstream; covered by oa_toolbar's OaToolbarWebTestCase.
