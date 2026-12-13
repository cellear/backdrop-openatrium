# Handoff 2026-12-13: Open Atrium P0 (Prep)

Thread: "Start the Open Atrium port prep". Spec: DOC/open-atrium-plan.md, P0.

## Outcome

All four P0 tasks done; stopped before P1 as asked.

1. **D7 baseline** (`d7-baseline/`): OA 7.x-2.652 drupal.org tarball (D7.88,
   Panopoly 1.87), PHP 7.3.33, MariaDB 10.6, Drush 8.5, dblog, standard
   install. `build.sh` verified from scratch (~5 min). Fixes needed: mod_rewrite,
   Composer Drush, Search API index tables (see d7-baseline/README.md).
2. **Acceptance features** (`tests/behat/`): 14 features, 36 scenarios, 399
   steps, all green on D7 (twice, and on a fresh build). List and caveats in
   DOC/acceptance-features.md. No @javascript; JS-only widgets (media browser,
   notification recipients) are set up by API.
3. **Repo skeleton**: `openatrium` profile (Panopoly closure + OG + flag)
   installs on Backdrop 1.35.2; Panopoly modules synced at backdrop-panopoly
   987ef37 (`scripts/sync-panopoly.sh`); 31 backdrop-contrib projects vendored
   at release tags (DOC/dependency-catalog.md); test-site/dev-setup scripts
   adapted.
4. **OG smoke** (DOC/og-smoke.md): OG SimpleTests 30/30 classes pass (1,602
   passes) once entityreference_prepopulate was vendored; og_subgroups 1/2 (its
   other test needs D7's entity_feature); Flag 13/14 (one needs Rules). The
   D7-vs-Backdrop OG access matrix script shows 0 differences.

## Not done / open

- Backdrop Behat run of the features is P4: reuse backdrop-panopoly's
  tests/behat driver; FeatureContext needs small Backdrop adjustments (listed
  in DOC/acceptance-features.md).
- Images of the baseline (screenshots) not taken.
- og_subgroups' permissions-inheritance test needs porting (P2 subspaces).
- The repo was created by Luke (this session can't create repos); main got an
  initial commit directly, everything else is on the P0 PR.

## Files

d7-baseline/*, tests/behat/*, tests/og-smoke/*, openatrium.{info,profile,install},
PANOPOLY_COMMIT, modules/{panopoly,contrib,oa}, themes/README.md,
scripts/{test-site,dev-setup,sync-panopoly}.sh, scripts/php-router.php,
DOC/{acceptance-features,dependency-catalog,dev-environment,og-smoke}.md,
LEARNINGS/{d7-baseline,porting}.md, README.md.
