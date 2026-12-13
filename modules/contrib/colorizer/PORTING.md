# colorizer: Backdrop port notes

- Source: Drupal 7 colorizer 7.x-1.10, as shipped in Open Atrium 7.x-2.652.
  No backdrop-contrib port existed.
- Used by: oa_appearance (per-space color schemes via
  `hook_colorizer_instance_alter()`, embeds `colorizer_admin_form()`), OA's
  theme (colorizer.inc + CSS template).

## What changed

- Variables `colorizer_cssfile`, `colorizer_incfile`, `colorizer_previewfile`
  → `colorizer.settings` config keys `cssfile`, `incfile`, `previewfile`.
  Use `colorizer_get_setting($name)` / `colorizer_set_setting($name, $value)`.
  `colorizer_update_1000()` migrates them. **oa_appearance must switch from
  variable_get/set('colorizer_*') to these.**
- The `colorizer_instance` table (per-instance palette + generated
  stylesheet) is unchanged; D7 update 7100 removed
  (`hook_update_last_removed()`).
- `hook_preprocess_html()` → `hook_preprocess_page()`, body moved to
  `colorizer_add_css()`.
- `colorizer_load()` now writes the cache entry it reads (D7 only read it,
  so every page queried the table).
- `colorizer_save()` ignores keys other than palette/stylesheet (the D7
  docblock mentioned 'files', which would have broken the merge).
- PHP 8: `_colorizer_unpack()` strips the `#` before `hexdec()`;
  `_colorizer_pack()` rounds instead of truncating floats (D7 turned
  17.9999 into 17, so HSL round trips were off by one).
- Admin form: which button was pressed comes from `triggering_element`
  (was comparing `op` to button values); jquery.once attached explicitly.
- `js/colorizer.js`: `Backdrop.behaviors`; jQuery 1.9+ fixes (`.toggle(fn, fn)`
  → click handler toggling `unlocked`; `.unbind/.keyup/.focus/.change` →
  `.off/.on`); IE6 hack and `console.log` calls removed. The unused
  top-level `colorizer.js` (an older copy) was dropped.
- Not added to the maintenance page (as in D7).

## Tests

The D7 module had none. `tests/colorizer.test` (ColorizerTestCase), with a
test theme (`tests/colorizer_test_theme`: colorizer.inc + CSS template) and
`colorizer_test` module (registers the theme, implements the instance
alter hook): instance save/load/delete, color math and scheme filling,
stylesheet generation and regeneration after a cache flush, the admin form
(schemes, custom colors, validation, reset, file settings), and
`hook_colorizer_instance_alter()`. Checked by hand in Chromium: Farbtastic
picker, locks, scheme switch and live preview work with no JS errors.

## Gaps

- The admin page at admin/appearance/colorizer uses the *active* theme,
  which there is the admin theme (as in D7). OA edits colors from space
  pages, in the front-end theme.
