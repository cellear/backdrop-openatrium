# Handoff 2026-12-13: Open Atrium P1 task 5 (og_vocab)

Thread: "Port OG Vocabulary to Backdrop". Spec: /mnt/project-files/openatrium/p1-tasks.md
task 5, DOC/open-atrium-plan.md.

## Outcome

og_vocab 7.x-1.2 (as shipped in OA 7.x-2.652, with OA's patches) ported to
`modules/contrib/og_vocab/`. No backdrop-contrib port existed.

- Tests: 4 classes, `OgVocabMenuAccessTestCase` 130, `OgVocabComplexWidgetTestCase`
  123, `OgVocabApiTestCase` 61, `OgVocabUnbindFromContentType` 9 passes, 0 fails.
  All 35 OG-family classes re-run: only the known og_subgroups
  entity_feature failure from P0.
- Enables and uninstalls cleanly on the openatrium profile site (not added to
  openatrium.info: P2 task 1 does that).

## Things the next tasks must know

- **Vocabulary IDs are machine names.** Every `$vid` in og_vocab's API and
  tables is the vocabulary machine name. OA code that passes `$vocab->vid`
  (oa_clone, oa_files, oa_wiki, select2widget) must pass
  `$vocab->machine_name`; terms use `$term->vocabulary`. oa_clone's raw
  `INSERT INTO {og_vocab}` still works with machine names.
- Group taxonomy pages grant site-wide per-vocabulary taxonomy permissions for
  the request (Backdrop checks them inside its forms). Details in
  modules/contrib/og_vocab/PORTING.md.
- `og_context('node', $node)` doesn't set the context seen by a later
  `og_context()` (OG caches per group ID). Use a context negotiation provider.

## Not done / open

- No D7 → Backdrop data upgrade for og_vocab tables (numeric vids).
- select2widget integration untested until P1 task 9.

## Files

modules/contrib/og_vocab/* (new), DOC/dependency-catalog.md (row),
LEARNINGS/porting.md (bullets), this file.
