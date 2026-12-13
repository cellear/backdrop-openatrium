# message_digest: Backdrop port

Source: message_digest 7.x-1.0 as shipped in openatrium-7.x-2.652. No
backdrop-contrib port existed.

## What changed

- `.info` for Backdrop; classes (`MessageDigest`, `MessageDigestDay`,
  `MessageDigestWeek`) via `hook_autoload_info()`. The notifiers stay CTools
  plugins of message_notify (`digest_day`, `digest_week`).
- Last-run times moved from variables to state
  (`message_digest_1 day_last_run`, `message_digest_1 week_last_run`).
- Mail subject falls back to the site name from `system.core` config (D7 read
  `site_name` with an "Open Atrium" default).
- `deliverDigest()` used an undefined `$languages`; now uses `language_list()`
  and returns the mail result.

## Tests

D7's `message_digest.test` was commented out in the .info file and could not
pass (it enabled only message_notify and counted non-digest notifiers). It is
fixed here, and a new `MessageDigestCronTestCase` covers delivery to the
`{message_digest}` table, one email per interval on cron, marking rows sent,
and the interval guard.
