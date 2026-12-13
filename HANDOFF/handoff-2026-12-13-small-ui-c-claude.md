# Handoff 2026-12-13: P1 task 10, small UI C (Claude)

## Attempted / outcome

Ported date_facets 7.x-1.0, fullcalendar_create 7.x-1.0-alpha1 and
dhtml_menu master-dev (OA 7.x-2.652 copies) into `modules/contrib/`. No
backdrop-contrib ports existed (`git ls-remote` failed: repos don't exist).
None had D7 tests; wrote one SimpleTest class each:

| Class | Result |
|---|---|
| DateFacetsTestCase | 63 passes, 0 fails |
| FullcalendarCreateTestCase | 147 passes, 0 fails |
| DhtmlMenuTestCase | 80 passes, 0 fails |

Touched-area regression run (Facetapi ×4, SearchApiWebTest, SearchApiUnitTest,
SearchApiDbTest): all green. Browser checks with Playwright on site B:
calendar select → modal with prefilled date → save → event on calendar;
dhtml_menu bullet expand/collapse + remember cookie.

## Decisions

- dhtml_menu ported, not replaced: Backdrop core menu blocks have no
  in-place expandable sidebar tree (see modules/contrib/dhtml_menu/PORTING.md).
- date_facets: only the Search API query type kept (no Solr/core Search
  facet adapters on Backdrop).

## Open / for later tasks

- P2 oa_wiki: save its `dhtml_menu_settings` strongarm with
  `dhtml_menu_settings_save()` (same structure). oa_search: facet defaults
  with `query_type: date_range` work with the vendored search_api_facetapi.
- oa_events: vendored fullcalendar 1.5.1 library throws an `offsetTop` JS
  error in renderEvents and shows an empty header title (not from
  fullcalendar_create).
- None of the three are in openatrium.info yet (P2 task 1).

## Files

modules/contrib/{date_facets,fullcalendar_create,dhtml_menu}/ (incl.
PORTING.md, tests/), LEARNINGS/porting.md.
