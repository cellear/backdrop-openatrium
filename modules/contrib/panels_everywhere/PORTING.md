# Panels Everywhere: Backdrop port notes

Source: panels_everywhere 7.x-1.0 exactly as Open Atrium 7.x-2.652 shipped it
(`profiles/openatrium/modules/contrib/panels_everywhere`, with OA's patches
#2656312 "node changes shown twice" and #1139918-64 "base contexts"). No
backdrop-contrib port exists. Runs on the CTools / Page Manager / Panels ports
from backdrop-panopoly (`modules/panopoly/contrib`).

## How it works on Backdrop (and how it coexists with Layout)

D7 replaced `theme('page')` from `hook_page_build()`. On Backdrop the page body
is built by Layout's **menu route handler** (`layout_route_handler()`), and
`theme('page')` only renders the HTML document around it. So the port:

- installs its own route handler, `panels_everywhere_route_handler()`, in
  `system.core:menu_route_handler` on enable (Layout does the same; disable
  puts `layout_route_handler` back);
- for an HTML page that Panels Everywhere should override
  (`panels_everywhere_should_override()`: enabled, theme rules as in D7), runs
  the page callback once, picks the site template variant (same rules as D7:
  `panels_everywhere_set_site_template()`, then variant selection rules) and
  returns the variant's output **in place of the Layout**. Blocks placed in
  Layouts are therefore not shown on those pages (D7 emptied the theme's
  regions for the same effect);
- if no variant applies (or "No template" / `-1` was chosen), hands the
  already built content to Layout (the router item's page callback is swapped
  for `panels_everywhere_page_content()`, so the page callback doesn't run
  twice) and the page looks exactly as without the module;
- leaves alone, exactly as Layout's handler would: non-HTML requests, menu
  items with their own delivery callback, pages that call `layout_suppress()`,
  and **Layout's own pages** (page callback `layout_page_callback`, e.g.
  `home` in the standard profile);
- 403/404 pages run through the route handler too, so they get the site
  template (see panels_customerror).

Rule of thumb for a site: either a page is wrapped by the Panels Everywhere
site template, or it uses a Layout; never both. With "admin theme" off (OA's
setting), admin pages (Seven) keep Backdrop's admin Layout. Moving OA to
Layouts later means replacing the site template variants with Layouts.

## Other changes

- Variables → config `panels_everywhere.settings` (`site_template_enabled`,
  `provide_sample`, `site_template_per_theme`, `site_template_enabled_admin`,
  `override_theme` = {theme: bool} instead of `override_theme_<theme>`
  variables, `head_title_*`). `panels_everywhere_update_1000()` converts D7
  variables. Settings form saves through `#config`; submitting clears the
  CTools caches and rebuilds menus (the sample variant and the "Edit site
  template" tab depend on the settings).
- Removed the D7 region-emptying code and `panels_everywhere_{get,set}_list_themes_copy()`.
- `theme/theme.inc`: Backdrop has no "process" phase, so the
  `template_process_pane_*()` code moved into the preprocess functions. No D7
  theme toggles: site name/slogan from `system.core`, `backdrop_get_logo()`,
  main menu = `main-menu`, secondary = `user-menu`, help is empty (no
  `menu_get_active_help()`; core shows help in a Layout block).
- `panels_everywhere_select_handler()` (new, from D7's page_build) honours
  `-1` ("No template"); in D7 `-1` fell through to normal selection.
- Sample variant: the D7 `system-navigation` block (no Navigation menu in
  Backdrop) became `system-user-menu`.
- `.install`: enable/disable hooks for the route handler; uninstall deletes the
  site template variants; D7 update 7100 removed.

## Tests

`tests/panels_everywhere.tests.info`. D7's 9 test files: the 5 with test
methods are ported (Basics, Settings, NodeEdit, TermEdit, UserEdit; D7's
.info didn't register the Term ones). NodeView/TermView/UserView are empty
`@todo` stubs in D7 too and are kept but not registered (a class without test
methods gives the runner no result line). Backdrop changes, marked
"Backdrop port" in the code: the helper's setUp() makes Bartik the default
theme and `node` the front page (the D7 standard profile defaults); config
instead of variables (`setPanelsEverywhereConfig()`); `theme_enable()`; the
front page test deletes the standard profile's sample nodes and checks
Backdrop's "No content has been promoted yet.".

New: `PanelsEverywhereBackdropTestCase` (+ `panels_everywhere_test` module):
route handler install/restore, fallback to Layout with the content built once,
admin-theme and Layout pages, settings form, `panels_everywhere_set_site_template()`
with `-1`, `theme('head_title')`.

Result 2026-12-13 (Backdrop 1.35.2, PHP 8.3): 6 classes, 0 fails.

## Gaps

- Not tried: the Page Manager variant "Template" operation form
  (`panels_everywhere_variant_template`) in the browser, per-variant CSS in
  the admin UI, and IPE on pages inside the site template (IPE is blocked on
  the site template itself, as in D7).
- `ctools_page_token_processing` (D7 `ctools_page_alter()` post_render) isn't
  wired into the site template output.
- Needed a fix in backdrop-panopoly's CTools block content type (it queried
  D7's `{block}` table, which Backdrop doesn't have).
