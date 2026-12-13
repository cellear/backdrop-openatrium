# diff: local patches

Vendored from backdrop-contrib/diff 1.x-3.5.1 (P0).

- 2026-12-13 (P2 task 7, oa_diff): patched from 1.x-3.5.1:
  `diff_markdown_state()` (diff.pages.inc) never filled the `*_plain`
  ("marked down") states, because Backdrop's `diff_extract_state()` returns
  `''` for a missing state where Drupal 7 returned `NULL`, so the
  `!isset($plain_old)` check was always FALSE. Comparisons in a `raw_plain`
  state showed "No visible changes" (affects diff's own `[node:diff-markdown]`
  token and oa_diff's `[node:oa-diff]`). Upstream: open issue
  backdrop-contrib/diff#44, no fix released yet.
- Backdrop's diff also no longer lists `raw_plain` in
  `diff_available_states()`, so `diff_diffs_show($node, $a, $b, 'raw_plain')`
  falls back to `raw`. Not patched: oa_diff builds its table from
  `_diff_body_rows(..., 'raw_plain')` instead.
