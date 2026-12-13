# Porting learnings

See also backdrop-panopoly's LEARNINGS/porting.md; everything there applies.

- 2026-12-13: On Backdrop `node_object_prepare()` requires a `Node` object;
  create it with `entity_create('node', $values)` first (D7 code passes a
  stdClass).
- 2026-12-13: Running the Backdrop test sites next to the D7 baseline: the
  baseline's MariaDB container listens on 3306 (host network), so start the
  local mysqld with `mysqld_safe --port=3307` (socket clients are unaffected)
  and use `PORT_A=8090 PORT_B=8091 scripts/test-site.sh ...`.
- 2026-12-13 (htmlmail): Backdrop's vendored Mail System returns
  `mailsystem_get_classes()` as `array('labels' => ..., 'descriptions' => ...)`,
  not D7's flat class list; it also skips `*Delegate*` classes. To capture a
  formatted mail in a SimpleTest, `mailsystem_set(array($id => array('format'
  => 'MyMailSystem', 'mail' => 'TestingMailSystem')))` and read
  `backdropGetMails()`.
- 2026-12-13 (htmlmail): `realpath(NULL)` (common in D7 templates) is a PHP 8.1
  deprecation that SimpleTest reports as an exception; use `realpath('.')`.
  Backdrop's standard profile doesn't enable Bartik: `theme_enable()` it in a
  test that needs a second theme.
