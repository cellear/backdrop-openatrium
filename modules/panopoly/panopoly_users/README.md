# panopoly_users

**Status:** ported. Installs with the `panopoly` profile on Backdrop 1.35.2.
Adds the user profile fields, the Panels layouts for the login, password,
registration and user pages, and Panopoly's login workflow.

Source: Drupal 7 Panopoly `7.x-1.x`, `modules/panopoly/panopoly_users`.

## What maps where

| Drupal 7 | Backdrop |
|---|---|
| `.info` dependencies | Kept: ctools, field_group (core since 1.35.0), image, page_manager, panelizer, pm_existing_pages, radix_layouts, user_picture_field (+ text). Dropped: features, strongarm, defaultconfig |
| Field bases/instances `field_user_about`, `field_user_picture` | `config/field.*.json`. Image `min_resolution` → `min_dimensions`; manualcrop widget settings kept |
| Field group `group_user_profile` | `config/field_group.field_group.user.user.form.group_user_profile.json` (core field_group format) |
| `panopoly_users_*` variables (Apps configure form) | `config/panopoly_users.settings.json`; form at `admin/config/people/panopoly-users` |
| `user_picture_field_source_*` variables | `user_picture_field.settings`, set in `hook_install()` |
| `user_pictures`, `user_picture_style` | `system.core`; the style is `panopoly_image_thumbnail` once panopoly_images provides it (also from `hook_modules_enabled()`) |
| `pm_existing_pages_disabled_*` | `pm_existing_pages.settings` `disabled` map, set in `hook_install()` |
| `page_manager_user_view_disabled`, `panelizer_*` strongarm/defaultconfig | Variables (the CTools/Panelizer ports still read variables), set in `hook_install()` |
| defaultconfig permissions | Granted to `administrator` and `editor` in `hook_install()` |
| Existing pages (`panopoly_users.pm_existing_pages.inc`) | D7 export; `user_login` also covers `user/login` (its own page callback in Backdrop; in D7 it inherited `user`'s) |
| Page Manager handlers (`panopoly_users.pages_default.inc`) | D7 export; the "User: role" rule uses `anonymous` instead of rid `1` |
| Panelizer defaults (`panopoly_users.panelizer.inc`) | D7 export; the `user:summary` extra field pane is `user:member_for` |
| Login form alters, menu alter (tabs), login redirect, picture settings alter | Kept. Backdrop's "Create new account / Reset password" links under the login form are removed when the tabs are removed (the descriptions replace them, as in D7) |
| Update 7001 | Dropped (`hook_update_last_removed()` returns 7001) |

## Drupal 7 password workflow (new setting)

`login.feature` expects Drupal 7's core behaviour, which Backdrop changed:

- `user/password` is "Request new password" with an "E-mail new password"
  button and the message "...sent to your e-mail address."
- A one-time login link opens a "Reset password" page saying "This login can
  be used only once." with a **Log in** button. The button logs the user in
  and opens the account form (no current password needed) with **Password**
  and **Confirm password** fields.

Backdrop instead opens a "set new password" form straight from the link.
panopoly_users restores the Drupal 7 workflow when `d7_password_reset` is on
(the default); `panopoly_users.pages.inc` replaces the `user/reset/%/%/%`
callback, keeping core's link checks (invalid, expired, used and logged-in
cases still go to core's `user_pass_reset()`). Turn it off on the settings
form to get Backdrop's workflow back.

`hook_install()` also turns off `system.core` `user_password_reject_weak`
(Drupal 7 had no such check; the feature sets the password
`mycoolpassword`). It can be turned back on under Account settings.

## Tests

- `tests/panopoly_users.test` (`PanopolyUsersTestCase`): the three
  `login.feature` scenarios, the exports, settings form, both password
  workflows, user page layouts. Runs under the `testing` profile.
- Behat: `tests/behat/run.sh upstream/features/login.feature` passes 3/3
  (serve the site with `php -d sendmail_path=/bin/true`).
