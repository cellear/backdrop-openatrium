# Handoff 2026-12-13: P3 task 4, oa_files + oa_angular

## Outcome

- `modules/contrib/oa_angular` (7.x-2.0, AngularJS 1.3.7 as-is) and
  `modules/oa/oa_files` (7.x-2.21) ported; both in `openatrium.info` after
  oa_wiki. Notes: each module's PORTING.md.
- New `oa_filesWeb` 142/0: files.feature's 3 scenarios (single-file document
  opens the file, attachments listed and downloadable, private file 403 for
  a non-member) plus the Files Section type, Add File button, the Files &
  Folders pane and the "New folder" JSON callback.
- Checked in a browser: Files & Folders widget lists documents, "New folder"
  creates one, "Add file" opens the Media browser; no JS errors
  (screenshots in project files openatrium/files/).
- Built and tested on top of oa_wiki's branch (P3 task 3), merged into this
  branch.

## Changes outside oa_files

- `oa_sectionsTeamsWeb::testCreateSection()` deleted app section types
  before checking "one type jumps straight to the form" (apps add types).
- `oa_wikiWeb`: the no-redirect field is visible when oa_files is enabled.

## Notes for others

- The section form's JS sets the section's layout from its type. Sections
  created in code need the panelizer default set explicitly (see
  `oa_filesWeb::createFilesSection()`).
- oa_sitemap (task 10) can use `oa_angular_add()` unchanged.
- Media browser's Library tab requests
  `system/files/styles/media_thumbnail/private` (403) on this profile: a
  media/private-files thumbnail issue, not oa_files.
- OpenAtriumAccess*/oa_usersWebTest show views_handler_filter_numeric
  "Undefined array key value" exceptions (no fails); oa_files has no views.
