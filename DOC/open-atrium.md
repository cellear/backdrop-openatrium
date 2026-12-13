# Open Atrium 2 → Backdrop Panopoly: porting estimate

Research only, 2026-12-13. Source: `git.drupalcode.org/project/openatrium` branch 7.x-2.x (last commit 2022-03-28, the 2.x final release), its `drupal-org.make`, and every nested `.make`/`.info` of the 45 projects it pins (checked out at the pinned tags). backdrop-contrib availability checked with `git ls-remote` on 2026-12-13.

## Verdict

**Size: XL.** Roughly 1.5–2× the Panopoly port. About **40 agent tasks** in 4 waves, plus a D7 baseline and acceptance tests that don't exist yet.

- Open Atrium's own code: 44 projects, ~70 modules, ~51k lines of PHP plus ~41k lines of Features/ctools exports.
- Contrib it adds beyond Panopoly: 62 projects. 32 have a backdrop-contrib port, 26 need porting (~45k lines D7; ultimate_cron could be dropped), the rest are replaced by core.
- **No spec tests.** OA ships 0 Behat features and 14 SimpleTest files (mostly contrib). Unlike Panopoly, "done" has to be defined first.

## What it builds on

- `base[] = panopoly`; pins Panopoly **1.87** (our port tracks 7.x-1.x head, so a small delta).
- Requires all Panopoly modules plus `navbar`, `backports`, `date_popup_authored`, `views_ui`, `simplified_menu_admin`, `save_draft`, `module_filter`.
- Libraries: bootstrap, chosen, colorbox, fullcalendar, plupload, select2, simplepie. AngularJS 1.x is vendored in `oa_angular` (~73k lines JS, used by oa_files and oa_sitemap).

## Contrib beyond Panopoly

**Already in Backdrop core** (or replaced by it): features, strongarm, defaultconfig, features_override, features_template, variable (→ config), jquery_update, navbar/backports (→ admin_bar), date_popup_authored, views_ui, entityreference, advagg (optional, off by default).

**Exists in backdrop-contrib** (latest 1.x tag): og 2.10.2 (incl. og_ui, og_access, og_context, og_register; last commit 2026-04), og_subgroups 2.0.1-alpha, flag 3.7.4, paragraphs 2.0.0-alpha2, feeds 1.2.3, feeds_comment_processor, job_scheduler, fullcalendar 2.0.1, date_ical 3.12.2, diff 3.5.1, comment_alter, conditional_fields, inline_entity_form, references_dialog, options_element, chosen, colorbox, plupload, select2, realname, markdown, mailsystem, mimemail, node_clone, geocoder, geofield, geophp, googleanalytics, entity_token, views_load_more, devel, coder.

**Needs porting** (D7 PHP lines at pinned version):

| Project | Lines | Used by | Note |
|---|---|---|---|
| message | 5.3k | oa_messages, river, notifications | Core of OA's activity stream |
| message_notify, message_subscribe, message_digest | 3.6k | oa_notifications, oa_messages_digest | Email notifications |
| og_vocab | 2.5k (+0.6k tests) | oa_sections, oa_search | Per-space taxonomies |
| og_menu_single, og_session_context, og_variables | 1.3k | oa_core | og_variables needs variable realms → config overrides |
| panels_everywhere | 1.6k | oa_core, oa_site_layout, oa_responsive_regions | Site template; builds on our Panels port |
| panels_customerror | 0.3k | oa_core | Small |
| mailhandler, mailcomment, htmlmail | 5.9k | oa_mailhandler, oa_htmlmail | Inbound/outbound mail apps; can defer |
| fasttoggle, multiform, reference_option_limit, select2widget, trash_flag, media_colorbox, date_facets, fullcalendar_create, dhtml_menu | 9.2k | various apps | Small UI modules |
| colorizer, colors, conditional_styles, bootstrap_library | 2.5k | oa_appearance, theme | Theme helpers |
| ultimate_cron | 11.6k | oa_core | Likely replace with core cron instead of porting |

## Open Atrium's own modules (non-export PHP lines)

- **oa_core** (23 submodules, 16k code + 15k exports): spaces, sections, teams, permissions/access, river, messages, widgets, layouts, buttons, users, variables. The biggest single job; split into ~6 tasks.
- **Big apps (1–3k each):** oa_export, oa_files, oa_toolbar, oa_related, command_buttons, oa_notifications, oa_media, oa_comment, oa_worktracker, bootstrap_tour, oa_wizard, oa_clone, oa_search.
- **Medium/small apps:** oa_events (+import), oa_discussion, oa_wiki, oa_site_layout, oa_appearance, oa_contextual_tabs, oa_sitemap, oa_subspaces, oa_mailhandler, oa_tour, and ~15 apps under 300 lines (mostly exports).
- **Themes:** oa_basetheme (oa_radix; standalone Bootstrap 3, Sass + gulp, 4.3k PHP, own Panels layouts) and oa_theme (subtheme).

## Hard parts

1. **Organic Groups.** OA is built on OG: 42 `og_user_access()` calls, membership hooks, OG field access, subgroups, per-space vocabularies and variables. backdrop-contrib/og exists and is maintained, but the OG add-ons don't, and OG on Backdrop is the biggest unknown for behaviour parity.
2. **Features → config.** ~41k lines of exports (fields, OG permissions, views, panelizer defaults, message types, flags). Same pattern as Panopoly, at ~3× the volume.
3. **Message stack.** The river and notifications depend on message + message_notify + message_subscribe; none exist for Backdrop.
4. **Panels Everywhere.** OA renders its whole page chrome through it. Needs porting onto our Panels/Page Manager port, or replacing with Backdrop Layouts (a design decision).
5. **Theme.** oa_radix is a Sass/gulp Bootstrap 3 theme with Panels layouts and colorizer hooks; a full theme port, not a config tweak.
6. **AngularJS 1.x** in oa_angular/oa_files/oa_sitemap: EOL library, works but should be noted.
7. **No acceptance tests.** Need a D7 OA baseline site plus written acceptance checks (or recover OA's old Behat suite, which isn't in the 7.x-2.x profile repo).

## Rough task plan (~40 tasks)

| Wave | Tasks | Content |
|---|---|---|
| 0 Prep | 3 | D7 OA baseline in Docker, smoke/acceptance test list, vendor backdrop-contrib modules |
| 1 Contrib | 11 | message stack (2), OG add-ons (2), og_vocab (1), panels_everywhere + customerror (1), mail stack (1), small UI modules (3), theme helpers (1) |
| 2 oa_core | 7 | profile + core submodules in ~6 groups |
| 3 Apps | 15 | one per big app, small apps bundled |
| 4 Theme + integration | 4 | oa_radix, oa_theme, install/integration fixes |

Can defer to cut scope: oa_mailhandler/mailhandler, oa_export, oa_angular-based apps, oa_domains, oa_analytics, bootstrap_tour/oa_tour.
