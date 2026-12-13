# Handoff 2026-12-13: P3 task 8, oa_worktracker

Done:
- oa_worktracker 7.x-2.11 ported to `modules/oa/oa_worktracker` (notes in its
  PORTING.md); profile enables comment_alter and oa_worktracker after
  oa_news.
- New SimpleTest `oa_worktrackerWeb` (worktracker.feature + comment status
  change, settings, per-space values): 145 passes, 0 fails, 0 exceptions.
- Fixes outside the module: oa_sections entityreference query alter
  (Backdrop metadata API), oa_core node cache reset for all group content,
  oa_sectionsTeamsWeb tolerates app section types, backdrop-panopoly PR 72
  (views pane NULL exposed values) synced with PR 71 (comment panes).
- oa_* classes on site A: same results as main apart from the fixed
  oa_sectionsTeamsWeb (pre-existing exceptions: OpenAtriumAccess* 2/6,
  oa_usersWebTest 4, all views_handler_filter_numeric "value").

Open / for later tasks:
- Merge order: needs oa_clone (task 9) and oa_media (task 5) on main; add
  both to oa_worktracker.info and before oa_worktracker in openatrium.info.
  "Copy for multiple" is hidden until oa_clone is enabled.
- oa_notifications (task 7): the Task hooks call oa_notifications_add()
  when it exists; the Task edit page's `node_form_oa_notifications` pane is
  empty until then.
- oa_subspaces (task 9): "inherited users" assignment falls back to local
  members without it.
- Every app that adds a section type shows up in `section_type`; tests that
  count types must not assume one.
- Any CTools pane on a group content page now has a working comment form
  (PR 71/72).
- Not ported: oa_worktracker_duedate (legacy/).

## Update: oa_clone landed
- Merged main after PR 33 (oa_subspaces + oa_clone). oa_worktracker now depends on oa_clone and sits after it in openatrium.info.
- New `testCopyForMultiple` (one Task per assignee via oa_clone); oa_worktrackerWeb 180/0.
- All 45 openatrium-profile oa_* classes: 0 fails (exceptions only the known views numeric filter ones in OpenAtriumAccess*/oa_usersWebTest).
