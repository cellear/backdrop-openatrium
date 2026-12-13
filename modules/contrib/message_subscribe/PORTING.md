# message_subscribe: Backdrop port

Source: message_subscribe 7.x-1.0-rc2 as shipped in openatrium-7.x-2.652
(includes the message_subscribe_email submodule). No backdrop-contrib port
existed.

## What changed

- `.info` for Backdrop; `message_subscribe_email` depends on
  `message_subscribe` explicitly.
- Settings moved from variables to config `message_subscribe.settings`
  (`hook_config_info()`, `update_1000` migrates the D7 variables):

  | D7 variable | config key |
  |---|---|
  | message_subscribe_default_notifiers | default_notifiers |
  | message_subscribe_notify_own_actions | notify_own_actions |
  | message_subscribe_flag_prefix | flag_prefix (read with `message_subscribe_flag_prefix()`, which adds the `_`) |
  | message_subscribe_use_queue | use_queue |
  | message_&lt;flag name&gt; (View per flag) | flag_views.&lt;flag name&gt; |

  OA's strongarm exports set these variables; P2/P3 must set the config keys.
- Flag API: Backdrop's flag has no `fid`; `{flagging}` is queried by
  `flag_name`. The `FLAG_API_VERSION == 2` branches are gone.
  `flag_get_flags()` lost its `$reset` argument, so the wrappers reset its
  static cache instead.
- Default flags (`subscribe_node/term/user/og`, `email_*`): D7 `show_on_page`,
  `show_on_teaser`, `show_on_entity` became Backdrop's `show_in_links`.
  `import_roles` is dropped: Backdrop's flag uses permissions
  (`flag <name>`/`unflag <name>`), so whoever enables a flag grants those
  permissions. The flags still ship disabled (`status = FALSE`), as in D7.
- `message_subscribe_get_basic_context()` reads taxonomy term reference and
  entityreference items directly instead of via `entity_metadata_wrapper()`.
- `DrupalQueue` → `BackdropQueue`; `entity_load_single()` → `entity_load()`.
- New `administer message subscribe` permission: D7 used it for the settings
  page but never declared it.
- message_subscribe_email: the user's opt-in field is read with
  `message_subscribe_email_user_wants_email()` (falls back to the field
  default when the account has no value).

## Dropped / not ported

- `message_subscribe_ui` submodule (subscription tabs + Views on
  views_content): Open Atrium doesn't use it.
- message_subscribe_email's default Views (`subscribe_*_email`): OA doesn't use
  them. Install still records them in `flag_views`, so they can be added later.

## Tests

`tests/message_subscribe.test` (context, subscribers, queue) and
`message_subscribe_email/message_subscribe_email.test`, listed in
`message_subscribe.tests.info`. Changes: Backdrop entity creation for
vocabularies, terms and comments; the testing profile has no `article` type,
so the test creates it; `config_set()` instead of `variable_set()`; captured
mail from `state_get('test_email_collector')`; field values set directly.
