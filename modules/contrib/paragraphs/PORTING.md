# paragraphs: Open Atrium notes

Vendored from backdrop-contrib paragraphs 1.x-2.0.0-alpha2 (see
DOC/dependency-catalog.md). Used by oa_related (P3 task 13).

## Patched here

- `paragraphs_requirements()` called `backdrop_get_installed_schema_version()`
  in every phase. During the profile installer it runs (phase `install`)
  before the database functions are loaded and fataled with "Call to
  undefined function db_query()", so the openatrium profile could not list
  paragraphs. The schema-version fix-up now skips the `install` phase.
  (2026-12-13, P3 task 13; no upstream issue filed.)

## Notes for Open Atrium

- Bundles are config (`paragraphs.type.<bundle>`); there is no
  `hook_paragraphs_info()`. oa_related ships its four bundles in config/.
- The widget's add buttons in "button" add mode only work with JavaScript:
  the bundle comes from `_triggering_element_name` (AJAX).
- Its tests (ParagraphsWebTestCase etc.) are P2 task 0's.
