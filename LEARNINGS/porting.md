# Porting learnings

See also backdrop-panopoly's LEARNINGS/porting.md; everything there applies.

- 2026-12-13: On Backdrop `node_object_prepare()` requires a `Node` object;
  create it with `entity_create('node', $values)` first (D7 code passes a
  stdClass).
- 2026-12-13: Running the Backdrop test sites next to the D7 baseline: the
  baseline's MariaDB container listens on 3306 (host network), so start the
  local mysqld with `mysqld_safe --port=3307` (socket clients are unaffected)
  and use `PORT_A=8090 PORT_B=8091 scripts/test-site.sh ...`.
- 2026-12-13: Backdrop runs `hook_entity_delete()` after the entity's rows
  are deleted (D7 ran it before), so the deleted entity can't be loaded from
  the hook. D7 code that counts "still loadable references" there is off by
  one (found porting message's delete-on-reference cleanup).
- 2026-12-13: `scripts/php-router.php` used to overwrite `?q=` on `/`, so
  Backdrop's machine-name JS (`/?q=system/transliterate/...`) got the front
  page and machine names failed validation ("cannot be longer than 64
  characters"). Fixed; backdrop-panopoly's router has the same bug.
- 2026-12-13: D7 Entity API exportables port cleanly to Entity Plus's
  `EntityPlusControllerExportable`: `hook_default_<type>()` still works and
  defaults are created on module enable. In a module's own `hook_install()`
  call `entity_plus_defaults_rebuild(array('<type>'))` first if you need its
  default entities (e.g. as bundles for field instances).
- 2026-12-13: Converting a D7 views_default export to Backdrop config: include
  the .inc on a bootstrapped Backdrop site, `unset($view->core,
  $view->api_version, $view->disabled)`, set `$view->module`, `$view->save()`,
  and export `config('views.view.<name>')->get()` to the module's config/.
