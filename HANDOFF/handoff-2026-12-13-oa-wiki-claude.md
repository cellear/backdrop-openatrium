# Handoff 2026-12-13: oa_wiki (P3 task 3)

## Outcome

oa_wiki 7.x-2.40 ported to `modules/oa/oa_wiki/` and added to
`openatrium.info`. New SimpleTest `oa_wikiWeb` covers wiki.feature (create a
document page with "Publish", edit with a revision log, 2 revisions) plus the
install setup and oa_coreSmoke's Document part. Notes:
[modules/oa/oa_wiki/PORTING.md](../modules/oa/oa_wiki/PORTING.md).

## Also changed

- oa_sections: entityreference query alter used the protected
  `$query->alterMetaData` (fatal on the Section select of any content form).
- oa_adminrole: own/admin permissions for node types shipped as config
  (members had no "Publish" on new group content types).

## For other P3 tasks

- oa_files (task 4): oa_wiki's oa_files hooks are kept as-is (init redirect,
  `oa_wiki_node_uri()`, no-redirect field access, view redirect submit).
  Backdrop ignores bundle 'uri callback', so only the redirect applies.
  `oa_wiki_vocab` is an og_variables variable (machine name, 0 = none).
- Apps with `og permissions` in their *.app.inc (discussion, events,
  worktracker): see `oa_wiki_install_og_permissions()`.
- oa_coreSmoke can be listed in oa_core.tests.info once oa_discussion,
  oa_events and oa_toolbar are in: the "Create ..." buttons on the space page
  come from oa_toolbar's mini panel (D7), not from oa_buttons alone.
- oa_sectionsTeamsWeb used to assume the profile has exactly one section type;
  it now deletes the extra ones first (each P3 app adds a type).
- Tests: oa_wikiWeb 109/0. oa_* classes on the branch all 0 fails;
  OpenAtriumAccess(All)TestCase and oa_usersWebTest show Views
  `accept_exposed_input()` "Undefined array key value" exceptions, the same
  without oa_wiki (pre-existing).

## Open

- workbench_moderation integration dropped (no Backdrop port).
- Merged after oa_media (P3 task 5): OaMediaWebTestCase assumed no type has
  field_oa_media before the test adds it; with oa_wiki's instance the media
  library is space-filtered from the start. The test now checks either case.
