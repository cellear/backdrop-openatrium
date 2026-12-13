# Panels 7.x-3.10 on Backdrop: port notes

Upstream: Panels 7.x-3.10 from git.drupalcode.org/project/panels (the version
Panopoly 7.x-1.x pins; no patches). Ported: `panels`, `panels_ipe` and
`panels_mini` (2026-12-13, for Open Atrium's footer/sidebar mini panels).
Not ported (left as D7 code, not used by Panopoly): `panels_node`,
`i18n_panels`.

Needs the CTools port (`modules/contrib/ctools`: ctools + page_manager).

## Changes from D7

- `.info`: `backdrop = 1.x`, `type = module`, no `files[]`.
- `hook_autoload_info()` in panels and panels_ipe for the classes D7 loaded
  through `files[]`.
- Tests: `tests/panels.tests.info`; the three subclasses `require_once` the
  abstract base class file. `PanelsUserViewWebTestCase::$view_label` is now
  'User profile template' (D7's 'Users' only matched the Search task's
  user subtask title, which Backdrop renamed 'User accounts'; the new value
  also passes on D7).
- `panels-pane.tpl.php` and `template_preprocess_panels_pane()`: Backdrop
  `$classes` / `$attributes` / `$title_attributes` are arrays.
- `panels_preprocess_html()` became `panels_preprocess_page()` (no html.tpl).
- panels_ipe: toolbar added via `hook_preprocess_page()` into `$page_bottom`
  (Backdrop has no `hook_page_alter()`).
- JS for jQuery 3: no `.selector` (IPE), `.size()`, `attr('checked')`.
- PHP 8.2: `#[AllowDynamicProperties]` on classes, `{$var}` interpolation,
  guard `$messages` in the add-content modal template.
- Backdrop's `theme()` has no "process" phase, so
  `template_process_panels_add_content_modal()` never ran and the IPE "Add
  content" dialog showed only its category list. `panels_theme_registry_alter()`
  appends it to the preprocess functions (found porting panopoly_magic).

## panels_mini

- `.info`: `backdrop = 1.x`, `type = module`; `hook_autoload_info()` for
  `panels_mini_ui` (the export UI class D7 loaded via `files[]`).
- `hook_block_view()` takes Backdrop's `$settings, $contexts`; blocks no
  longer declare `DRUPAL_NO_CACHE`. `hook_block_list_alter()` (hiding blocks
  whose required contexts are missing) has no Backdrop equivalent and never
  runs; the block renders without those contexts instead.
- Fixed a D7 bug: the recursion guard stayed set when the mini panel didn't
  exist.
- `drupal_*` → `backdrop_*`.
- New test `panels_mini/tests` (PanelsMiniWebTestCase + hidden
  panels_mini_test module with a default mini panel): load/load_all, block
  info/view, CTools pane, block placed in a layout, admin list and the
  add wizard. 54 passes, 0 fails.

## Test results (Backdrop 1.35.2, PHP 8.3, CTools branch at b9a8e33)

PanelsNodeViewWebTestCase, PanelsTermViewWebTestCase,
PanelsUserViewWebTestCase: 32 passes each, 0 fails, 0 exceptions.
Manual check: a page_manager page with a Panels display renders; IPE
"Customize this page", add a custom pane, Save all work.
