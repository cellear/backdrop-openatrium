# dhtml_menu: Backdrop port notes

Source: dhtml_menu 7.x-1.x master-dev (2011-11-09) with the
`1985486-dhtml_theme_inc_file_include` patch, as shipped in Open Atrium
7.x-2.652. No backdrop-contrib port existed.

## Does Backdrop core make it unnecessary?

No. Open Atrium's oa_wiki uses it (strongarm `dhtml_menu_settings`) for the
`og-menu-single` section menus: a sidebar tree where a folder bullet expands
a branch in place, links still navigate, and open branches are remembered in
a cookie. Backdrop core menu blocks offer "Hierarchical tree" (static, only
the active trail or everything expanded) and "Dropdown menu" (SmartMenus
hover/click flyouts, collapsible only on small screens). Neither expands a
sidebar tree in place, so the module is ported (it is small).

## Changes

- Settings: `variable dhtml_menu_settings` → config `dhtml_menu.settings`
  with the same nested structure (nav, animation, effects, filter), so a D7
  value such as oa_wiki's strongarm can be saved as is with
  `dhtml_menu_settings_save()`. `dhtml_menu_settings()` returns settings
  merged over defaults. `dhtml_menu_update_1000()` moves the D7 variable.
- Settings form renamed `dhtml_menu_settings_form` (the old form builder name
  is now the getter) with its own submit handler (nested values).
  `menu_get_names()` (gone in Backdrop) replaced by a query.
- Preprocess: skips render arrays without `#original_link`; no `@$_COOKIE`.
  Fixed: an item remembered as open kept core's `collapsed` class, so the
  first click did nothing visible; it is now marked `expanded`.
- JS: `Backdrop.*`; item handlers bound with `jQuery.once` (D7 rebound on
  every behaviors attach, e.g. after AJAX); the form's "double-click" option
  value now matches the JS (`doubleclick`, D7 mismatch made it dead).
- CSS: leaves inside an expanded folder no longer inherit the folder icon.
- D6/D7 update hooks dropped (`hook_update_last_removed()` = 7104).

## Tests

D7 had none. `tests/dhtml_menu.test` (DhtmlMenuTestCase, 80 passes): default
settings and the settings form, markup (ids, classes, collapsed subtree
loaded into the page, active trail), blacklist/whitelist filters, and the
remember cookie with oa_wiki's settings.

Browser check (Playwright): with oa_wiki's settings (bullet navigation,
remember) the folder bullet expands and collapses the branch, the cookie is
set, and a reload keeps the branch open.

## Gaps

- `nav = hover / clone / doubleclick / none` modes and the animation options
  were not exercised in a browser (OA only uses `bullet`).

Last updated: 2026-12-13 by Claude
