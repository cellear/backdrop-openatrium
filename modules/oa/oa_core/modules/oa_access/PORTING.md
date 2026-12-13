# oa_access: Backdrop port notes

Source: oa_core 7.x-2.92 (Open Atrium 7.x-2.652). First commit on this module
is the unmodified D7 code. P2 task 2.

oa_access is an API (`oa_access()`, `hook_oa_access_permission()`) for
permissions granted by membership in Open Atrium Groups (oa_group nodes, site
wide) or Teams (oa_team nodes, per space). It defines no node grants; the
node grants Open Atrium adds on top of og_access live in oa_core
(`includes/oa_core.access.inc`, ported in task 1).

## Changes

- `.info`: Backdrop format; tests declared in `oa_access.tests.info`.
- `drupal_*` → `backdrop_*`.
- `oa_access()` returns FALSE for unknown permissions instead of an undefined
  index warning.
- `oa_access_set_group_permissions()` now refreshes the static cache for every
  group it writes. D7 only did so inside the per-module loop, so a group whose
  permissions were all removed kept stale cache entries.
- Admin form: Backdrop has no admin "compact mode"
  (`system_admin_compact_mode()`, `theme('system_compact_link')`), so
  descriptions always show. The D7 team page called the nonexistent
  `user_permission()`; it's now `user_access()`.
- `hook_strongarm_alter()` (adds "Group permissions" and "List" to
  contextual_tabs' extract variable) is dropped: contextual_tabs is P3
  (oa_contextual_tabs) and must add these lines to its own config.
- JS: `Drupal.behaviors` → `Backdrop.behaviors` (jQuery Once 1.2.6 still
  takes a callback, as in D7).
- Test modules: `variable_get()` → `state_get()`.

## Tests

`tests/oa_access.test`: D7 used SimpleTestCloneTestCase; now
BackdropWebTestCase on the openatrium profile. OpenAtriumAccessTestCase
108/0, OpenAtriumAccessAllTestCase 36/0 (exceptions are the known Panelizer
"view modes" warning).

The four team tests (testUserTeams, testTeamAccess, testTeamOverride,
testTeamAdminPage) need oa_teams (P2 task 3). setUp() enables oa_teams when
it exists; until then those tests record "Skipped: needs oa_teams" and
return. Once oa_teams lands, re-run both classes.

## Core patches (D7 OA pinned two node access patches)

- 3176634 (node access for LEFT JOINs): Backdrop 1.35 core already adds
  the access check to the join condition for joined node tables
  (`_node_query_node_access_alter()`), the same as the patch. Nothing to do.
- 2199001 (static cache for `node_access_grants()`): not in Backdrop. It is
  a performance patch only (grants are recomputed per call, which is also
  never stale). Not applied; revisit if P4 profiling shows grant hooks hot.
