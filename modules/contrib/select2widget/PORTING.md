# select2widget: Backdrop port notes

Port of Drupal 7 **select2widget 7.x-2.9**, exactly as shipped in Open Atrium
7.x-2.652 (no OA patches). P1 task 9. The first commit in git is the
unmodified D7 source.

## What changed

| D7 | Backdrop |
|---|---|
| Libraries API + `sites/all/libraries/select2` (3.5.2), jquery_update, entity | Depends on the vendored backdrop-contrib `select2` module, which ships Select2 3.5.4 (same 3.x API). `select2widget_library_info()` keeps the D7 library name `select2widget/select2` and depends on `select2/select2`. `hook_libraries_info()` and the library requirement check are gone |
| `select2` module integration (none in D7) | Widget elements get class `no-select2` so the select2 module's site-wide select/autocomplete conversion leaves them alone |
| `variable_get('select2_delay')` | `select2widget.settings:delay`; `select2widget_update_1000()` migrates |
| Entity API (`entity_load_single`, `entity_id`, `entity_label`, `entity_extract_ids`, `entity_view($type, array(...))`) | Core: `entity_load()`, `$entity->id()`, `->label()`, `entity_view($entity, ...)` |
| Taxonomy `vid`, `taxonomy_vocabulary_machine_name_load()`, `vocabulary_machine_name`, termstatus `status` | Backdrop terms store the vocabulary machine name (`vocabulary`); new terms via `entity_create('taxonomy_term')` |
| Field types `list`, `list_text`, `list_number` | Plus Backdrop's `list_integer`, `list_float`, `list_boolean` |
| AJAX callback: match functions print JSON, callback returns NULL | Same functions (oa_core calls them), but `select2widget_ajax_callback()` calls `backdrop_exit()` after them: Backdrop renders a page for a NULL result. **oa_core's own copy of the callback needs the same when ported.** Missing field/instance returns 404 |
| `Drupal.behaviors`, `Drupal.settings`, `Drupal.t`, jQuery version check with `alert()` | `Backdrop.*`; the version check (which failed on jQuery 3.6) is replaced by a check that Select2 is loaded; the plain select widget is now also processed once per element |

Bugs fixed while porting (behaviour differs from D7):

- Cardinality was looked up in `$form_state` by hand and came out NULL when
  the field had `#parents`; now `field_widget_field()`.
- Nested `select2widgetajax` settings an instance didn't set raised notices
  (Field API merges defaults only at the top level); now merged with the
  widget's defaults (`_select2widget_ajax_settings()`).
- Taxonomy matches read `set_level` / `match_operator` from the wrong level
  of the widget settings, so "last level only" and "Contains" never applied.
- With "Deny any new terms", unknown terms were still created on submit (only
  the client side refused them); now a validation error. LIKE input is
  escaped with `db_like()`.

## Tests

D7 had none. `Select2WidgetTestCase` (new, 171/0): select widget on a list
field (settings for JS, `no-select2`, multiple save, required single select),
AJAX widget on an entity reference field (matches, STARTS_WITH/CONTAINS,
label and teaser rendering, JS settings, saving `label (id)` and bare ids,
edit form init, access), on a taxonomy field (matches with parents, last
level only, existing + new terms, new terms denied), and Field UI settings.

Also checked by hand in Chromium (Playwright) on site B: the AJAX widget
initializes, searches the callback, and the node saves; no JS errors.

Run: `scripts/test-site.sh test Select2WidgetTestCase`

## Gaps

- `node_reference` / `user_reference` (References module) and
  `language_field` are still listed as field types but untested; OA uses the
  widget on entityreference fields (oa_sections, oa_teams, og_complex).
- og_vocab branch of the callback is untouched until og_vocab lands (P1 task 5).
- `templates/user/user-profile--select2widget.tpl.php` and the
  theme-hook suggestions are kept as-is, unverified.
