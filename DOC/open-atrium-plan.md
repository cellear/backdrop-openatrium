# Open Atrium 2 → Backdrop: porting plan (proposal)

Status: **approved by Luke 2026-12-13 (all 5 decisions below). P0 done 2026-12-13** (see HANDOFF/handoff-2026-12-13-p0-prep-claude.md). Builds on [open-atrium.md](open-atrium.md) (size XL, ~40 tasks). Next project if this succeeds: move OA from Panels Everywhere to Backdrop Layouts.

Source: Open Atrium 7.x-2.x final, versions pinned in its `drupal-org.make` (D7 core 7.88 + patches, Panopoly 1.87). Same method as Panopoly: one agent per task, PR per task, done = tests pass.

## What Open Atrium is

Open Atrium is a **team collaboration platform**, sometimes called an intranet or extranet in a box. Phase2 Technology built it (OA 1 in 2010, the Panopoly-based OA 2 in 2013). An organization installs one site, and each team, project or department gets its own **space**: a private or public area with its own members, content, dashboard and permissions.

**Who uses it:** organizations that want self-hosted, access-controlled collaboration instead of SaaS tools: government agencies, nonprofits, universities, companies' internal teams and client-facing project sites. drupal.org shows 107 sites still reporting it. It has been unsupported since 31 October 2022 (Drupal 7 end of life), so those sites have no maintained upgrade path, and a Backdrop port gives them one.

**What it gives users:**
- **Spaces and subspaces:** groups with open, moderated or invite-only membership, nested so members and permissions inherit (for example Agency → Division → Project).
- **Sections with access control:** each space is split into sections (discussion, docs, calendar, files, tasks), and a section can be limited to chosen **teams** or members.
- **Discussions:** threaded forum posts with replies and attachments, and replies by email.
- **Documents/wiki:** pages with revisions and diffs, organized in a book-style hierarchy.
- **Events calendar:** per-space calendars, iCal feeds and import.
- **Files:** a file browser across documents and uploads.
- **Work tracker:** tasks/issues with status, priority, assignee and comments.
- **Notifications:** email on new content and replies, per-user subscriptions, daily/weekly digests.
- **Activity river and dashboards:** recent activity per space and per user, a personal dashboard, favorites.
- **Drag-and-drop layouts:** Panopoly's in-place editor with OA widgets on space and section pages, plus per-space branding (logo, colors, banner).
- **Search, a toolbar with space switcher, and user profiles/directories.**

## Organic Groups

OG is the foundation: a space is an OG group, every post is group content, and access, membership, roles and the space switcher all go through OG. 13 OA projects depend on `og` directly and 9 on `og_ui`.

**OG itself is already ported, so we don't need to port it.** `backdrop-contrib/og` is a full port of D7 OG 7.x-2.10 (OA pins 2.9). It is maintained (latest release 1.x-2.10.2, commits through April 2026), includes og_ui, og_access, og_context, og_register, og_field_access and og_demo, and ships its SimpleTests. It has 10 open issues, mostly admin UI polish. backdrop-contrib/og_subgroups (2.0.1-alpha) also exists. Its dependencies (entity_plus, entity_ui, entityreference) are in core, already in this repo, or in backdrop-contrib. All **41 OG API functions** that OA calls exist in the Backdrop port.

**What still needs porting** (the only OG functions OA calls that are missing):
- **og_vocab** (2.5k lines + tests): per-space taxonomies, used by sections and search.
- **og_menu_single** (0.8k): one menu shared by all spaces, with a subtree per space.
- **og_session_context** (0.1k): remembers the current space across pages.
- **og_variables** (0.4k): per-space settings. Decision 5 replaces it with a config-override shim.

**The real OG risk is behaviour, not code.** Access is where OA gets complicated: oa_access and oa_sections add their own node grants on top of og_access, and OA's D7 core pins patches for node access (`node_access` with left joins, a static cache for node grants). P0 adds an **OG smoke task**: install Backdrop OG with og_subgroups, run its tests, and check group/member/grant behaviour against the D7 baseline before oa_core starts. So OG is not the biggest initial task; Message, Panels Everywhere and oa_core are bigger.

## Decisions (approved 2026-12-13)

| # | Decision | Recommendation |
|---|---|---|
| 1 | Where OA lives | New repo `cellear/backdrop-openatrium` holding an `openatrium` profile plus `modules/oa_*` and OA-only contrib. Backdrop has no profile inheritance, so the profile lists the Panopoly modules, which come from this repo (git submodule or copy at a tagged commit). |
| 2 | Definition of done | OA has no Behat suite. Write ~12 acceptance `.feature` files against a **D7 OA baseline** first (green there), then treat them as the spec, like Panopoly's. Port OA's 14 SimpleTests with their modules. |
| 3 | Panels Everywhere | Port it onto our Panels/Page Manager port (matches the "port Panels first, Layouts later" direction). Switching OA to Backdrop Layouts is a later, separate project. |
| 4 | Scope | Phase 1 = oa_core + collaboration apps (discussion, wiki, events, files, notifications, river, worktracker, search, subspaces, teams, toolbar, theme). Defer: oa_mailhandler + mail-in stack, oa_export, oa_domains, oa_analytics, oa_tour/bootstrap_tour, oa_devel, oa_sandbox. |
| 5 | ultimate_cron, variable | Drop ultimate_cron (core cron). Replace variable/og_variables with config plus a small per-space override shim instead of porting variable's realm system. |

## Phases

Each phase ends with a full SimpleTest run and the acceptance features that are reachable so far. Threads merge their own PRs once tests pass (as in Panopoly Waves A/B).

### P0 Prep — 4 tasks, sequential-ish
1. **D7 baseline**: OA 2.x on D7.88 in Docker (reuse the Panopoly baseline image), demo content, screenshots.
2. **Acceptance features**: ~12 Behat features on the D7 baseline: space create/join/private access, sections + section access, teams, discussion post/reply, wiki page, event + calendar, file upload, notifications email (captured mail), activity river, worktracker task, search, user dashboard. Must pass on D7.
3. **Repo skeleton**: new repo, `openatrium` profile that installs on top of the Panopoly modules, test-site and Behat scripts copied from this repo, dependency catalog, vendor the 32 backdrop-contrib modules (og, flag, paragraphs, feeds, fullcalendar, …) at pinned tags.
4. **OG smoke test** (after 3): run Backdrop OG + og_subgroups tests on our stack; create spaces, members, roles and private content by script and compare access with the D7 baseline. Report gaps before P2.

**P0 baseline notes** (from Luke's local D7 Open Atrium, 2026-12-13, first-hand):
- Versions: openatrium **7.x-2.652** (latest release, full drupal.org tarball, no extra patches) on **Drupal 7.88**, Panopoly 7.x-1.87, oa_core 7.x-2.92. Matches the 7.x-2.x branch head used for the estimate.
- **PHP 7.3** (7.3.33). PHP 7.4 shows deprecation/notice output on every page (curly-brace offsets in media_colorbox, array-offset notices in menu_block line 625). MariaDB 10.6 works.
- The default "install from database dump" path fails under `drush si` (`PDOException ... 1103 Incorrect table name ''`, install_from_db.profile line 242). Use the standard install: `drush si openatrium install_from_db_form.quickstart=standard -y`.
- Drush 8 (8.5.0) added via the same small Dockerfile as the Panopoly D7 baseline.
- Expected status-report warnings: no Geofield Map Google API key, writable settings.php, no update data, three user e-mail templates unset. dblog is off by default: enable it on the baseline so runtime errors are logged.
- Luke's local site is a manual reference for reviews; agents use the cloud baseline (P0.1).

### P1 Contrib — 11 tasks, all parallel (needs P0.3)
message · message_notify + message_subscribe + message_digest · og_menu_single + og_session_context · og_variables shim · og_vocab · panels_everywhere + panels_customerror · htmlmail (mailhandler/mailcomment deferred) · small UI ×3 (fasttoggle, multiform, reference_option_limit, select2widget, trash_flag, media_colorbox, date_facets, fullcalendar_create, dhtml_menu) · theme helpers (colorizer, colors, conditional_styles, bootstrap_library).

Also in parallel: **theme task** (oa_basetheme/oa_radix + oa_theme; compile Sass once, commit CSS) — it doesn't depend on P1.

### P2 oa_core — 7 tasks (needs P1 OG + message + panels_everywhere)
1. Profile + oa_core base (spaces, oa_config, oa_variables, oa_update)
2. Access: oa_access, oa_permissions, oa_adminrole, og_access integration
3. Sections + teams: oa_sections, oa_section_context, oa_teams
4. Messages + river: oa_messages, oa_river, oa_news
5. Users: oa_users, oa_panopoly_users
6. Layout + widgets: oa_layouts, oa_widgets, oa_buttons (+ command_buttons), oa_responsive_regions, oa_site_layout
7. Misc: oa_date, oa_diff, oa_wysiwyg

Tasks 2–7 can run in parallel once task 1 merges. Features exports → `config/` as in Panopoly.

### P3 Apps — ~12 tasks, all parallel (needs P2)
oa_discussion · oa_wiki · oa_events + oa_events_import · oa_files + oa_angular · oa_media · oa_notifications + oa_messages_digest + oa_htmlmail · oa_comment · oa_worktracker · oa_search + oa_sitemap · oa_subspaces + oa_clone · oa_toolbar + oa_contextual_tabs + contextual_tabs · small apps bundle (oa_home, oa_favorites, oa_archive, oa_related + paragraphs, oa_appearance, oa_brand, oa_styles, oa_admin, oa_project, oa_wizard, oa_markdown).

### P4 Integration — 2 tasks
Install-from-scratch fixes and full acceptance run; then **stop and hand to Luke** to run the features himself (DDEV), as with Panopoly step 4.

## Totals

~36 tasks in Phase 1 scope (4 + 12 + 7 + 12 + 2), peak parallelism ~13 threads (P1 + theme, then P3). Deferred apps add ~5 tasks later.

## Risks

- OG on Backdrop behaving differently from D7 OG (access, membership, group context) — P0.2 features catch this early.
- Volume of exports (~41k lines) → config; repetitive but large.
- Pinned Panopoly 1.87 vs our port (7.x-1.x head): small; fix in the oa_* module, not in Panopoly, unless it's a real Panopoly bug.
- AngularJS 1.x (oa_files, oa_sitemap) is EOL; ported as-is.
