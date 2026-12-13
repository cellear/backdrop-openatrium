# conditional_fields (vendored)

Vendored from backdrop-contrib/conditional_fields 1.x-3.0.2 (latest tag and
commit on 2026-12-13). Module code unchanged. Its tests were never updated
for the Backdrop port's API and failed (one class fataled).

## Patched from 1.x-3.0.2 (tests only)

- Test node type: Backdrop has no hook_node_info(); the test module ships
  `config/node.type.conditional_fields_test.json` (no title, as in D7).
- Vocabulary/terms: `TaxonomyVocabulary` + `entity_create('taxonomy_term')`.
- Dependencies are stored per bundle by field name (config
  `conditional_field.<entity>.<bundle>.<dependent>.settings`), not by D7
  instance IDs: `conditional_fields_dependency_insert()` takes one array
  (`entity_type`, `bundle`, `dependee`, `dependent`, `options`), and the UI
  selects offer field names.
- Only the options/text/number/taxonomy widgets are exercised, as in D7
  (Backdrop core also has date/email/link widgets the test can't fill).
- Backdrop hides field labels by default; the dependents show them above.
- Backdrop puts "Field dependencies" in a tab of admin/structure; the
  dependency operations dropbutton says "Delete"; the test node isn't nid 1.

Upstream: no issue filed yet (threads can't reach the backdrop-contrib API).
