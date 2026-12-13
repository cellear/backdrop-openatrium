# Message: Backdrop port notes

Source: message 7.x-1.12 exactly as shipped in openatrium-7.x-2.652
(`profiles/openatrium/modules/contrib/message`), which is upstream 7.x-1.12
plus two patches (see PATCHES.txt):

- [2046591](https://www.drupal.org/node/2046591): `Message::getText()` turns
  hardcoded tokens that weren't expanded on save (`@{...}`, `%{...}`, `!{...}`)
  into live tokens.
- [2040735](https://www.drupal.org/node/2040735): no warning when an
  entityreference field has no target bundles.

The first commit of this directory is that D7 code unchanged, so
`git log -p modules/contrib/message` shows every port change.

No Backdrop port existed in backdrop-contrib (checked 2026-12-13).

## Design

The D7 module is kept close to as-is so the rest of the notification stack
(message_notify, message_subscribe, message_digest) and OA's oa_messages,
oa_river and oa_notifications can keep calling the D7 API.

- **Message types stay fieldable, exportable database entities**, not config
  files. The message text is a field (`message_text`) on the `message_type`
  entity, translatable per language and with one delta per "partial";
  message's own tests and OA's code rely on that. Entity Plus
  (`EntityPlusControllerExportable`) provides D7 Entity API's exportables, so
  `hook_default_message_type()` still works: types defined in code are
  created on module enable (`entity_plus_defaults_rebuild()`), with the
  D7 status flags (`ENTITY_PLUS_CUSTOM`, `ENTITY_PLUS_IN_CODE`, ...). OA's
  Features exports of message types (P2) can become
  `hook_default_message_type()` implementations with the same JSON.
- Field bundle settings of messages (which partial shows in which view mode)
  live in core `field.bundle.message.<type>` config, as for any Backdrop
  bundle. D7 kept them in `field_bundle_settings_message__<type>` variables
  exported with Strongarm.
- Settings are config: `message.settings` (`purge_enable`, `purge_quota`,
  `purge_days`, `delete_cron_limit`, `delete_on_entity_delete`, `use_queue`),
  formerly variables `message_<key>`. `message_update_1000()` moves them.
- Admin UI: backdrop-contrib Entity UI (`EntityDefaultUIController`) at
  admin/structure/messages, as in D7. The "Message" admin view
  (admin/content/message) is config/views.view.message.json, converted from
  the D7 views_default export.

## What changed

- `.info`: Backdrop format; dependencies entity_plus, entity_compat
  (D7 `entity_save()` etc.), entity_ui, ctools. Classes registered in
  `hook_autoload_info()` instead of `files[]`.
- Entity classes (`Message`, `MessageType`, `MessageTypeCategory`) extend core
  `Entity` and implement `id()`, `entityType()`, `bundle()`, `label()`,
  `uri()`, `access()`. D7 Entity API methods that callers use are kept:
  `identifier()`, `wrapper()`, `hasStatus()`, `isLocked()`.
  `$this->entityType` (a property in D7) is now `$this->entityType()`.
- Controllers: `EntityAPIController(Exportable)` → `EntityPlusController(Exportable)`;
  views controller extends `EntityPlusDefaultViewsController`; property
  callbacks use the `entity_plus_property_*` names.
- Field translation: the `locale` translation handler is declared when the
  core **Language** module is on (D7 checked Locale). Languages: `->langcode`
  instead of `->language`.
- `MessageType::save()` clears caches with `field_info_cache_clear()` (D7:
  `_field_info_collate_fields(TRUE)`).
- Deleting messages when a referenced entity is deleted: Backdrop runs
  `hook_entity_delete()` after the entity's rows are gone (D7 ran it before),
  so for multi-value references the module now counts the *other* referenced
  entities that still exist (`_message_count_other_references()`) instead of
  counting loadable references and comparing with 1.
- Template: `$classes` / `$attributes` are arrays.
- Dropped: entitycache cache bins and `'entity cache'` keys (Backdrop core
  caches entities), the Features/Strongarm pipe hook, update hooks
  7000–7013 (`hook_update_last_removed()` = 7013), message_og_example
  (a Features demo of OG + Message; OA doesn't use it).
- message_example: Features module → plain module. Message types via
  `hook_default_message_type()` (message_example.message_types.inc), fields,
  instances and bundle settings created in `hook_install()` from the old
  exports; its D7 view was dropped. `hook_user_insert()` has the Backdrop
  signature.

## Tests

`message.tests.info`, 6 classes, all pass on Backdrop 1.35.2 / PHP 8.3
(`scripts/test-site.sh test MessageCrud MessageShowMessage MessageTokens
MessageCron MessageEntityDelete MessageArgumentsTestCase`).

Test changes, all mechanical except the last two:

- `DrupalWebTestCase` → `BackdropWebTestCase`, `drupalCreateUser` →
  `backdropCreateUser`, variables → `message.settings` config.
- Languages: enable `language` + `locale`, add them with `language_save()`.
- MessageEntityDelete: creates the Article type (the testing profile has
  none), Backdrop vocabulary/term/node objects.
- MessageRulesIntegrationTestCase removed: Rules isn't part of this port
  (D7 marked it as depending on Rules too).
- MessageShowMessage::testExtraField: D7's `assertNoText()` checked the empty
  page content, so it always passed; it now checks the rendered text.
- MessageTokens::testTokensHardcode: with OA's patch 2046591 an unknown
  hardcoded token `!{wrong:token}` renders as `[wrong:token]`; upstream's
  expectation (`!{wrong:token}`) fails on D7 Open Atrium as well.

## Gaps

- No Rules integration (D7 message has none of its own beyond Entity API's
  generic actions).
- The ctools content type "Message render" is ported as-is but not exercised
  by tests (OA uses it in Panels; covered in P2).
- i18n string translation of message types (D7 via entity i18n) is not
  provided; per-language message text uses field translation as in D7.
