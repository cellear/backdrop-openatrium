# fullcalendar_create: Backdrop port notes

Source: fullcalendar_create 7.x-1.0-alpha1 as shipped in Open Atrium
7.x-2.652 (no OA patches). No backdrop-contrib port existed. Open Atrium's
oa_events enables it; its calendar views set
`style_options[fullcalendar_create]` (select → new oa_event, prepopulate
`field_oa_date`).

## Changes

- `.info`: Backdrop format; declares `ctools` (modal, `%ctools_js`), which D7
  got through fullcalendar.
- The vendored Backdrop fullcalendar (1.x-2.0.1) has no CTools plugin API
  (`fullcalendar_include_api()` is a no-op) and invokes the option hooks
  directly, so the `.module` includes `includes/fullcalendar_create.fullcalendar.inc`
  itself; `hook_fullcalendar_api()` dropped.
- Add callback is a plain page callback (D7 abused a form builder that
  printed the modal). New nodes are `entity_create('node', ...)` (Backdrop
  `node_form()` needs a `Node`), `langcode` instead of `language`. Access
  callback also rejects unknown node types.
- Date prepopulation: dates from FullCalendar are ISO 8601 UTC. D7 put the UTC
  value straight into the (local time) widget, shifting it by the UTC offset;
  they are now converted to the element's timezone. Invalid dates are
  ignored; `value2` is only set when the field has an end date element.
  `DateObject` → `BackdropDateTime`.
- Options form: `#states` instead of CTools `#dependency`;
  `drupal_map_assoc` → `backdrop_map_assoc`. `options_process` also drops
  the settings when no node type is chosen.
- JS: `Drupal.*` → `Backdrop.*`.

## Tests

D7 had none. `tests/fullcalendar_create.test` (FullcalendarCreateTestCase,
147 passes): access, the non-JS add form and node creation, the AJAX modal
with start/end and start-only prepopulation in a non-UTC site timezone,
fields that were not selected, invalid dates, the option hooks, and a
FullCalendar view that attaches the plugin JS/CSS and settings only for
users who may create the node type.

Browser check (Playwright, Backdrop 1.35.2): selecting a day on a calendar
view opens the CTools modal with the date filled in; saving closes it,
reloads, and the new event shows on the calendar.

## Gaps / findings for oa_events

- FullCalendar's own library (1.5.1, vendored fullcalendar) throws
  "Cannot read properties of undefined (reading 'offsetTop')" in
  `renderEvents` on that page (jQuery 3 issue in the library, not this
  module). Events still render.
- The calendar header title is empty (`<h2>&nbsp;</h2>`) in the vendored
  fullcalendar; also not this module.

Last updated: 2026-12-13 by Claude
