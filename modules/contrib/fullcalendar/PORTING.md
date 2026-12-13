# fullcalendar: changes in this repo

Vendored from backdrop-contrib fullcalendar 1.x-2.0.1 (see
DOC/dependency-catalog.md).

- 2026-12-13 (Open Atrium P3 task 6, oa_events): the bundled FullCalendar
  jQuery library is **1.6.4** instead of 1.5.1. With Backdrop's jQuery 3,
  1.5.1 threw `Cannot read properties of undefined (reading 'offsetTop')` in
  renderEvents (no events drawn) and left the header title empty. 1.6.4 is the
  version Drupal 7 Open Atrium's make file shipped and is within this
  module's supported 1.x range. `library/` now holds the 1.6.4 distribution
  files (fullcalendar.js/.min.js/.css/.print.css, gcal.js, changelog,
  license) instead of the 1.5.1 source tree; `hook_library_info()` says
  1.6.4.
- Local patch to 1.6.4 (both fullcalendar.js and fullcalendar.min.js):
  `lazySegBind()` reads `e._fci` where `e` is undefined when the mouseover
  fires on the event container itself (after dragging an event); guarded with
  `if (e && ...)`.
