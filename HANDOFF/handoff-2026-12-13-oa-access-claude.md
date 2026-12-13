# Handoff 2026-12-13: Open Atrium P2 task 2 (access)

Thread: "Port Open Atrium access control". Spec:
/mnt/project-files/openatrium/p2-tasks.md task 2.

## Outcome

- Ported oa_access, oa_permissions, oa_adminrole into
  `modules/oa/oa_core/modules/` (PORTING.md in each). Added to
  `openatrium.info` after oa_section_context. Profile installs.
- Tests: OpenAtriumAccessTestCase 108/0, OpenAtriumAccessAllTestCase 36/0.
  oa_coreSpacesWeb 74/0, oa_corePermissionWeb 21/0, section unit tests,
  OaThemesTestCase 151/0 still pass.
- Node grants: oa_core's grants (task 1) sit on og_access as in D7. Of the
  two D7 core patches, Backdrop already has the LEFT JOIN node access fix;
  the grants static cache is performance only and wasn't applied.

## Acceptance features checked by hand (site A, API setup as FeatureContext)

- space_access: member 200 on private space and its content; non-member 403
  on both; public space/content 200; `spaces` listing hides the private
  space. Content was an oa_section node (oa_discussion_post is P3).
- membership: manager ("administrator member" only, now that
  og_group_manager_full_access is FALSE) adds a user via og_ui form, message
  shown; join request on a public space is pending. "Member sees space on
  `user` page" needs the dashboard (task 5).

## For other tasks

- Task 3 (oa_teams): four oa_access tests skip until oa_teams exists; re-run
  `OpenAtriumAccessTestCase` after it lands. Team permissions page is
  `group/node/%/admin/oa_access`.
- oa_permissions applies its exported permissions when the owning module is
  enabled (state `oa_permissions_applied`), so later modules needn't re-export
  them. oa_team panelizer perms and "use any oa button space_type" apply then.
- P3 oa_contextual_tabs: add "groups:Group permissions,icon-user" and
  "List,icon-th-list" (D7 oa_access strongarm_alter) to its config.
- Panels IPE now renders for space managers (they get "use panels in place
  editing"), which surfaces a PHP 8 deprecation in panels_renderer_ipe.class.php
  line 219 (html_entity_decode(NULL)) as test exceptions: a Panopoly fix.
