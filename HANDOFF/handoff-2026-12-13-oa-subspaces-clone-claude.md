# Handoff 2026-12-13: P3 task 9, oa_subspaces + oa_clone

Done:
- oa_subspaces 7.x-2.37 and oa_clone 7.x-2.13 ported to `modules/oa/`
  (notes in each PORTING.md); profile enables oa_subspaces, clone (node_clone
  project), oa_clone at the end of openatrium.info.
- og_subgroups' `OgSubgroupsAccessFromDescendanceTestCase` ported with a
  stand-in for D7 entity_feature (`og_subgroups/tests/og_subgroups_entity_test`);
  found and fixed stale hierarchy caches in og_subgroups (LEARNINGS).
- oa_sections fix: `oa_sections_query_entityreference_alter()` read the
  protected `alterMetaData`; any entityreference autocomplete save (e.g. the
  blueprint's "Space to clone") fataled.
- Tests: oa_subspacesSectionAccess 186/0, oa_subspacesPermission 45/0,
  oa_cloneWeb (new, spaces.feature scenario 3 + blueprint/clone) 137/0,
  og_subgroups 2 classes 26/0. Profile installs (`test-site.sh setup`).

For other P3 tasks:
- Task 1 (oa_discussion): Backdrop save_draft shows "Publish" for a new post
  only if the author could update it (oa_core_node_access() checks the OG
  "update own/any" permission). D7's app granted members only "create".
  oa_subspacesPermission uses a stand-in type (tests/oa_subspaces_test) and
  switches to oa_discussion automatically once it exists: re-run it then.
  The stand-in also adds oa_section_ref to Discussion Posts like D7.
- Task 8 (oa_worktracker): oa_clone is in the profile; `oa_clone()`,
  `oa_clone_prepare()`, `hook_oa_clone_group_metadata()` work as in D7.
- Task 10 (oa_wizard): `oa_clone_node_presave()` calls
  `oa_wizard_get_steps()` only if it exists.
- P4 (Behat): the "Given spaces:" step creates spaces in the Behat process;
  activity messages are written at shutdown, so spaces.feature scenario 3
  ("I should see Division A" on Agency, via the Recent Activity pane, which
  shows subspace content) needs `oa_messages_shutdown_send_messages()` after
  creating nodes in FeatureContext.

Open:
- og_vocab cloning (oa_clone_batch_og_vocab) is ported but untested: no
  ported app gives a space its own vocabulary yet.
- On Backdrop the space edit form's submit button is "Save" (save_draft), D7
  "Update".
