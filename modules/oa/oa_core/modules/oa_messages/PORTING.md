# oa_messages, oa_river, oa_news: Backdrop port notes

Source: Open Atrium 7.x-2.652, oa_core 7.x-2.92 submodules (first commit on
these directories is the unmodified D7 code). P2 task 4. This file covers all
three modules; oa_river/ and oa_news/ point here.

## oa_messages

- **Message types** (oa_comment, oa_create, oa_delete, oa_member, oa_update)
  stay exportable entities: `hook_default_message_type()` in
  `oa_messages.message_types.inc` (was the Features export, same JSON).
  `hook_install()` calls `entity_plus_defaults_rebuild()` so they exist before
  anything uses them.
- **Fields** (field_oa_message_space/section/text, field_oa_node_ref,
  field_oa_comment_ref, field_deleted_title/summary) and their instances on
  the message bundles are config in `config/`, converted from the Features
  exports by creating them on a site and exporting the config. Message
  display settings (D7 strongarm `field_bundle_settings_message__*`) are
  `field.bundle.message.*` config.
- **Settings**: strongarm-free variables `oa_messages_notifications`,
  `oa_messages_publish_notifications`, `oa_messages_unpublish_notifications`
  are config `oa_messages.settings` (same keys). The OA settings form
  (admin/openatrium/setting) saves them via per-element `#config`; oa_core's
  form now sets `#config` (it saved nothing on Backdrop before).
- **Permission**: `hook_install()` grants `create messages` to anonymous and
  authenticated users. Message's access callback checks that permission and
  Views' "Rendered entity" field checks entity access, so without it the river
  shows only timestamps. D7 got it from oa_permissions (P2 task 2).
- **OaEmail notifier**: still a CTools message_notify plugin; class autoloads
  via `hook_autoload_info()`. `backdrop_mail()`'s sixth argument is Reply-To,
  not From (D7 `drupal_mail()` took `$from`), so the notifier passes the
  "Actor name (Atrium)" From in the params and `oa_messages_mail_alter()` sets
  `$message['from']` and the From header. `mimemail_name` is read from
  `mimemail.settings`. Language falls back to the default language as in
  message_notify's email notifier. Returns the send result (D7 returned the
  mail array).
- `hook_install()` still routes message_notify mail through Mime Mail
  (`mailsystem_set()`); update 7201 did the same and is dropped
  (`hook_update_last_removed()` = 7201).
- `oa_users_build_user_details()` (oa_users, P2 task 5) is called only if it
  exists; until then mail uses `oa_core_realname()` and no picture.
- `hook_field_default_field_instances_alter()` (a Features hook that hid
  digest displays without message_digest) is dropped: message_digest is in
  the profile.
- `drupal_*` → `backdrop_*`; `$message->gid` is still set but, as in D7, not
  stored.
- `oa_messages_preprocess_mimemail_message()` no longer appends to an unset
  `$variables['css']`.

## oa_river

- View `oa_recent_activity` is config (`config/views.view.oa_recent_activity.json`).
- Added dependencies: `oa_messages` (the view lists its fields) and
  `realname` (the view's name field/filter; D7 had both through the profile).
- The "Subscribed Activity" display needs the `subscribe_section_content`
  flag from oa_notifications (P3); until then Views UI reports a validation
  error for that display. The other displays work.
- River template unchanged (including D7's stray `>'` in the row class).

## oa_news

- View `open_atrium_news` is config; the News section panelizer default
  (`node:oa_section:oa_section_news`) stays a CTools export in
  `oa_news.panelizer.inc`.
- `oa_sections` dependency dropped for now: oa_core provides the oa_section
  type. The "News Section" term is created by oa_wiki (P3).

## Fixes outside these modules (found through the river)

- oa_core `views_handler_filter_entityreference_autocomplete`: a single
  exposed space id was passed to the many-to-one helper, which `count()`s it:
  TypeError on PHP 8, so every space page 500'd once the river view existed.
- oa_core `oa_core_views_handler_filter_node_access` replaces core's node
  access filter: Backdrop 1.35's `views_handler_filter_node_access` leaves
  `gid`/`realm` unqualified, which is ambiguous next to `og_membership.gid`;
  Views swallows the SQL error and the view is empty for everyone without
  "administer nodes". Still in Backdrop 1.x (checked 2026-12-13).
- oa_core `oa_core_preprocess_views_view_fields()`: `strip_tags(NULL)`
  deprecation when field_user_picture (oa_users) is missing.
- oa_core: Full HTML text format (`filter.format.full_html`, from the D7
  oa_core filter export) is config again; the message texts, message text
  field and mimemail use it. Without it every full_html partial rendered
  empty.
- Profile: `comment` added (fasttoggle_comment needs it; SimpleTest doesn't
  resolve profile dependencies, so test sites had fasttoggle_comment without
  comment, which also caused the Panelizer "view modes" warnings in web
  tests). `realname` and `diff` added (oa_messages uses diff to detect field
  changes for "updated" messages, as in D7).

## Tests

`tests/oa_messages.test`, class `OaMessagesWebTestCase` (new; D7 had no
tests for these modules): install state, create/update/diff/skip/delete
messages, comment and membership messages, Recent Activity on the space page
and user activity incl. private-space filtering, OaEmail notifier (To, From,
subject, title/footer from `hook_mail_alter()`), settings form.
107 passes, 0 fails.

oa_core's `oa_coreSmoke`: its Recent Activity checks pass; the "Create ..." button checks wait for the P3 apps.
