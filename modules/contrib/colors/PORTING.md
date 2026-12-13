# colors: Backdrop port notes

- Source: Drupal 7 colors 7.x-1.0-rc1, as shipped in Open Atrium 7.x-2.652,
  with OA's patches (og integration, entityreference to taxonomy terms). No
  backdrop-contrib port existed.
- Used by: fullcalendar_colors (backdrop-contrib fullcalendar, vendored in
  modules/contrib/fullcalendar), which OA uses for event colors. Nothing else
  in OA calls it directly.

## What changed

- **No CTools dependency.**
  - `colors_include_api()` replaces `ctools_plugin_api_include()`: includes
    `PATH/MODULE.colors.inc` for modules implementing `hook_colors_api()`
    (same `api`/`path` keys).
  - Colors' own integrations (`includes/{node,user,taxonomy,og}.colors.inc`)
    are `require_once`d when colors.module loads, unconditionally, so
    `module_implements()` always sees `node_colors_info()` etc. (D7 declared
    `node_colors_api()` etc. on the other modules' behalf.) Loading them
    only for enabled modules broke when Colors was enabled together with
    taxonomy: Colors loaded first and the menu tabs were built without it.
  - Generated CSS: `public://colors/CALLER.css` (`colors_css_uri()`) instead
    of `ctools_css_store()`. `colors_create_css()` still returns a URI usable
    as an `#attached` CSS key. `hook_flush_caches()` clears and rebuilds it.
- Variables → `colors.settings` config, **keeping the D7 variable names as
  keys** (`colors_TYPE_enabled`, `colors_weight_TYPE`,
  `colors_process_order_enabled`); use `colors_variable_get()` /
  `colors_variable_set()`. `colors_update_1000()` migrates every `colors_*`
  variable. The `colors` table is unchanged.
- `colors_build_css()` only writes color values (hex, names, rgb/hsl[a]); D7
  relied on `ctools_css_filter()`. Values for options without a mapping are
  skipped.
- Integrations:
  - Entity type/bundle via `colors_entity_type_bundle()`: `->entity_type` /
    `->bundle` set by callers (FullCalendar does), else the entity's own.
  - user: roles are machine names; class `colors-user-role-ROLE`.
    `entity_load('user')` → `user_load_multiple(FALSE)`.
  - taxonomy: vocabularies are keyed by machine name, so the per-vocabulary
    setting is `colors_taxonomy_term_VOCABULARY_enabled`. Reads field values
    from the instance fields instead of casting the entity to an array.
  - og: groups listed with `entity_load_multiple()`/`->label()`. Classes are
    now `colors-og-GROUPTYPE-GID`, which is what `colors_build_css()` writes
    for the stored selector `colors_og_GROUPTYPE_GID` (D7 emitted
    `colors_og_...` with underscores and the member's entity type, which
    never matched the CSS).
  - field_collection integration dropped (no field_collection in Backdrop).
- For multi-value types (taxonomy), unticking every vocabulary now turns
  the type off again (D7 only ever turned it on).
- Farbtastic + `js/colors.admin.js` are `#attached` to the color picker
  element.

## Tests

The D7 module had none. `tests/colors.test`: ColorsTestCase (API, CSS
building and filtering, node type / user / taxonomy colors through the admin
forms, generated CSS file, settings form) and ColorsOgTestCase (per-group
colors). `colors_test` is a consumer like fullcalendar_colors
(`hook_colors_build_selector()`, `hook_colors_rebuild()`).

## Gaps

- The default `colors_colors_build_selector()` returns the bare class name
  (no leading dot), as in D7; consumers such as fullcalendar_colors supply
  their own selector builder.
