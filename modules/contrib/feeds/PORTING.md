# feeds (vendored)

Vendored from backdrop-contrib/feeds 1.x-1.2.3 (upstream has one later
commit, a PHP 8.4 nullable-parameter fix). Used by oa_events_import (P3).
Its test suite was largely broken on Backdrop 1.35.2. P2 task 0 fixed what it
could in a timebox (Luke's choice, 2026-12-13); the rest is listed below.

## Patched from 1.x-1.2.3

Module (real bugs):

- HTTP download cache never worked: `feeds_boot()` set
  `cache_class_cache_feeds_http`, but Backdrop's `cache()` strips the
  `cache_` prefix and reads `cache_class_feeds_http`; and
  `FeedsHTTPCache::getInstance('cache_feeds_http')` built a cache for the
  nonexistent table `cache_cache_feeds_http`. Both fixed.
- `FeedsHTTPCache::clear()` called the D7 `parent::clear()`, which Backdrop's
  cache classes don't have. It now maps onto Backdrop's `delete()`,
  `deleteMultiple()`, `deletePrefix()`, `flush()`, `garbageCollection()`,
  which are overridden to remove cached files too. D7's `cache_lifetime`
  wait before garbage collection is gone (Backdrop has no such setting).
- `FeedsUserProcessor`: Backdrop's `user_save()` takes no `$edit`, so
  "block non-existent users" never blocked anyone. Sets status and saves.
- `libraries/http_request.inc` (cURL path): sends the SimpleTest user agent
  inside tests, as `backdrop_http_request()` does.
- job_scheduler (vendored, used by feeds): `unserialize(NULL)` deprecation
  guarded.

Tests (test-only):

- Fixtures: upstream moved them from `tests/feeds/` to `tests/resources/`
  without updating the tests; `backdropplanet.rss2` → `drupalplanet.rss2`.
- Users created with D7's `user_save(drupal_anonymous_user(), $edit)` →
  `FeedsWebTestCase::feedsUserSave(entity_create('user', array()), $edit)`.
- `TaxonomyVocabulary` objects, terms by `vocabulary` machine name; vocabulary
  form button is "Save vocabulary".
- `node_type_cache_reset()` after setUp creates types through the browser
  (programmatic imports in the runner otherwise can't see them).
- Bin name `feeds_http`, setting `cache_class_feeds_http`, config instead of
  `variable_set()` for `feeds_never_use_curl` and the cache dir.

## Remaining failures (full run 2026-12-13, Backdrop 1.35.2)

0 fails: CSVParser, ContentType, Enclosure, FetcherResult, HTTPCache,
MapperConfig, MapperDate, MapperHook, MapperUnique, Source, Unit;
FileFetcher (3 exceptions).

Can't run here (crash at setUp), with reason:

| Class | Reason |
|---|---|
| FeedsMapperDateMultipleTestCase | needs feeds_xpathparser (not vendored) |
| FeedsPreviewFeedsTamperTest | needs feeds_tamper (not vendored) |
| FeedsMapperProfileTestCase | needs D7 profile module (not in Backdrop) |
| FeedsMapperMultilingualFieldsTestCase | needs entity_translation (not in Backdrop) |
| Feedsi18nTaxonomyTestCase | needs i18n_taxonomy (not in Backdrop) |
| FeedsMapperFileTestCase, FeedsSyndicationParserTestCase | download the SimplePie library from GitHub during the test; fails in the cloud environment (HTTP 400 via proxy) |
| FeedsUIUserInterfaceTestCase | base class not loaded (feeds_ui/tests has no include of tests/feeds.test); adding it wasn't enough, not investigated further |
| FeedsPushTest | `PuSHSubscription` class lives in plugins/FeedsHTTPFetcher.inc and isn't loadable from the test; PubSubHubbub isn't used by OA |
| FeedsPreviewImportFormPreviewTest | crashes in the test (`title` on false); not investigated |

Still failing (not investigated in the timebox unless noted):

| Class | Fails | Notes |
|---|---|---|
| FeedsRSStoNodesTest | 89 | Imports succeed ("Created 10 nodes"); the failures check the `node` listing and dates as D7 rendered them |
| FeedsCSVtoUsersTest | 58 | |
| FeedsMapperListTestCase | 39 | testClearOutValues: list labels/options on the node form |
| FeedsFileHTTPTestCase | 34 | Some need example.com (no outbound DNS in the cloud); others get 404 for testing/feeds/nodes.csv from the test runner process |
| FeedsExamplesNodeTestCase | 24 | feeds_import default importer counts |
| FeedsMapperNodeSummaryTestCase | 24 | creates a text format via admin/config/content/formats/add (form differs) |
| FeedsMapperTaxonomyTestCase | 10 | |
| FeedsPreviewCSVTest | 7 | |
| FeedsSchedulerTestCase | 6 | |
| Feedsi18nNodeTestCase | 5 | |
| FeedsMapperFormatConfig | 5 | |
| FeedsAccountSwitcherTest, FeedsCSVtoTermsTest, FeedsMapperFieldTestCase, FeedsMapperPathPathautoTestCase, FeedsMapperPathTestCase | 4 each | |
| FeedsMapperLinkTestCase, FeedsPreviewNoImportTest | 3 each | |
| FeedsExamplesUserTestCase, FeedsHTTPRequestTestCase, FeedsSitemapParserTestCase | 2 each | |

Upstream: no issues filed (threads can't reach the backdrop-contrib API).
The cache bin and user_save bugs are worth reporting upstream.
