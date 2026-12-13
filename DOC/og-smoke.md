# OG smoke test (P0.4)

Does Organic Groups on Backdrop behave like D7 OG under Open Atrium?

## SimpleTests

backdrop-contrib og 1.x-2.10.2 and og_subgroups 1.x-2.0.1-alpha, on Backdrop
1.35.2 (PHP 8.3) via `scripts/test-site.sh test <classes>` (site B):

- **OG: all 30 classes, 1,602 passes, 0 fails.** All of og, og_access,
  og_context, og_field_access, og_ui. `OgNonMembersPublishingContentTestCase`
  first failed for lack of entityreference_prepopulate; vendored (test
  dependency only), it passes.
- **og_subgroups: 2 of 2** (since P3 task 9). `OgSubgroupsAccessFromDescendanceTestCase`
  needed D7 Entity API's `entity_feature` test module; it now uses a stand-in
  (`og_subgroups/tests/og_subgroups_entity_test`) and exposed stale hierarchy
  caches in og_subgroups, fixed there.
- **Flag: 13 of 14 classes pass.** `FlagHookInvocationsTestCase` needs Rules,
  which OA doesn't use.

## Behaviour comparison

`tests/og-smoke/og-smoke.php` builds a throwaway group type, a public and a
private group, a manager (group admin), a member, a pending member and an
outsider, three posts, and prints node access (view/update/delete),
membership, group roles and `og_user_access()` results as JSON.

    docker exec -w /var/www/drupal oad7 drush scr /repo/tests/og-smoke/og-smoke.php > d7.json
    php tests/og-smoke/og-smoke-backdrop.php /opt/backdrop > backdrop.json
    tests/og-smoke/compare.py d7.json backdrop.json

Result 2026-12-13: **0 differences** (4 users × 5 nodes × 3 operations, plus
membership, roles and permissions). D7 ran on the OA baseline, so OA's own
grant modules were active there too and didn't change raw OG access.

Not covered yet (needs OA code on Backdrop): oa_access / oa_sections /
oa_teams grants, og_subgroups inheritance, og_vocab. The acceptance features
cover those end to end.

Last updated: 2026-12-13 by claude (P3 task 9)
