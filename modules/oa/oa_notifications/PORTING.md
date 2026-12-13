# oa_notifications, oa_messages_digest, oa_htmlmail: Backdrop port notes

Source: Open Atrium 7.x-2.652 apps oa_notifications 7.x-2.35,
oa_messages_digest 7.x-2.1, oa_htmlmail 7.x-2.1 (first commit on these
directories is the unmodified D7 code). OA P3 task 7. This file covers all
three; the other two point here.

## oa_notifications

- `.info`: `backdrop = 1.x`; `flag (3.x)` → `flag`; added `panels` (its
  panes) and `realname` (the recipient autocomplete queries `{realname}`; D7
  had it through the profile).
- Schema unchanged (`{oa_notifications}`, `{oa_notifications_override}`);
  update 7001 dropped (`hook_update_last_removed()` = 7001).
- Flag `subscribe_section_content` ("Follow") still comes from
  `hook_flag_default_flags()` in `oa_notifications.features.inc`; Backdrop
  Flag saves it to `flag.flag.subscribe_section_content` config on first use.
  As in D7 no role gets `flag`/`unflag` permission for it, so only admins
  see the Follow link (acceptance-features.md: "Members can't follow
  content"). The river's "Subscribed Activity" display and
  open_atrium_content's subscribed pane now find the flag.
- Page Manager page `user_subscribed_content` (`user/%user/subscribed`,
  "Following" tab) stays a CTools export; its role check uses the role name
  `authenticated` (D7 rid 2).
- `oa_messages_notifications` is read from config `oa_messages.settings`
  (D7 variable).
- `_oa_notifications_can_comment()`: D7 read `comment_<type>`; Backdrop keeps
  the default in the node type's `settings.comment_default`.
- Autocomplete callback: `backdrop_json_output()` + `backdrop_exit()` (else
  Backdrop appends a page).
- Remove callback: D7 put a token (`tok`) on the remove links and never
  checked it; the port checks it (403 without it). The optional `$js`
  argument before required ones (PHP 8 deprecation) is now required.
- `entity_load($type, array($id))` → `entity_load($type, $id)`;
  `entity_load_single()` → `entity_load()`.
- Team recipients and team rows only when oa_teams is enabled.
- The inline Bootstrap tooltip call checks `jQuery.fn.tooltip` first (admin
  themes don't load Bootstrap).
- `oa_notifications.app.inc` (an Apps stub that defined an
  `oa_events_import_*` function by copy-paste) removed.
- `drupal_*` → `backdrop_*` throughout; `hook_contextual_tabs_alter()` kept
  for contextual_tabs (P3 task 11).
- How "Do not send notifications" works on Backdrop, unchanged from D7: the
  node form is built by Page Manager's node_edit task (`want form`), so the
  checkbox is always shown there; `oa_notifications_form_submit()` is a
  form-level submit handler, which `node_form_submit_build_node()` still runs
  on Backdrop, and sets `oa_notification_skip()` for the request, so
  oa_messages finds no recipients and doesn't print "Notifications sent to".

## oa_messages_digest

- `.info` only, plus `oa_messages_notifications` from config and guards for
  a missing account / non-array settings in the view mode alter. Hooks
  (`hook_oa_message_notifiers_alter()`, `hook_message_digest_view_mode_alter()`,
  `hook_message_digest_aggregate_alter()`, user settings form hooks) port
  as-is; message_digest's Backdrop port invokes the same alters.

## oa_htmlmail

- `hook_install()` sets the default mail system with `mailsystem_set()`
  (Mail System keeps it in config `system.mail`; D7 wrote the `mail_system`
  variable). New `hook_uninstall()` puts core's default back if it is still
  HTMLMailSystem. Update 7101 dropped.
- The `htmlmail` theme override: space lookup no longer depends on
  oa_appearance (D7 only showed "Digest for: <space>" when oa_appearance was
  enabled because the lookup sat inside that check), banner only when
  oa_appearance defines `OA_SPACE_BANNER_POSITION`; space title escaped;
  `<br \>`/`<hr \>` typos fixed.

## Fix outside these modules

- oa_sections `oa_sections_query_entityreference_alter()` read
  `$query->alterMetaData`, which is protected on Backdrop: every node form
  with an `oa_section_ref` select widget fataled (500). Uses
  `getMetaData()` now. oa_discussion and every other section content type
  hit this.

## Tests

`tests/oa_notifications.test`, class `OaNotificationsWebTestCase` (site A;
D7 had no tests). The hidden `tests/oa_notifications_test` module adds a
commentable space content type standing in for `oa_discussion_post`
(ported separately). `testSpaceMembersEmailed()` and `testSkipNotifications()`
are the two scenarios of notifications.feature step by step (visit space,
node/add, fill Title/Body, press Publish, "Notifications sent to", mail to
the member, none to the stranger; with the checkbox: no message, no mail).
Also: recipients from space/user/team/followers with node access filtering,
section override and defaults, the node page pane (rendered with
oa_layouts_test), autocomplete, token-checked remove link, Follow flag and
the Following page, digest decisions, the HTML mail wrapper.
221 passes, 0 fails.

The 16 "exceptions" in that run are comment.module warnings from CTools'
`node_comment_form` pane on the node page after posting (it builds the
comment form from a stdClass); backdrop-panopoly PR 71 fixes that pane.
