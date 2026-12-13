# trash_flag: Backdrop port notes

Port of Drupal 7 **trash_flag 7.x-1.0**, exactly as shipped in Open Atrium
7.x-2.652 (no OA patches). P1 task 9. The first commit in git is the
unmodified D7 source.

## What changed

| D7 | Backdrop |
|---|---|
| Features module: `trash_flag.features.inc` (`hook_flag_default_flags()`, `hook_views_api()`) | `hook_flag_default_flags()` kept in the .module (Backdrop Flag still reads it and saves the flag to `flag.flag.trash` config on first use, keeping `name` locked). Features include dropped |
| `trash_flag.views_default.inc` | `config/views.view.trash_flag_bin.json`, converted by building the D7 view object on Backdrop and saving it. Same displays: `trash-bin` (perm `view trash bin`) and `node/%/trash-bin` tab (OG access plugin `og_context`, OG `gid` argument validator). Date fields keep the `oa_date` format: until oa_core defines it, Backdrop falls back to `medium` |
| `hook_flag($action, ...)` (Flag 2.x hook, still invoked by D7 Flag 3 after the record changed) | `hook_flag_flag()` + `hook_flag_unflag()`. Backdrop Flag calls `hook_flag_unflag()` **before** deleting the flagging, so the module marks the node as "untrashing" while it re-acquires grants; otherwise the trash grant would survive the untrash |
| `drupal_strtolower()` | `backdrop_strtolower()` |
| `.info` deps `flag (3.x)`, `og_context`, `views` | `flag`, `og_context`, `views` (Views is core) |

Kept as shipped (D7 bugs, documented, not fixed):

- `hook_flag_access_multiple()` compares the flag name with `'trash_flag'`,
  so it never runs for the `trash` flag; `hook_flag_access()` decides alone.
  The unreachable body had PHP 8 errors (undefined `$action`, `$trash_own`
  string), fixed so it is safe if someone corrects the name.
- A typo in a permission description ("r@untrash") is fixed.

## Tests

- `trash_flag.test` `trash_flag_trashytests_simple_test`: the D7 test,
  ported (`Backdrop*` method names, `node_access_rebuild()` in setUp). 29/0.
- `TrashFlagBinTestCase` (new): default flag exists and is global, Trash Bin
  view lists trashed nodes and only to `view trash bin`, trashed node pages
  are 403 for others and 200 for bin viewers, node_access rows switch to the
  `trash_flag` realm and back after untrashing. 85/0.

Run: `scripts/test-site.sh test trash_flag_trashytests_simple_test TrashFlagBinTestCase`

## Gaps

- OG per-group trash permissions (`hook_og_permission()`, `og_user_access_entity()`
  checks) are ported as-is but not covered by a test: OA spaces arrive in P2.
- The group Trash Bin tab (`node/%/trash-bin`) needs an OG group node to show.
