# multiform: Backdrop port notes

- Source: multiform 7.x-1.3 as shipped in openatrium-7.x-2.652.
- Used by: oa_media (dependency) and media_bulk_upload / file_entity (multi-file edit after a Plupload upload).

## Changes

- `.info` files: Backdrop format, `type = module`; tests listed in `multiform.tests.info`.
- `drupal_*()` calls renamed to their `backdrop_*()` equivalents. The algorithm is unchanged.
- Test class extends `BackdropWebTestCase`, uses `backdropGet()`/`backdropPost()`.
- `multiform.example.inc` dropped (an unused example that redefined a test hook).

## Tests

`MultiformTestCase` (the D7 test, unchanged assertions): 43 passes, 0 fails.

## Gaps

None known. `hook_multiform_get_form_alter()` is still invoked (media_bulk_upload uses it).
