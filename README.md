# Backdrop Open Atrium

Open Atrium 2 (Drupal 7, 7.x-2.652) ported to Backdrop CMS, built on the
Panopoly port in [cellear/backdrop-panopoly](https://github.com/cellear/backdrop-panopoly).
The repo root is the `openatrium` install profile.

- Plan and decisions: [DOC/open-atrium-plan.md](DOC/open-atrium-plan.md)
- Dependencies: [DOC/dependency-catalog.md](DOC/dependency-catalog.md)
- Spec (acceptance features): [DOC/acceptance-features.md](DOC/acceptance-features.md)
- D7 reference site: [d7-baseline/README.md](d7-baseline/README.md)
- Dev environment: [DOC/dev-environment.md](DOC/dev-environment.md)
- OG on Backdrop check: [DOC/og-smoke.md](DOC/og-smoke.md)

| Path | Contents |
|---|---|
| `modules/panopoly/` | Panopoly modules, synced from backdrop-panopoly at `PANOPOLY_COMMIT` |
| `modules/contrib/` | backdrop-contrib modules OA needs, vendored at release tags |
| `modules/oa/` | Open Atrium modules (ported in P2/P3) |
| `themes/` | oa_radix / oa_theme (P1 theme task) |
| `d7-baseline/` | Docker build of the D7 Open Atrium reference site |
| `tests/behat/` | Acceptance features (pass on D7; the port's done-spec) |
| `tests/og-smoke/` | OG behaviour comparison script, D7 vs Backdrop |
| `scripts/` | Backdrop test sites, Panopoly sync |
