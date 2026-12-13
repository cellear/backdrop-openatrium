# Search bundle: vendoring notes (wave plan task A9)

Covers `search_api`, `search_api_db`, `search_api_solr` and `facetapi` in
`modules/contrib/`. All four are backdrop-contrib ports, copied in (not
re-ported).

| Project | Panopoly D7 pin | Vendored from backdrop-contrib |
|---|---|---|
| search_api (incl. search_api_views, search_api_facetapi, search_api_multi) | 1.27 | tag 1.x-1.29.5 |
| search_api_db | 1.8 | tag 1.x-1.10.0 |
| search_api_solr | 1.15 | tag 1.x-1.16.0 (bundles its Solr client; no SolrPhpClient library needed) |
| facetapi | 1.6 | 1.x-1.0.4 + one later bug-fix commit (709d58a, "Undefined array key module") |

Panopoly's `panopoly_search.make` carries no patches for these projects.

## Changes made on top of the backdrop-contrib code

search_api:
- `tests/search_api_test.module`: the test entity is now a class
  (`SearchApiTestEntity extends Entity`). Core hooks such as
  `filter_entity_insert()` type-hint `EntityInterface`, so the D7 stdClass
  entity fatals. URI callback returns `options`. `explode()` on NULL fixed.
- `tests/config/search_api_test.settings.json`: defaults were the strings
  `""` and `"FALSE"`; `"FALSE"` is truthy, so every indexing call threw.
  Now `8` and `false` (the D7 defaults), same in the update hook.
- `includes/callback_add_url.inc`: tolerate a URI array without `options`.
- `includes/callback_add_aggregation.inc`: declare `$changes` (PHP 8.2
  dynamic property deprecation).
- `search_api.test`: don't assert HTTP 200 for `user/logout` (Backdrop's
  `backdropLogin()` may visit it while anonymous, which is a 403); expect
  "| Backdrop CMS" page titles; `SearchApiUnitTest` uses the `testing`
  profile (standard's sample nodes skewed counts) and saves nodes with a uid.

search_api_db:
- `search_api_db.test`: same `user/logout` change. `.tests.info` had CRLF
  line endings, which `scripts/test-site.sh list` can't parse; converted.

facetapi:
- `facetapi_ctools_export_form()` was stubbed to return `''`, which broke the
  export page ("is an invalid render array key"); restored the D7 CTools body.
- `EXPORT_IN_DATABASE` / `EXPORT_IN_CODE` renamed `FACETAPI_EXPORT_IN_*`:
  CTools (now on main) defines the same constants, and loading both warned
  in every test class.
- Undefined `$schema['export']['boolean']` guarded.
- Tests: place facet blocks with `layout_load('default')->addBlock()` instead
  of the D7 block admin form; `parent::setUp($modules)` instead of
  `forward_static_call_array('parent::setUp')`; declare
  `FacetapiTestAdapter::$semaphore`.
- **Dropped the `current_search` submodule.** Panopoly doesn't use it, and
  its admin UI (CTools export UI in D7) was never ported in backdrop-contrib:
  its list/edit pages 404 and 12 of its test assertions fail. Copy it back
  from backdrop-contrib/facetapi if ever needed.
- Removed empty `*.tests.info` files (run-tests.sh aborts on them).

## Tests (Backdrop 1.35.2, PHP 8.3)

SearchApiWebTest 359/0, SearchApiUnitTest 27/0, SearchApiDbTest 266/0,
FacetapiAdminInterfaceTestCase 183/0, FacetapiSearchPageInterfaceTestCase
45/0, FacetapiBugFixTestCase 53/0, FacetapiApiFunctions 137/0 (passes/fails,
0 exceptions). search_api_solr has no SimpleTests: enable-checked only (no
Solr server in the cloud). A smoke script indexed and searched nodes through
a search_api_db server.
