# panopoly_search

**Status:** ported (wave plan task B6). Search runs on the Search API
database server; the Solr server and index ship disabled, as in D7.

Port of Panopoly 7.x-1.x `panopoly_search`. Searches go to a Page Manager
page at `search/site/%keywords` with the result count, a search box, the
results view and a "Filter by Type" facet.

## What came over from Drupal 7

| D7 | Backdrop |
|---|---|
| `features.inc`: search servers/indexes (`hook_default_search_api_*`) | Same hooks, `panopoly_search.search_api_defaults.inc` (see change below) |
| `pages_default.inc` (search page, two handlers: Solr, Database) | Unchanged CTools export |
| `facetapi_defaults.inc` (22 facet settings) | Same file, saved to `{facetapi}` on install (below) |
| `views_default.inc` (`panopoly_database_search`, `panopoly_search`) | `config/views.view.*.json` |
| `strongarm.inc` (`facetapi:block_cache:*`) | Dropped: Backdrop's Facet API has no block cache setting |
| `hook_install()` variables | `search.settings` config, `search_api_facets_search_ids` state |
| Plugins: access `solr`, `search_api_index`; panes `facet`, `search_box`, `search_current` | Unchanged apart from `backdrop_*` names |
| Pantheon Solr auto-setup (`pantheon_apachesolr`) | Dropped (D7-only Pantheon module); `panopoly_search_enable_solr()` kept |
| Updates 7001-7008 | Dropped (`hook_update_last_removed()`) |

The D7 exports that are only kept for reference are in `legacy/`.

## Backdrop changes

- **Search box block.** D7 Panopoly had no search box outside the search
  page: the demo home page (panopoly_demo) carried the `search_box` pane, and
  search.feature searches from the home page (`#search-form`). This module
  adds a "Panopoly search form" block rendering that pane and places it in
  the default layout's header on install. A site with its own home page
  layout must place it there too.
- **Facet settings.** backdrop-contrib Facet API reads facet settings only
  from its `{facetapi}` table and never calls
  `hook_facetapi_default_facet_settings()`. `panopoly_search_install_facets()`
  saves the D7 defaults there (enabled: `type`, `created` on the DB index).
- **Database server export without the `indexes` option.** D7 exported
  search_api_db's table map with fixed names such as
  `search_api_db_database_node_index_search_api_access_node` (56 chars); with
  a database prefix that passes MySQL's 64-character limit and indexing fails.
  Without it, search_api_db picks names that fit.
- **Page Manager cache reset in `hook_install()`.** During a profile install
  CTools has already cached the `page_manager_pages` defaults without this
  module, so `search/site` wasn't registered and searches fell through to
  core's `search/node`.
- Dependencies: D7 `entity` dropped (search_api brings entity_plus), `panels`
  added (the page uses it). `strongarm`/`features` dropped.

## Tests

`tests/panopoly_search.test` (`PanopolySearchTestCase`, testing profile)
mirrors search.feature on the database server: install checks, empty search,
no results, results with the "Filter by Type" facet, logging to "Top search
phrases", text in a Panelizer pane found, new content found right away.
109 passes, 0 fails.

`tests/behat/run.sh upstream/features/search.feature` on a fresh panopoly
profile site with panopoly_test enabled (2026-12-12): **3/6 pass** (empty
search, no results, search with results and the facet). The other three
stop at steps outside this module:

- "Search for content in widgets": no "Add text" link in the IPE modal
  (panopoly_widgets, wave plan B2). The search side (text in a Panelizer
  pane is found) is covered by the SimpleTest.
- "New content should be indexed immediately": the profile's administrator
  role has no `panopoly_test_page` permissions (and the
  `node/add/panopoly-test-page` route was missing after enabling
  panopoly_test with the drush shim). Then the "Editor" select won't offer
  `plain_text`: Backdrop core (`filter_process_format()`) hides the fallback
  format when a user has other formats; D7 showed it.
- "Search queries are logged": the administrator role lacks
  `access site reports` (known; see DOC/behat.md).

Earlier, with site-local stand-ins for those (a test page type, the
permissions, the fallback format shown) 5/6 passed.

Solr can't be tested here (no Solr server).
