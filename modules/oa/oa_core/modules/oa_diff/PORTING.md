# oa_diff: Backdrop port notes

Source: oa_core 7.x-2.92 (first commit is the unmodified D7 code).

Provides `[node:oa-diff]`, `[node:oa-diff:VID]` and `[node:oa-diff:VID:VID]`
for notification messages (oa_messages, oa_worktracker use them).

| D7 | Backdrop |
|---|---|
| dependency token | dropped (core) |
| `variable_get('oa_diff_limit', 4096)` | `oa_diff.settings` config `oa_diff_limit`; `oa_diff_update_1000()` moves an old variable |
| `diff_diffs_show($node, $vid, $next_vid, 'raw_plain')`, then unset header/logs/states/navigation/preview | `oa_diff_build()`: info line + diff table from `_diff_body_rows(..., 'raw_plain')` |
| `drupal_*` mail helpers in `oa_html_to_text()` | `backdrop_*` / `_backdrop_*` equivalents |

Why `oa_diff_build()`: Backdrop's diff dropped `raw_plain` from
`diff_available_states()`, so `diff_diffs_show()` silently used `raw` (HTML
source, no `oa_html_to_text()`); it also sets the page title on node pages.
The body rows are the same as D7's.

The vendored diff module needed a patch for any `*_plain` state to work
(`diff_markdown_state()`), see modules/contrib/diff/PORTING.md
(upstream backdrop-contrib/diff#44).

`oa_html_to_text()` is kept as in D7: since it doesn't wrap lines, the
list/quote indentation is never output (list items are plain lines).

Tests: `OaDiffTestCase` (token info, single revision, default/VID/VID:VID
diffs, no next revision, size limit, `oa_html_to_text()`, body diff
settings alter).
