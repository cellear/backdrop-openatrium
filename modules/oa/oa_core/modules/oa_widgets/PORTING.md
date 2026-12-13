# oa_widgets: Backdrop port notes

Source: oa_core 7.x-2.92 (modules/oa_widgets).

- Strongarm/variables → `oa_core.settings` keys, read by
  `oa_widgets_setting($name)` (default TRUE); settings forms use
  `'#config' => 'oa_core.settings'` (oa_core's two configure forms got
  `$form['#config']` too: Backdrop's system_settings_form needs it).
- Panes: class arrays, user profile pane only when
  `oa_users_build_user_details()` exists, no overwrite of global $user.
- Tests (new): `OaWidgetsWebTestCase` 89/0 (site A). API-created spaces need
  `group_group = 1` for og_access grants (private space visibility).
