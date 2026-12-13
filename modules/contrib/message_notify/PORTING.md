# message_notify: Backdrop port

Source: message_notify 7.x-2.5 as shipped in openatrium-7.x-2.652
(`profiles/openatrium/modules/contrib/message_notify`; OA applies no patches).
No backdrop-contrib port existed.

## What changed

- `.info`: `backdrop = 1.x`, `type = module`; classes load through
  `hook_autoload_info()` (base class, interface, exception, email and SMS
  notifiers). Notifiers are still CTools plugins (`notifier` type), so
  OA's `OaEmail` plugin and message_digest's plugins work unchanged.
- `MessageNotifierBase::postSend()`: "rendered fields" are written to the
  message's field arrays directly instead of through `entity_metadata_wrapper()`.
  With text processing on, the format is taken from delta 0 of the message
  type's `message_text` field, as in D7.
- Email notifier: `backdrop_mail()`; a missing or `und` language falls back to
  the site default (D7 raised a notice). `options['mail']` checked with
  `!empty()` (OaEmail's options don't define it).
- Fixed the watchdog call on failed delivery (D7 passed `t()` output and a
  wrong `@label` placeholder) and the exception in
  `message_notify_send_message()` (placeholders were passed to the
  constructor).
- `.install`: D7 updates 7000–7003 (2.x-beta upgrades) dropped;
  `hook_update_last_removed()` returns 7003.

## Dropped

- `message_notify.rules.inc` (Rules isn't part of the OA port) and the
  `message_notify_example` feature module.

## Tests

`tests/message_notify.test` (`MessageNotifyNotifierTest`), with the
`message_notify_test` module and its test notifier. Only change: field values
are set on the entities directly instead of through `entity_metadata_wrapper()`.
