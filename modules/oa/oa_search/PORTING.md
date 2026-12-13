# oa_search: Backdrop port notes

Source: oa_search 7.x-2.10 (Open Atrium 7.x-2.652). The first commit on this
module is the unmodified D7 code. P3 task 10.

## Features → Backdrop

- Search API indexes (`node_index` alter, `user_index`, `solr_user_index`):
  the user indexes are entity_plus defaults in
  `oa_search.search_api_defaults.inc`; the node index alter (adds `created`,
  `og_group_ref:title`, `oa_section_ref:title`) is kept from D7. The D7
  server alter (DB table names) is dropped: search_api_db creates its own.
- Search API recalculates index fields on every cache flush and drops those
  whose property doesn't exist yet. `oa_section_ref` only exists once an app
  adds the instance, so `oa_search_ensure_index_fields()` re-adds the fields
  (on install, `hook_modules_enabled()` and, via a shutdown function,
  `hook_field_create_instance()` for og_group_ref/oa_section_ref) and clears
  the Facet API caches (`facetapi:` cache + delta-map statics).
- Facets: Backdrop's Facet API reads settings only from `{facetapi}`, so
  `oa_search_install_facets()` writes them there (as panopoly_search does).
- Views `oa_user_search` / `oa_user_solr_search` → `config/`.
- Page Manager: `oa_search_enable_pages()` enables `search-node` /
  `search-user` and disables `page-panopoly_search`, so `search/site/<term>`
  redirects to `search/node/<term>` as on D7.
- `oa_search.pages_default.inc`: removed `'sort_by' => NULL` /
  `'sort_order' => NULL` (PHP 8.1 deprecations in
  `ctools_context_keyword_substitute()`).
- Strongarm: `search_active_modules` += user → config `search.settings`.

## For other tasks

- `oa_toolbar_search` pane: reads `config_get('oa_toolbar.settings',
  'oa_toolbar_style')`. oa_toolbar (P3 task 11) should store that key there.

## Tests

`tests/oa_search.test` (OaSearchWebTestCase) covers search.feature: visible
content found, private space content hidden from non-members, Space facet,
member sees private content, user search. It makes a stand-in `oa_wiki_page`
type if needed. The test process keeps stale field/property/entity caches:
`indexAll()` clears them and indexes with `cronRun()`.
