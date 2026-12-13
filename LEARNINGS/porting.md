# Porting learnings

See also backdrop-panopoly's LEARNINGS/porting.md; everything there applies.

- 2026-12-13: On Backdrop `node_object_prepare()` requires a `Node` object;
  create it with `entity_create('node', $values)` first (D7 code passes a
  stdClass).
- 2026-12-13: Running the Backdrop test sites next to the D7 baseline: the
  baseline's MariaDB container listens on 3306 (host network), so start the
  local mysqld with `mysqld_safe --port=3307` (socket clients are unaffected)
  and use `PORT_A=8090 PORT_B=8091 scripts/test-site.sh ...`.
- 2026-12-13: Backdrop's `_menu_parents_recurse()` ignores the `$indent`
  passed for deeper levels (always appends `· `); D7 code that passes its own
  indent and checks option titles needs a local copy (og_menu_single did).
- 2026-12-13: Backdrop saves extra node type form values only if the key
  exists in `$type->settings`: declare them in `hook_node_type_load()` (default
  NULL works) instead of D7's `variable_set($key . '_' . $type)`.
- 2026-12-13: OG group admin overview is `node/<nid>/group`, not
  `group/node/<nid>/admin` (that prefix is only for sub-pages).
- 2026-12-13: PHP 8: D7 `$x = FALSE; $x['a'][] = ...` raises "Automatic
  conversion of false to array is deprecated", which SimpleTest reports as an
  exception. Build the array explicitly.
