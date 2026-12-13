# HTML Mail: Backdrop port

Source: htmlmail 7.x-2.71 as shipped in Open Atrium 7.x-2.652
(`profiles/openatrium/modules/contrib/htmlmail`). No backdrop-contrib port
existed on 2026-12-13.

## What changed

- `.info`: `backdrop = 1.x`, `type = module`; `files[]` replaced by
  `hook_autoload_info()` (`HTMLMailSystem`).
- Variables → `htmlmail.settings` config (`debug`, `theme`, `postfilter`,
  `html_with_plain`, `test`), with `hook_config_info()` and
  `htmlmail_update_1000()` to move D7 variables. D7 updates 7200–7203 dropped
  (`hook_update_last_removed()` = 7203).
- `site_mail`/`site_name` read from `system.core`; `mail_line_endings`
  variable gone, `MAIL_LINE_ENDINGS` used directly.
- Admin forms use `#config` and key names without the `htmlmail_` prefix.
  Send Test form: Backdrop's Mail System returns
  `mailsystem_get_classes()` as `array('labels' => ...)`, so the class select
  uses the labels (plus the current value); it checks `$message['result']`
  instead of the always-true return of `backdrop_mail()`.
- Account form: Backdrop has no user categories. The "Plaintext-only emails"
  checkbox is `$form['account']['htmlmail_plaintext']` (D7 nested it oddly
  inside `mail`); `hook_user_presave($account)` moves it into
  `$account->data['htmlmail_plaintext']`, as in D7.
- Theme list sorting no longer needs `system.admin.inc`.
- Templates: `drupal_ucfirst` → `backdrop_ucfirst`; `realpath(NULL)` →
  `realpath('.')` (PHP 8 deprecation).
- `HTMLMailSystem::mail()`: `$result` initialised (D7 left it undefined when a
  Return-Path was unsafe), `SERVER_SOFTWARE` guarded for CLI, `safe_mode`
  branch removed (gone since PHP 5.4), debug excerpt `strpos()` argument order
  fixed.

Kept unchanged: `HTMLMailSystem` class name and behaviour, `theme('htmlmail')`
with `htmlmail__<module>[__<key>]` suggestions and theme-folder template
discovery, `htmlmail_get_selected_theme()`, `htmlmail_is_allowed()`,
permission `choose htmlmail_plaintext`. These are what OA's `oa_htmlmail`
(overrides `theme_registry['htmlmail']`, sets `default-system` to
`HTMLMailSystem`) and `oa_messages` (`htmlmail.tpl.php`) rely on.

## Tests

D7 shipped one empty "hello" test. `tests/htmlmail.test`
(`HtmlmailWebTestCase`, standard profile) covers: enable/disable registers and
clears `HTMLMailSystem`, module weight, HTML formatting + From header, the
three template suggestion levels, debug output, multipart plain-text
alternative, post-filter, per-user plaintext preference via the account form,
settings form, and the Send Test form (captured through Mail System's
delegate: format = HTMLMailSystem, mail = TestingMailSystem).
103 passes, 0 fails on Backdrop 1.35.2 / PHP 8.3.

## Gaps

- Optional D7 integrations kept but untested: Echo (whole-page theming) and
  Mail MIME (`MailMIME` class, inline images). Neither exists for Backdrop;
  the code paths stay behind `module_exists()` / `class_exists()`.
- Attachments are only handled on the Mail MIME path (same as D7).
- Mail-in stack (mailhandler, mailcomment) deferred per the OA plan.
- The README/CHANGELOG are D7's, kept for reference.
