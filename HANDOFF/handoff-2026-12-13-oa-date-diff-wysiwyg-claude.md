# Handoff 2026-12-13: P2 task 7, oa_date, oa_diff, oa_wysiwyg

Done:
- Ported modules/oa/oa_core/modules/oa_date, oa_diff, oa_wysiwyg (PORTING.md
  in each). Profile lists diff, oa_date, oa_diff, oa_wysiwyg; fresh
  `scripts/test-site.sh setup` installs.
- oa_date: "Relative Date" format (`l, F j`) in system.date config; Views
  date handler swap. Exported views using `date_format: oa_date` no longer
  fall back to medium.
- oa_diff: `[node:oa-diff(:VID(:VID))]` tokens, limit in oa_diff.settings.
  Builds its table from `_diff_body_rows(..., 'raw_plain')` because
  Backdrop diff dropped the raw_plain state.
- Vendored diff patched: `diff_markdown_state()` never filled `*_plain`
  states (upstream backdrop-contrib/diff#44); modules/contrib/diff/PORTING.md.
- oa_wysiwyg: Table button + table tags and CKEditor 5 list styles
  (`<ol type>`) on panopoly_wysiwyg_text. D7's inline style whitelist not
  carried over (filter_html strips style).
- Tests: OaDateTestCase 58/0, OaDiffTestCase 20/0, OaWysiwygTestCase 39/0;
  oa_core classes, OaThemesTestCase, PanopolyWysiwygTestCase still pass.
  Exceptions are the known Panelizer "view modes" warning.
- By hand (site A, Chromium): editor shows Table button and list style
  dropdowns, no JS errors; node revisions compare page works.

For later tasks:
- Task 4 (oa_messages) / P3 oa_worktracker: message text uses
  `!{message:field-oa-node-ref:oa-diff}`; the token returns HTML.
- oa_users (task 5) `oa_users_submitted` calls `oa_date_format_date()`;
  oa_river / oa_comment views use the handler option `oa_date: oa_date`.
- wiki revisions (wiki.feature) need oa_wiki (P3); diff's revisions UI works.
