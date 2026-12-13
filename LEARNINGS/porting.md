# Porting learnings

See also backdrop-panopoly's LEARNINGS/porting.md; everything there applies.

- 2026-12-13: On Backdrop `node_object_prepare()` requires a `Node` object;
  create it with `entity_create('node', $values)` first (D7 code passes a
  stdClass).
- 2026-12-13: Running the Backdrop test sites next to the D7 baseline: the
  baseline's MariaDB container listens on 3306 (host network), so start the
  local mysqld with `mysqld_safe --port=3307` (socket clients are unaffected)
  and use `PORT_A=8090 PORT_B=8091 scripts/test-site.sh ...`.
- 2026-12-13: A page callback that prints output and returns NULL (D7's way
  to skip page rendering, e.g. JSON autocomplete callbacks) gets a full HTML
  page appended on Backdrop. Call `backdrop_exit()` after printing, or use a
  JSON delivery callback (select2widget).
- 2026-12-13: Backdrop Flag no longer invokes the Flag 2.x `hook_flag($action, ...)`;
  use `hook_flag_flag()` / `hook_flag_unflag()`. `hook_flag_unflag()` runs
  *before* the flagging row is deleted, so `is_flagged()` is still TRUE there
  (trash_flag works around it when rebuilding node grants).
- 2026-12-13: The vendored backdrop-contrib `select2` module turns every
  select and autocomplete textfield into Select2 by default. Elements that set
  up Select2 themselves need class `no-select2`.
- 2026-12-13: Field API fills in default widget/formatter settings only at the
  top level: an instance that sets part of a nested settings array loses the
  other nested defaults. Merge them in code.
- 2026-12-13: jQuery 3 `.data('fooBar')` reads `data-foo-bar`, not
  `data-fooBar` (which HTML lowercases). D7 code with camelCase data
  attributes needs `.attr('data-fooBar')`.
- 2026-12-13: Converting a D7 `hook_views_default_views()` export: run the
  export's PHP (`$view = new view(); ...`) on a Backdrop site with the module
  enabled, `$view->save()`, dump `config('views.view.NAME')->get()` to JSON,
  then add `_config_name`, `module`, `storage: 4`, `core: 0` and ship it in
  the module's `config/` (trash_flag).
