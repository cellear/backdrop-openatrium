# comment_alter (vendored)

Vendored from backdrop-contrib/comment_alter 1.x-1.0.0 (latest tag and latest
commit on 2026-12-13). Its tests failed on Backdrop 1.35.2; patched here.

## Patched from 1.x-1.0.0

Module (real bugs):

- `comment_alter_get_alterable_fields()`: restored the D7 check that a field
  also attached to the comment bundle is not comment-alterable (the Backdrop
  port dropped it; the field settings form still says so).
- `comment_alter_get_changed_fields()`: return early if either revision of a
  comment's alteration no longer loads. Viewing a node after one of its
  revisions was deleted threw `EntityMalformedException` (Backdrop caches
  loaded comments, so they kept the deleted revision IDs).
- `comment_alter_node_revision_delete()`: reset the comment entity cache after
  deleting the alteration records, for the same reason.

Tests (test-only bugs):

- Backdrop content types have comments disabled and closed by default: the
  base test enables and opens them, and gives the user `access comments`,
  `post comments`, `skip comment approval` and `administer fields` (Backdrop's
  Field UI needs it).
- The comment_alter flag lives in `$instance['settings']['comment_alter']`
  (Backdrop drops unknown top-level instance keys); the form field is
  `instance[settings][comment_alter]`.
- Field UI omits the "Add existing field" select when there is nothing to
  offer.
- Backdrop's Diff renders an empty original value as `<td>&nbsp;</td>`
  (D7: `<td><div>&nbsp;</div></td>`).
- File tests: the unlimited widget's upload is a multiple input
  (`files[..._1][]`); preview after saving can't re-upload into the same
  delta, so it previews the comment body only.
- Declared the test class properties (PHP 8.2 dynamic property deprecation).

Upstream: no issue filed yet (threads can't reach the backdrop-contrib API).

Not covered by tests: `_comment_alter_form_node_type_form_alter_submit()`
reads `$form_state['groups']`, a D7 vertical-tabs detail; the per-type
settings (latest revision as default, diff link, root only) may not save.
