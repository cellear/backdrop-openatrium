# LEARNINGS

Discoveries made while porting Panopoly to Backdrop: things that surprised
us, cost time, or that the next agent (or person) should know before starting.

- One file per topic. Each entry is a dated bullet:
  `- yyyy-mm-dd: what we found, and what to do about it.`
- Add to the end of the matching file; start a new topic file if none fits.
- Keep entries short and link to `DOC/`, `HANDOFF/` or code for detail.
- `DOC/` holds settled reference docs; LEARNINGS holds the gotchas and
  findings behind them.

| File | Topic |
|---|---|
| [cloud-environment.md](cloud-environment.md) | Cloud threads, network access, Docker |
| [d7-baseline.md](d7-baseline.md) | Rebuilding Drupal 7 Panopoly and running its Behat suite |
| [panopoly-d7.md](panopoly-d7.md) | How D7 Panopoly is put together |
| [porting.md](porting.md) | Porting modules to Backdrop, and testing them |
| [parallel-agents.md](parallel-agents.md) | Running many porting threads at once |
| [behat.md](behat.md) | Running Panopoly's Behat suite on Backdrop |
