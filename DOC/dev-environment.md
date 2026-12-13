# Development environment

The repo root **is** the `openatrium` Backdrop install profile.

## Backdrop test sites (porting threads)

`scripts/test-site.sh` (from backdrop-panopoly, adapted): `setup` builds site A
(openatrium profile, `/opt/backdrop`, :8080) and site B (standard profile with
every repo module copied in, `/opt/bdtest`, :8081); `sync` after each change;
`test [Class...]` runs SimpleTests; `list` shows the classes. Details in
backdrop-panopoly's DOC/dev-environment.md, all of which applies.

- Modules: `modules/panopoly/` (synced, don't edit; `scripts/sync-panopoly.sh`),
  `modules/contrib/` (vendored backdrop-contrib and new contrib ports),
  `modules/oa/` (Open Atrium's own modules).
- `openatrium.info` lists the full dependency closure in order; add modules
  there as they're ported.
- Status 2026-12-13: the profile installs on Backdrop 1.35.2 with all Panopoly
  modules plus og, og_ui, og_context, og_access, og_subgroups, flag
  (92 modules).
- Next to the D7 baseline: its MariaDB holds port 3306, so run the local
  mysqld on 3307 and the sites on 8090/8091 (see LEARNINGS/porting.md).

## D7 Open Atrium baseline

[d7-baseline/README.md](../d7-baseline/README.md). Acceptance features:
[acceptance-features.md](acceptance-features.md).

Last updated: 2026-12-13 by claude
