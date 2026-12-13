# conditional_styles: Backdrop port notes

- Source: Drupal 7 conditional_styles 7.x-2.2, as shipped in Open Atrium
  7.x-2.652 (`profiles/openatrium/modules/contrib/conditional_styles`). No
  backdrop-contrib port existed.
- Used by: oa_core (dependency) and OA's themes, which declare
  `stylesheets-conditional[...]` in their .info files.

## What changed

- `.info` files: `backdrop = 1.x`, `type = module|theme`; `files[]` dropped.
- `hook_preprocess_html()` → `hook_preprocess_page()` (Backdrop has no
  html.tpl.php; page.tpl.php prints the CSS).
- **Backdrop 1.27 removed conditional comments**: `backdrop_add_css()` ignores
  the `browsers` option and IE-only stylesheets are dropped
  (`backdrop_pre_render_conditional_comments()`). The module now renders the
  `<!--[if ...]>` comments itself, from a `#post_render` callback it adds to
  the `styles` element (hook_element_info_alter), so they come after all
  other CSS like D7's weight 999. `!IE` conditions use the downlevel-revealed
  form. These stylesheets are never aggregated.
- Media keys in .info may be quoted (`['all']`, as in the module's own README
  and tests); quotes are stripped (D7 passed them through to `media`).
- `conditional_styles_update_7201()` (D6 variables) removed;
  `hook_update_last_removed()` returns 7201.

## Tests

`tests/conditional_styles.test` ported unchanged in substance (2 tests,
`ConditionalStylesheetsTestCase`): drupalGet → backdropGet, variable_set
theme_default → config, test themes' .info files updated.

## Gaps

- Only IE (≤ 9) honours conditional comments; for every modern browser these
  stylesheets do nothing, as in D7.
