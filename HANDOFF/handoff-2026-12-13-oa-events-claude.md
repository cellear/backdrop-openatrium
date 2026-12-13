# Handoff 2026-12-13: Open Atrium events (P3 task 6)

## Outcome

oa_events 7.x-2.48 and oa_events_import 7.x-2.28 ported to `modules/oa/`
and added to `openatrium.info` with their contrib (date_repeat,
date_repeat_field, date_ical, fullcalendar_colors/legend/options,
geophp, geofield, geofield_map, geocoder, job_scheduler, feeds). Notes:
`modules/oa/oa_events/PORTING.md`.

| Test class | Result |
|---|---|
| oa_eventsWeb (events.feature, 3 scenarios) | 90 passes, 0 fails |
| oa_events_importWeb (new) | 35 passes, 0 fails |

`scripts/test-site.sh setup` installs the profile; the oa_* classes on main
and the touched contrib classes were re-run (see the PR).

## Worth knowing

- FullCalendar library is now 1.6.4 (fixes the offsetTop error / empty
  title from the small-UI-C handoff); checked in Chromium.
- Shared fixes other P3 apps will hit: oa_sections entityreference query
  alter (protected alterMetaData: every oa_section_ref widget fataled),
  oa_core node_access lets a member who can create a type see "Publish",
  feeds hook_requirements at install.
- Apps' OG permissions from D7 `*.app.inc` (`og permissions`) must be
  granted in hook_install (no Apps module). Other P3 apps have the same.
- Event pages show a Views error about the `subscribe_section_content` flag
  until oa_notifications (task 7) provides it; `field_oa_related` waits on
  oa_related (task 13), the media formatter on oa_media (task 5).

## Files

modules/oa/oa_events/, modules/oa/oa_events_import/,
modules/contrib/date_repeat/ (new), modules/contrib/fullcalendar/library
+ PORTING.md, modules/contrib/feeds/feeds.install,
modules/contrib/date_ical/libraries, oa_sections.module,
oa_core/includes/oa_core.access.inc, openatrium.info,
DOC/dependency-catalog.md, LEARNINGS/porting.md.
