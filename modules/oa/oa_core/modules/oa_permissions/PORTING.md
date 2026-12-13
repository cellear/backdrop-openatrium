# oa_permissions: Backdrop port notes

Source: oa_core 7.x-2.92. D7 was a Features export: user permissions,
OG permissions (oa_space/oa_group roles) and two strongarm variables.

- The two exports stay as data in their original include files
  (`oa_permissions_user_default_permissions()`,
  `oa_permissions_og_features_default_permissions()`).
- `oa_permissions_apply()` sets each exported permission exactly (listed
  roles get it, others lose it, like a Features revert), but only once per
  permission, the first time it exists. It runs at install and on
  `hook_modules_enabled()`, so permissions of modules ported later
  (oa_teams, oa_buttons, oa_sections, P3 apps) are applied when those are
  enabled. Done ones are tracked in state `oa_permissions_applied`.
- D7 role names `anonymous user` / `authenticated user` map to Backdrop's
  `anonymous` / `authenticated`.
- Strongarm: `og_group_manager_full_access` = FALSE in `og.settings`
  (Backdrop OG defaults to TRUE): a space's author gets OG permissions only
  through roles (oa_config gives managers "administrator member").
  `og_group_manager_admin_role` is dropped: OG 2.x doesn't read it.
- Dependencies: only modules that own the OG roles and most permissions. D7
  also depended on oa_buttons, oa_layouts, oa_sections (cycles back to
  oa_core) and caption_filter/features/strongarm.
- `oa_permissions_pre_features_rebuild()` dropped (Features only).

Permissions whose module doesn't exist on Backdrop are skipped silently
(e.g. `create fieldable map`, `administer panelizer node oa_team ...` until
oa_teams exists).
