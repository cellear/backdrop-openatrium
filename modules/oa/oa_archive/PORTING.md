# oa_archive: Backdrop port notes

Port of Drupal 7 **oa_archive 7.x-2.6** (Open Atrium 7.x-2.652). P3 task 13.
The first commit in git is the unmodified D7 source.

oa_archive renames trash_flag's "Trash" to "Archive", archives a space's or
section's children with it, and gives archived space content a per-space
grant.

| D7 | Backdrop |
|---|---|
| Features Override: `hook_flag_default_flags_alter()` | kept (applies while the flag has no saved config), plus `oa_archive_install()` writes the same values to the saved `flag.flag.trash`; uninstall restores trash_flag's wording |
| Features Override: `hook_views_default_views_alter()` on trash_flag_bin | the view is config: `oa_archive_alter_trash_bin_view()` rewrites `views.view.trash_flag_bin` on install (paths `archive`, `node/%/archive`, "Show Archive", archive empty texts, filters removed); uninstall re-imports trash_flag's file |
| `variable_get('oa_archive_disable_delete')` | `config oa_archive.settings:disable_delete` |
| `variable_set('oa_archive_node_N_already_archived')` | `state_set()` (same name) |
| `hook_node_access_records()` | same, plus it honours trash_flag's "untrashing" marker: Backdrop Flag calls `hook_flag_unflag()` before deleting the flagging |
| priority 10000 grant | Backdrop ignores grant priority; oa_core's `hook_node_access_records_alter()` keeps only the highest-priority grants, which gives D7's result |
| `batch_set()` from `hook_flag_flag()`/`hook_flag_unflag()` | kept for form submissions (the confirm form processes it); when flagging from code or a non-form link the children are (un)flagged directly. D7 left that batch unprocessed |
| deps `features`, `features_override`, `oa_core`, `trash_flag` | `flag`, `oa_core`, `trash_flag`, `views` |

Other fixes:

- `oa_core_get_groups_by_parent()` includes the parent itself, so D7
  recorded an archived space in its own "already archived" list. The node
  itself is now left out of its children.
- `oa_archive_views_query_alter()` replaced a whole where group with its
  condition list (dropping `type`/`args`); it now replaces only
  `conditions`.
- The exposed-filter alters check that the view and relationship exist.
- `_oa_archive_get_section_content()` returns nothing if `oa_section_ref`
  doesn't exist.

## Tests

`OaArchiveTestCase` (new; D7 had none, no acceptance feature): wording on
the flag, the confirm form and the archive page (`trash-bin` is gone);
archiving a space through the confirm form archives its sections by batch,
unarchiving restores them but keeps a section archived on its own, and the
same from code; archived content in a private space gets only the space's
`trash_flag` grant (403 for members, back to 200 after unarchiving);
`disable_delete` denies delete. 129/0.

## Gaps

- Subspaces (oa_subspaces, task 9) aren't tested: spaces have no parent
  field until it lands. The cascade code path is the same as for sections.
- `oa_archive_node_grants()` grants per current space context only, as in D7.
