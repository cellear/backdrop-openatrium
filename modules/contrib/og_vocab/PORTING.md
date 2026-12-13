# og_vocab: Backdrop port notes

Source: og_vocab 7.x-1.2 exactly as shipped in Open Atrium 7.x-2.652
(`profiles/openatrium/modules/contrib/og_vocab`), including OA's five patches
(shared vocabularies, menu item, custom/overridden widget settings,
select2widget support). No backdrop-contrib port existed.

## The big change: vocabulary IDs are machine names

Backdrop vocabularies are config items with no numeric ID, and terms carry
their vocabulary's machine name in `$term->vocabulary`. Everywhere the D7
module took or stored a `$vid`, the port uses the **vocabulary machine name**:

- Tables `og_vocab`, `og_vocab_relation`, `og_vocab_vocab`: the `vid` column
  is `varchar(128)`. Column and function names are unchanged, so callers keep
  working once they pass `$vocabulary->machine_name` instead of
  `$vocabulary->vid` (OA: oa_clone, oa_files, oa_wiki, select2widget).
- `og_vocab_get_accessible_vocabs()` returns machine names.
- Sub-widget form keys are machine names:
  `og_vocabulary[und][0][<machine_name>][]` (D7: `...[0][<vid>][]`).

## Other changes

- Entity: `OgVocab` extends core `Entity` with `EntityPlusController`
  (entity_plus), like Backdrop OG's own entities. Not fieldable (nothing
  attached fields to it).
- Widget: D7 called a patched `ctools_field_invoke_field()` that accepted a
  mocked field; the port calls `field_default_form()` directly, so ctools is
  not a dependency. Filtering the entity's terms per vocabulary no longer uses
  `entity_metadata_wrapper()`.
- Behavior plugin: registered with `hook_entityreference_behavior_plugins()`
  (core entityreference) instead of a ctools plugin. Autocreated terms are
  built with `entity_create('taxonomy_term', ...)`. The OG vocab field's
  `taxonomy-index` behavior is core's instance behavior `taxonomy`.
- Variables `og_vocab_term_page_access` and
  `og_vocab_allow_shared_vocabularies` are config `og_vocab.settings`
  (`term_page_access`, `allow_shared_vocabularies`). The queue switch is OG's
  `og.settings:og_use_queue`; the queue is a `BackdropQueue`.
- Vocabulary deletion: `hook_taxonomy_vocabulary_delete()` (Backdrop
  vocabularies aren't entities, so `hook_entity_delete()` doesn't fire).
- Fixed a D7 bug: deleting a group added `vid = NULL` to the delete query, so
  the group's relations were never removed.
- `og_vocab_relation_delete()` added as a correctly spelled alias of D7's
  `og_vocab_realtion_delete()`.

## Group taxonomy pages (`group/%/%/admin/taxonomy/...`)

D7 copied the `admin/structure/taxonomy` menu items and hid other groups'
vocabularies with a `taxonomy_vocabulary_load_multiple` query alter. Backdrop
vocabularies don't come from a query, and Backdrop's taxonomy pages check
site-wide permissions (`edit terms in X`, ...) inside the page and form code.
So the port:

- Lists the group's vocabularies on its own page
  (`og_vocab_group_vocabularies_page()`, `includes/og_vocab.pages.inc`), with
  the "Existing vocabularies" (shared vocabularies) form below it.
- Wraps the copied page callbacks and the `taxonomy/term/%/edit|delete`
  callbacks. While they run, the user gets, for this request only, the
  site-wide `create/edit/delete terms in <vocabulary>` permissions its group
  permissions give (group `administer taxonomy` → all three, `edit terms`,
  `delete terms`). See `og_vocab_grant_vocabulary_permissions()`.
- Offers the vocabulary settings form at both `.../<vocab>/edit` (D7 path)
  and `.../<vocab>/configure` (Backdrop's name). `og_vocab_uri()` returns
  `admin/structure/taxonomy/<vocab>/configure` for site admins.
- New group vocabularies skip core's machine-name "exists" check and get a
  free name (`topics` → `topics1`), as D7 did.
- Term delete access: D7 hid the Delete button on the term form; Backdrop has
  a separate delete page, whose access callback the port overrides.

## Tests

`tests/og_vocab.test` (4 classes): the D7 access, widget and API tests plus
the unbind (queue) test, adapted to machine names. Added coverage: group admin
pages end to end (add vocabulary with per-bundle widget settings, add/edit/
delete terms without site permissions), relation API (owner, sharing,
deletion), autocomplete (tags) widget with term autocreate, saving and
re-editing a node through the widget, formatter.

`og_vocab_test` sets the OG context with a context negotiation provider: D7's
`og_context('node', $node)` in `hook_init()` doesn't work because OG caches
context per group ID (D7 OA's OG has the same code, so the D7 test likely
failed there too).

## Not ported / gaps

- D6 → D7 upgrade path (updates 7000–7104), its Migrate classes and
  `OgVocabMigrateTestCase`. There is no D7 → Backdrop upgrade path for the
  tables either (numeric vids would need mapping to machine names).
- `og_vocab_taxonomy_autocomplete()` / `og_vocab_taxonomy_autocomplete_validate()`
  (dead code in D7: no menu item or element used them).
- Rules integration mentioned in README.txt (not present in 7.x-1.2).
- The select2widget `select2widgetajax` branch is kept as in D7 but untested
  until select2widget is ported (P1 task 9); select2widget calls
  `og_vocab_load_og_vocab($vid, ...)` and must pass a machine name.
