# Handoff 2026-12-13: Open Atrium P3 task 13 (Small apps B)

Thread: "Port Open Atrium favorites, archive and related". Spec:
/mnt/project-files/openatrium/p3-tasks.md (task 13), DOC/open-atrium-plan.md.

## Outcome

Four D7 apps ported into `modules/oa/`, each with a PORTING.md and a new
SimpleTest class (D7 had no tests and no acceptance feature covers them).
First commit = unmodified D7 source. All four plus paragraphs,
references_dialog and markdown are now in `openatrium.info`; the profile
installs.

| Module | D7 | Test |
|---|---|---|
| oa_markdown | 7.x-2.2 | OaMarkdownTestCase 24/0 |
| oa_favorites | 7.x-2.5 | OaFavoritesTestCase 43/0 |
| oa_archive | 7.x-2.6 | OaArchiveTestCase 129/0 |
| oa_related | 7.x-2.15 | OaRelatedTestCase 109/0 |

Regression results: see the PR description.

## Also changed

- `modules/contrib/paragraphs/paragraphs.install`: `hook_requirements()`
  fataled in the profile installer (db_query undefined in phase `install`);
  now skips that phase. Verified: without it the profile install fails.
- oa_related resets OG's audience-field static after checking a node type
  (it broke OaNotificationsWebTestCase; see LEARNINGS).
- `oa_core.context.inc` and `og_session_context.module`: guard against
  `menu_get_item()` FALSE on 404 pages (PHP warnings).

## For other tasks

- **oa_toolbar (task 11)**: place the "Open Atrium Favorites" pane
  (`oa_favorites_favorites_button`) in the toolbar mini panel as D7 did; the
  pane reads `config_get('oa_toolbar.settings', 'oa_toolbar_style')`.
- **oa_subspaces (task 9)**: once spaces are group content, the related
  settings form lists oa_space; archiving a space cascades to subspaces via
  `oa_core_get_groups_by_parent()` (untested until then).
- **oa_discussion / oa_wiki / oa_events / oa_worktracker**: implement
  `hook_oa_related_allowed_default()` as in D7; `oa_related_modules_enabled()`
  then adds `field_oa_related` to the new type.
- **oa_search (task 10)**: D7 added paragraph fields to the search index via
  `hook_default_search_api_index_alter()`; with config indexes, add them to
  the index config.
- trash_flag's wording/view are rewritten by oa_archive on install (flag
  config + `views.view.trash_flag_bin`): paths are now `archive` and
  `node/%/archive`.

## Follow-up PR

oa_comment's handoff asked oa_related to call
`oa_comment_sync_related_instances()`: done on install and on the settings
submit; OaRelatedTestCase checks discussion posts and their comments get the
field (111/0). OaCommentWebTestCase 280/0, oa_discussionWeb 83/0 unchanged.

## Gaps

See each PORTING.md. Main ones: oa_related's custom paragraph *form*
templates dropped (Backdrop widget structure differs; wording kept), snippet
revision locking is a no-op (no entityreference revisions), Media
Gallery/Snippet/Attached Files untested until oa_media/oa_wiki content.

## Files

modules/oa/{oa_favorites,oa_archive,oa_related,oa_markdown}/,
modules/contrib/paragraphs/{paragraphs.install,PORTING.md},
modules/contrib/og_session_context/{og_session_context.module,PORTING.md},
modules/oa/oa_core/includes/oa_core.context.inc, openatrium.info,
LEARNINGS/porting.md (8 bullets), this handoff.
