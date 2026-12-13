# Open Atrium dependency catalog

What each Drupal 7 Open Atrium 7.x-2.652 dependency becomes on Backdrop. Analysis: [open-atrium.md](open-atrium.md); plan: [open-atrium-plan.md](open-atrium-plan.md).

## Panopoly

All Panopoly modules and their contrib come from [cellear/backdrop-panopoly](https://github.com/cellear/backdrop-panopoly), copied into `modules/panopoly/` at the commit in `PANOPOLY_COMMIT` by `scripts/sync-panopoly.sh`. OA 2.652 pins Panopoly 1.87; the port tracks 7.x-1.x head. Fix Panopoly bugs in backdrop-panopoly, then re-sync.

## Vendored from backdrop-contrib (`modules/contrib/`)

Latest 1.x release tag on 2026-12-13, copied without `.git`. "Used for" is a first guess from module names and .info files; confirm when porting. Not yet enabled by the profile unless noted; each P1–P3 task enables what its OA modules need.

| Project | Backdrop version | D7 OA had | Used for |
|---|---|---|---|
| og | 1.x-2.10.2 | 7.x-2.9 | spaces = OG groups; incl. og_ui, og_access, og_context, og_register, og_field_access (enabled by the profile) |
| og_subgroups | 1.x-2.0.1-alpha | 7.x-2.0 | subspaces, inherited membership (enabled by the profile) |
| flag | 1.x-3.7.4 | 7.x-3.9 | follow, favorites, trash (enabled by the profile) |
| paragraphs | 1.x-2.0.0-alpha2 | 7.x-1.0-rc5 | oa_related |
| feeds | 1.x-1.2.3 | 7.x-2.0-beta3 | oa_events_import |
| feeds_comment_processor | 1.x-1.0.0-beta1 | 7.x-1.0 | oa_events_import (deferred mail-in uses it too) |
| job_scheduler | 1.x-1.1.4 | 7.x-2.0-alpha3 | feeds |
| fullcalendar | 1.x-2.0.1 (library 1.6.4, see its PORTING.md) | 7.x-2.0+5-dev | oa_events calendar |
| date_repeat | 1.x-2.9.0 (incl. date_repeat_field) | date_repeat in D7 date 7.x-2.x | oa_events repeating dates (added P3 task 6) |
| date_ical | 1.x-3.12.2 | 7.x-3.9 | oa_events iCal export/import |
| diff | 1.x-3.5.1 | 7.x-3.4 | oa_diff, document revisions |
| comment_alter | 1.x-1.0.0 | 7.x-1.0-rc4+17-dev | oa_worktracker (status changes in comments) |
| conditional_fields | 1.x-3.0.2 | 7.x-3.0-alpha2+0-dev | oa_worktracker, oa_events |
| inline_entity_form | 1.x-1.9.1 | 7.x-1.6 | oa_related |
| references_dialog | 1.x-1.0.15 | 7.x-1.0-beta2 | oa_core widgets |
| options_element | 1.x-1.0.1 | 7.x-1.12 | field settings UI |
| chosen | 1.x-2.1.4 | 7.x-2.0 | select widgets |
| colorbox | 1.x-2.17.5 | 7.x-2.10 | media popups |
| plupload | 1.x-1.7.4 | 7.x-1.7 | oa_files uploads |
| select2 | 1.x-1.0.6 | — | select2widget (ported in P1 task 9, `modules/contrib/select2widget`) builds on it |
| realname | 1.x-1.0.7 | 7.x-1.3 | user display names |
| markdown | 1.x-1.6.2 | 7.x-1.1 | oa_markdown |
| mailsystem | 1.x-3.0.8 | 7.x-2.35 | mail routing |
| mimemail | 1.x-1.1.10 | 7.x-1.1 | HTML notifications |
| node_clone | 1.x-1.1.7 | — | oa_clone |
| geocoder | 1.x-1.0.2 | 7.x-1.3 | oa_events location |
| geofield | 1.x-1.1.0 | 7.x-2.3 | oa_events location |
| entity_token | 1.x-2.0.6 | — | tokens in messages |
| views_load_more | 1.x-1.0.2 | 7.x-1.5 | river paging |
| geophp | 1.x-1.x @ d400aaf (no release) | 7.x-1.7 | geofield |
| entity_ui | 1.x-1.0.2 | — | og dependency (enabled by the profile) |
| entityreference_prepopulate | 1.x-1.0.2 | — | OG test dependency only (OA itself doesn't use it) |

Not vendored on purpose: devel, coder (dev tools; oa_devel deferred), googleanalytics (oa_analytics deferred).

## Needs porting (P1)

| Project | D7 lines | Task |
|---|---|---|
| message | 5.3k | P1 message |
| message_notify, message_subscribe, message_digest | 3.6k | P1 notifications stack: ported, `modules/contrib/message_notify`, `modules/contrib/message_subscribe` (+ message_subscribe_email), `modules/contrib/message_digest` (see their PORTING.md) |
| og_menu_single, og_session_context | 0.9k | P1 OG add-ons: ported, `modules/contrib/og_menu_single`, `modules/contrib/og_session_context` (see their PORTING.md) |
| og_vocab | 2.5k | P1: ported (modules/contrib/og_vocab, see its PORTING.md) |
| og_variables | 0.4k | DONE (P1 task 4): shim module in modules/contrib/og_variables (config + {og_variables} table, D7 variable_realm_* wrappers); see its PORTING.md |
| panels_everywhere, panels_customerror | 1.9k | P1 done 2026-12-13: ported to modules/contrib (own route handler, falls back to Layout; see panels_everywhere/PORTING.md) |
| htmlmail | 1.1k | P1 (mailhandler, mailcomment deferred with mail-in) |
| fasttoggle, multiform, reference_option_limit, select2widget, trash_flag, media_colorbox, date_facets, fullcalendar_create, dhtml_menu | 9.2k | P1 small UI ×3 |
| colorizer, colors, conditional_styles, bootstrap_library | 2.5k | P1 theme helpers: **ported** (modules/contrib/*, see each PORTING.md) |

## Replaced by Backdrop core or dropped

features, strongarm, defaultconfig, features_override, features_template (→ config), variable (→ config, decision 5), jquery_update, navbar + backports (→ admin bar), admin_menu, date_popup_authored, views_ui, entity, entityreference, token, pathauto, transliteration, uuid, date, link, field_group, libraries-only projects, simpletest_clone, installprofiletest, apps, distro_update, defaultcontent, migrate/migrate_extras (Backdrop has its own upgrade path), advagg (optional), ultimate_cron (→ core cron, decision 5).

## Deferred (decision 4)

oa_mailhandler + mailhandler + mailcomment, oa_export, oa_domains, oa_analytics + google_analytics, oa_tour + bootstrap_tour, oa_devel, oa_sandbox, wysiwyg + wysiwyg_filter (Panopoly's port uses core CKEditor 5).

Last updated: 2026-12-13 by claude
