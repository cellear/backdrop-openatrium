# P2 task 0: pre-existing vendored test failures (2026-12-13, claude)

## Outcome
- PR 15 (merged): comment_alter 6 classes, conditional_fields 2,
  entityreference_prepopulate 3, PanopolyThemeWebTestCase: all 0 fails.
  paragraphs was already green. backdrop-panopoly PR 70 (merged) makes
  PanopolyThemeWebTestCase run without the panopoly profile; synced at 8de5424.
- Feeds PR (this one): timeboxed per Luke's choice. 12 classes green (was 8),
  3 real bugs fixed (HTTP cache bin/class names, FeedsHTTPCache::clear(),
  user blocking via user_save), job_scheduler PHP 8.1 fix. Every remaining
  failure is listed with what's known in modules/contrib/feeds/PORTING.md.

## Real bugs fixed
- comment_alter: field also on the comment was still alterable; node view
  threw EntityMalformedException after a referenced revision was deleted.
- feeds: see PORTING.md.

## For P3 (oa_events_import)
- Feeds' node import works programmatically and through the form; the HTTP
  cache now actually caches. Remaining feeds test failures are mostly
  stale D7-rendering assertions, but not all were investigated.

## Files
modules/contrib/{comment_alter,conditional_fields,entityreference_prepopulate,
feeds,job_scheduler}, modules/panopoly (sync), PANOPOLY_COMMIT, LEARNINGS/porting.md.
