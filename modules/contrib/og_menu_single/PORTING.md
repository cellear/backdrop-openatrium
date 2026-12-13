# og_menu_single: Backdrop port notes

Source: og_menu_single 7.x-1.0-beta2, exactly as shipped in Open Atrium
7.x-2.652 (`profiles/openatrium/modules/contrib/og_menu_single`). No
backdrop-contrib port existed.

## What it does

One site menu, `og-menu-single` ("OG menu"), holds a link per group node; each
group's menu is the subtree below its link. Group content can be placed in it
from the node form; group admins manage it at `group/node/<nid>/admin/menu`
(OG permission "Manage menu"). It also gives a block ("OG Menu (active space
menu)") and a Panels/CTools content type ("Group Menu", used by OA's panelizer
defaults with `og_menu_single_parent = auto`, resolved by
`hook_og_menu_single_menu_parent()`, which oa_sections implements).

## Changes

- `.info`: Backdrop format. Added `og_ui` as a dependency: the menu items
  use `og_ui_user_access_group()` / `og_ui_menu_title_callback()` (D7 relied on
  OA enabling og_ui).
- Per content type settings (D7 variables
  `og_menu_single_group_content__node__<type>` / `og_menu_single_group__node__<type>`)
  are now node type settings `og_menu_single_group_content` /
  `og_menu_single_group`, declared in `hook_node_type_load()` so the content
  type form saves them. Unset (NULL) = D7 defaults (groups: on; group content
  that isn't also a group: on). `og_menu_single_update_1000()` migrates the D7
  variables. OA never set them.
- Block: Backdrop block settings are per placed block, so the depth is
  `og_menu_single_block_menu_depth` in the block's settings (D7: one global
  variable; dropped by the update). No `hook_block_save()`.
- Menu link form (`menu_edit_item`) on group pages: also hides Backdrop's new
  "Menu" select (`parent_menu`, whose JS filters parents by site menu) and
  sets the parent default to the group link.
- Group menu overview form: Backdrop's `_menu_overview_tree_form()` puts
  operations in `['operations']['#links'][op]['href']` (D7:
  `['operations'][op]['#href']`); `theme_menu_overview_form()` needs
  `langcode`/`langcode_filter` elements and `#menu` as the menu array. With no
  links, the page shows its own "no links yet" text linking to the group's
  add page (Backdrop's theme would link to the site menu admin).
- Delete confirm: cancel link set to the group menu path directly.
- `_og_menu_single_parents_recurse()`: copy of D7 `_menu_parents_recurse()`.
  Backdrop's version indents deeper levels with `· ` whatever indent is passed;
  group menus keep D7's `--`, `----`, ... (the upstream test checks the titles).
  The CTools pane uses it too.
- `og_menu_single_is_enabled_group*($entity_type, $bundle)`: the
  optional-before-required `$entity_type = 'node'` default removed (PHP 8);
  every caller passes both.
- `og_menu_single_children_items()` returns `array()` for a missing parent
  link instead of erroring. `i18n_menu` support dropped (no Backdrop port).
- `og_menu_single_get_link_mlid_or_create()` uses `node_load()` (only nodes
  are supported anyway).
- D7 `drupal_*` → `backdrop_*`; hooks typed `Node $node`.

## Tests

- `og_menu_singleMenuItemNodeCreateTest`: upstream test, ported (Backdrop
  test API; `menu_options` goes in the content type's `settings`; Backdrop has
  no "navigation" menu, so `post` gets `main-menu` only). Kept as upstream:
  `createPostInGroup()` ignores its `$type` argument. 72 passes.
- `og_menu_singleApiTest` (new): menu created on install, group link created,
  renamed, recreated; content type form settings; group menu admin
  overview/add/edit/delete with redirects and links; group admin page link;
  block on a group page and not on another group's page; CTools pane render;
  403 for non-members. 98 passes.

Run: `scripts/test-site.sh test og_menu_singleMenuItemNodeCreateTest og_menu_singleApiTest`.

## Gaps

- The block and pane depend on og_context; OA's own context setup (the
  Sessions provider from og_session_context, enabled by oa_core) is P2.
- Not checked in the browser beyond SimpleTest; tabledrag on the group menu
  overview should work (core theme function) but wasn't exercised.
