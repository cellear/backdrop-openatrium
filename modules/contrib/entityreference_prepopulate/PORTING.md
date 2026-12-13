# entityreference_prepopulate (vendored)

Vendored from backdrop-contrib/entityreference_prepopulate 1.x-1.0.2 (latest
tag and commit on 2026-12-13). Module code unchanged; its OG tests failed.

## Patched from 1.x-1.0.2 (tests only)

- `entityreference_prepopulate_test` set the OG context with
  `og_context('node', $node)` in hook_init(). og_context() caches a context
  set that way under the group's ID, so the later `og_context()` call never
  sees it (D7 OG 7.x-2.x does the same, so the D7 test has the same problem).
  The test module now provides the `?gid=` group as an OG context provider,
  and both OG test classes enable it with `og_context_negotiation_set()`.
- EntityReferenceOgContextTestCase hard-coded the group's node ID as 1; it
  uses `$group1->nid`.
- Declared the test class properties (PHP 8.2 dynamic property deprecation).

Upstream: no issue filed yet (threads can't reach the backdrop-contrib API).
