# Handoff: message_notify, message_subscribe, message_digest (P1 task 2)

Date: 2026-12-13 · Author: claude

## Outcome

Ported to Backdrop in `modules/contrib/`:

- message_notify 7.x-2.5 → `modules/contrib/message_notify`
- message_subscribe 7.x-1.0-rc2 (+ message_subscribe_email submodule) →
  `modules/contrib/message_subscribe`
- message_digest 7.x-1.0 → `modules/contrib/message_digest`

Each has a PORTING.md. No backdrop-contrib ports existed. Built on the message
port (P1 task 1, PR 11), merged into this branch.

Tests (site B, Backdrop 1.35.2, PHP 8.3), all 0 fails / 0 exceptions:
MessageNotifyNotifierTest 14, MessageSubscribeContextTest 8,
MessageSubscribeSubscribersTest 37, MessageSubscribeQueueTest 19,
MessageSubscribeEmailSubscribersTest 11,
MessageSubscribeEmailNotificationsTest 10, MessageDigestBaseTestCase 4,
MessageDigestCronTestCase 23 (new; D7's digest test was disabled and broken).

## Notes for P2/P3

- message_subscribe settings are config `message_subscribe.settings`
  (default_notifiers, notify_own_actions, flag_prefix, use_queue,
  flag_views) — OA's strongarm variables need mapping (table in
  message_subscribe/PORTING.md).
- Subscription default flags ship disabled; whoever enables them must grant
  `flag subscribe_*`/`unflag subscribe_*` permissions (no import_roles).
- Notifiers are still CTools plugins, so oa_messages' `OaEmail` and
  oa_messages_digest's alter hooks should port as-is.
- message_digest last-run times live in state.

## Not ported

message_subscribe_ui (unused by OA), message_subscribe_email's Views,
message_notify's Rules integration and example module.

## Files

modules/contrib/message_notify/**, modules/contrib/message_subscribe/**,
modules/contrib/message_digest/**, LEARNINGS/porting.md.
