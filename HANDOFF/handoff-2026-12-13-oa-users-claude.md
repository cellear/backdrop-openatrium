# Handoff 2026-12-13: P2 task 5, oa_users + oa_panopoly_users

Done:
- oa_users and oa_panopoly_users ported (modules/oa/oa_core/modules/,
  PORTING.md in each). realname (vendored) now enabled by the profile.
- Profile installs (site A) with both; user/%/view router goes to Page Manager.
- Tests: oa_usersWebTest 160/0 (new). Still green: oa_coreSpacesWeb,
  oa_corePermissionWeb, section unit tests, OaThemesTestCase,
  RealnameBasicTest/EntityTest, PanopolyUsersTestCase. Only exceptions are the
  known Panelizer "view modes" warning.
- By hand vs the D7 baseline: dashboard (radix_selby, Memberships Spaces lists
  only my spaces), Activity as default user tab, edit form ("Account Info",
  Display Name, E-mail address), login panel. Screenshots:
  project files openatrium/users/.
- oa_core: `oa_core_default_page_manager_pages_alter()` drops missing styles
  in Page Manager pages (fixed a warning on node/%/members).

For other tasks:
- oa_permissions (task 2, merged first) grants authenticated `access user
  profiles`, which the user pages need; the tests rely on it.
- Task 4 (oa_river): the Activity page shows `oa_recent_activity-user_activity`.
- P3 oa_toolbar: dashboard/membership/river features find "My Workspace",
  "Edit profile" and "Activity" in the toolbar chrome (Recent Spaces menu, user
  badge), not in oa_users' pages. Uses `oa_users_build_user_details()`.
- oa_styles (oa_styles_oa_pane) missing: login panel region style is skipped
  until it exists.

D7 baseline note: Docker Hub rate-limited (429) the mariadb pull; pulling
`mirror.gcr.io/library/mariadb:10.6` and tagging it `mariadb:10.6` worked.

After merging main (tasks 2 and 7): all the above plus OaDate, OaDiff,
OaWysiwyg, OpenAtriumAccess(All) green. oa_coreSpacesWeb now also logs 4
PHP 8 deprecations from panels_renderer_ipe.class.php:219 (an IPE placeholder
for a pane with no admin title); not from oa_users panes (none on space
pages), not investigated further.
