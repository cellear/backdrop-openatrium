# Handoff 2026-12-13: Open Atrium P1 task 1 (message)

Thread: "Port Message to Backdrop". Spec: DOC/open-atrium-plan.md (P1) and
the P1 task list (message 7.x-1.12).

## Outcome

- `modules/contrib/message/`: message 7.x-1.12 as shipped in OA 7.x-2.652
  (with OA's two patches), ported to Backdrop 1.35.2. First commit is the
  unmodified D7 code; the rest is the port. Details and test changes in
  modules/contrib/message/PORTING.md.
- Message types remain fieldable exportable DB entities (Entity Plus),
  so `hook_default_message_type()`, `message_type_create()`,
  `MESSAGE_FIELD_MESSAGE_TEXT` partials and the D7 Message API keep working
  for message_notify/subscribe/digest (P1 task 2) and oa_messages (P2).
- Settings moved to `message.settings` config; admin view
  `views.view.message` (admin/content/message) is config.
- message_example ported (no Features): needed by MessageArgumentsTestCase.
- Tests: 6 classes, 0 fails (MessageCrud, MessageShowMessage, MessageTokens,
  MessageCron, MessageEntityDelete, MessageArgumentsTestCase).
- Checked by hand on the test site: admin/structure/messages list, add form
  (CKEditor message text, machine name), edit/fields/display/delete pages,
  admin/config/system/message, admin/content/message; message_example
  creates a message on node save and renders it.
- scripts/php-router.php: keep `?q=` on `/` (machine-name.js transliterates
  via `/?q=system/transliterate/...`; the router overwrote q and every
  machine name became the front page HTML).

## Open

- Rules integration test dropped (no Rules port).
- "Message render" ctools content type ported but untested until OA panes
  use it (P2).

## Files

modules/contrib/message/** (new), scripts/php-router.php,
LEARNINGS/porting.md, this handoff.
