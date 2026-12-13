# Porting learnings

See also backdrop-panopoly's LEARNINGS/porting.md; everything there applies.

- 2026-12-13: On Backdrop `node_object_prepare()` requires a `Node` object;
  create it with `entity_create('node', $values)` first (D7 code passes a
  stdClass).
- 2026-12-13: Running the Backdrop test sites next to the D7 baseline: the
  baseline's MariaDB container listens on 3306 (host network), so start the
  local mysqld with `mysqld_safe --port=3307` (socket clients are unaffected)
  and use `PORT_A=8090 PORT_B=8091 scripts/test-site.sh ...`.
- 2026-12-13: Name API functions so they can't be read as hooks: a shim's
  `og_variables_enable(array $names)` was called by Backdrop as
  hook_enable() at module install and fataled ("Too few arguments"). Same
  risk for `_disable`, `_install`, `_info`, `_init`, `_load` suffixes.
- 2026-12-13: Per-context config overrides (replacement for D7 variable
  realms): write values into the global `$config[$file][$key]` array (the
  settings.php override mechanism) and `backdrop_static_reset('config')`;
  `config_get()` then returns them, `Config::getOriginal()` still gives the
  stored value, and `Config::set()` ignores writes equal to the override.
  See modules/contrib/og_variables.
