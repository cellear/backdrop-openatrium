# oa_favorites: Backdrop port notes

Port of Drupal 7 **oa_favorites 7.x-2.5** (Open Atrium 7.x-2.652). P3 task 13.
The first commit in git is the unmodified D7 source.

| D7 | Backdrop |
|---|---|
| Features `hook_flag_default_flags()` in oa_favorites.features.inc | same hook in `oa_favorites.flag.inc`; Flag saves it to `flag.flag.favorite_space` config on first load |
| Query on `{flagging}.fid` | `{flagging}.flag_name` (Backdrop Flag has no numeric fid) |
| `variable_get('oa_toolbar_style', 0)` | `config_get('oa_toolbar.settings', 'oa_toolbar_style')` (oa_toolbar is P3 task 11: keep that key) |
| `hook_theme()` with D6-style `arguments` (ignored by D7) | `variables`: `title`, `spaces_favorite`, `oa_toolbar_btn_class` |
| `drupal_add_css()` etc. | `backdrop_*` |
| deps `ctools`, `flag (3.x)`, `oa_core` | `ctools`, `flag`, `oa_core` |

D7 bugs fixed:

- `oa_favorites_get_spaces()` used `$account->uid` even when `$account` was
  NULL (current user).
- `oa_favorites_is_favorite_space()` matched a flagging of *any* flag on the
  space (an archived space counted as a favorite); it now checks
  `favorite_space`.

## Tests

`OaFavoritesTestCase` (new; D7 had none, no acceptance feature): flag
definition, favorites list per user (active class for the current space,
unflag removes it, another flag doesn't count), list hides private spaces
the user left (node_access), the "Open Atrium Favorites" pane (list, star
button, `btn-inverse`, empty for anonymous), star icons on flag links. 43/0.

## Gaps

- The pane only shows once oa_toolbar (task 11) places it in the toolbar
  mini panel. Space pages are Panelizer displays, so the flag's node-link
  (show_in_links) doesn't appear on them, as in D7.
