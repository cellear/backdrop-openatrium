# oa_users: Backdrop port notes

Source: oa_core 7.x-2.92 (`modules/oa_users`, first commit is the unmodified
D7 code). P2 task 5.

## What it does on Backdrop (same as Drupal 7)

- `user/UID` is the **Activity** page (Page Manager page `user_actitivy`,
  radix_bryant, the `oa_recent_activity` user view from oa_river, picture and
  About in the sidebar). `user` opens it for the logged-in user.
- `user/UID/view` is the **Dashboard** tab, only for the account itself: the
  Panelizer `user:user:default` display switched to radix_selby with the
  `oa_core_user_spaces` pane ("Memberships / Spaces") and About.
- `user/UID/settings` collects per-user settings from
  `hook_oa_user_settings_form_alter()` / `hook_oa_user_settings_form_submit()`.
- `oa_users/add/%ctools_js/%node`: "Add External User" (OG permission
  `add external user`, space managers by default).
- Panes: Submitted by, Space Member Toolbar, Add External User.

## Features → config

- `field_user_display_name` base/instance → `config/`. `og_user_node` is
  **not** shipped: OG creates it from oa_core's install (see oa_core
  PORTING.md).
- Strongarm: `realname_pattern` → `realname.settings` =
  `[user:field_user_display_name]` (Backdrop field tokens use underscores);
  `user_picture_style` → `system.core` = `oa_small_thumbnail`, also re-set in
  `hook_modules_enabled()` because panopoly_users switches it when
  panopoly_images is enabled later in the profile install.
- D7 exports kept, unused, in `legacy/`.

## API changes

- No user edit categories on Backdrop (`hook_user_categories()` dropped): the
  "Account Info" and "User Info" tabs are one form, titled "Account Info";
  Display Name moved under the username, `og_user_node` hidden.
- The account form's e-mail label is set to Drupal 7's "E-mail address"
  (Backdrop: "Email address") because dashboard.feature checks it.
- Settings form: Drupal 7 used `system_settings_form()`, which also saved
  every value as a site variable; here only the per-user submit runs, and it
  merges into `$account->data`.
- Add External User: `$form['#user']` is `entity_create('user')` (Backdrop's
  `user_register_submit()` saves it); display name set on the entity; the
  no-JS path now passes the group to the form (Drupal 7 lost it); access
  check fixed (`empty($group) || ...`).
- `oa_users_submitted` falls back to `format_date(..., 'medium')` until
  oa_date (task 7) provides `oa_date_format_date()`.
- Theme hooks declare `variables` (Drupal 7 used the Drupal 6 `arguments`).

## Not here / depends on other tasks

- Authenticated users need `access user profiles` to see the user pages:
  Drupal 7 grants it in oa_permissions (P2 task 2). Tests grant it in setUp.
- The Activity view (`oa_recent_activity-user_activity`) comes with oa_river
  (task 4); until then the Activity page shows only the sidebar.
- dashboard.feature/membership.feature/river.feature find "My Workspace",
  "Edit profile" and "Activity" in the **oa_toolbar** app's chrome (Recent
  Spaces menu, user badge dropdown), P3. This module's own pages have them as
  tabs and the Dashboard pane.
- Missing `oa_styles_oa_pane` styles are dropped by oa_core (now also for
  Page Manager pages, `oa_core_default_page_manager_pages_alter()`).

## Tests

`tests/oa_users.test` (`oa_usersWebTest`, profile openatrium): dashboard
lists only my spaces, tabs and access, edit profile (label, display name,
realname, required), settings form, helpers, oa_panopoly_users login page,
add external user. 160 passes.
