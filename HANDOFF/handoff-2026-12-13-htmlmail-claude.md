# Handoff 2026-12-13: htmlmail port (OA P1 task 7)

## Outcome

Ported htmlmail 7.x-2.71 (from the OA 7.x-2.652 tarball) to
`modules/contrib/htmlmail/`. No backdrop-contrib port exists
(`git ls-remote https://github.com/backdrop-contrib/htmlmail` fails). Details
and gaps: `modules/contrib/htmlmail/PORTING.md`.

## Tests

- `scripts/test-site.sh test HtmlmailWebTestCase`: 103 passes, 0 fails
  (new test; D7 had only an empty one).
- MimeMailWebTestCase 20/0. MimeMailUnitTestCase has 1 failure
  (`testUrl`, "Security token removed from styled image URL") that is in the
  vendored mimemail and unrelated to htmlmail (unit test, htmlmail not
  loaded). Not fixed here.

## Not done / open

- Not added to openatrium.info (P2 task 1 does that).
- `oa_htmlmail` (P3) should set `default-system` to `HTMLMailSystem` with
  `mailsystem_set()` (D7 wrote the `mail_system` variable directly).
- Echo and Mail MIME integrations untested (no Backdrop versions).

## Files

- `modules/contrib/htmlmail/` (new)
- `LEARNINGS/porting.md` (bullets)

Last updated: 2026-12-13 by claude
