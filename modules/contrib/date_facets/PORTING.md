# date_facets: Backdrop port notes

Source: date_facets 7.x-1.0 as shipped in Open Atrium 7.x-2.652
(`profiles/openatrium/modules/contrib/date_facets`, no OA patches). No
backdrop-contrib port existed. Open Atrium uses it for the "Created" facet of
oa_search (`query_type` `date_range` in `oa_search.facetapi_defaults.inc`).

## Changes

- `.info`: Backdrop format; classes registered with `hook_autoload_info()`
  (Backdrop has no class registry). Class names kept from D7.
- Dropped the Apache Solr and core Search query types (and their classes):
  Backdrop has neither the apachesolr module nor a core Search facet adapter.
  `hook_facetapi_facet_info_alter()` now only touches `search_api` searchers.
  (Solr via search_api_solr still goes through the Search API adapter.)
- Search API query type `build()`: the vendored search_api_facetapi
  (1.x-1.29.5) keys active searches by `facet@searcher` and facet results by
  facet name; D7 1.16 used the facet name and the field.
- Fixed a D7 bug in `build()`: counts used the operators of the *last*
  configured range for every range (so mixed past/future ranges miscounted).
- `drupal_*` → `backdrop_*`; `uasort(..., 'drupal_sort_weight')` →
  `backdrop_sort()`. The label callback skips values with no range.
- `date_range` is added to a facet's query types once (D7 added it twice).

## Tests

D7 had none. `tests/date_facets.test` (DateFacetsTestCase, 63 passes):
default ranges and render arrays, range → timestamp conversion, facet info
alter (query type, label callback, widgets), counts per range and filtering
by an active range (and by custom ranges from the facet settings) on a
search_api_db node index, and the facet display form (widget, query type,
range labels, delete).

## Gaps

- The range table is themed with `backdrop_add_tabledrag()` as in D7; the
  "Add a new date range" AJAX button rebuilds the whole form (D7 behaviour)
  and was not exercised in a browser.
- i18n string hooks kept behind `function_exists()`; Backdrop has no i18n
  string API, so they are inert.

Last updated: 2026-12-13 by Claude
