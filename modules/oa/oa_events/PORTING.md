# oa_events + oa_events_import: Backdrop port notes

Source: Open Atrium 7.x-2.652 apps oa_events 7.x-2.48 and oa_events_import
7.x-2.28 (first commit on both directories is the unmodified D7 code). P3
task 6. This file covers both modules; oa_events_import/ points here.

## oa_events

- **Features → config** (`config/`, made by creating everything from the D7
  exports on a Backdrop site and exporting the config): node type
  `oa_event` (D7 strongarm node options: published + new revision, no
  preview, submitted info, no menu; comments open as D7's default; drafts on
  so members get "Publish"), field bases field_oa_address / field_oa_date /
  field_oa_geo_location, the nine instances on oa_event, field groups Access
  and Location, field bundle settings for the node and the
  oa_event_notification message, views oa_event_detail, oa_event_list,
  oa_fullcalendar (calendar panes + `calendar/%/export.ics`) and
  open_atrium_event_location. D7 exports are in `legacy/`, unused.
- **Exports kept as code**: panelizer defaults (`oa_events.panelizer.inc`:
  node:oa_event:default, :featured, node:oa_section:calendar_section), the
  Event Edit page handler (`oa_events.pages_default.inc`) and the
  oa_event_notification message type (`oa_events.message_types.inc`,
  installed with `entity_plus_defaults_rebuild()`).
- **Install**: creates the "Calendar Section" section type (layout
  node:oa_section:calendar_section), sets the Panelizer variables for
  oa_event (the Panelizer port keeps them in variables) and gives space and
  group members and managers the OG permission "create oa_event content".
  D7 shipped that in `hook_apps_app_info()` (`legacy/oa_events.app.inc`) and
  the Apps module applied it; Backdrop has no Apps module.
- **Settings**: the D7 variables `oa_events_*` are keys of config
  `oa_events.settings` (`oa_events_setting()`); the OA settings form saves
  them there via `#config`.
- **Code**: `DateObject` → `BackdropDateTime`; Backdrop's core Date has no
  date_all_day module, so `oa_events_date_is_all_day()` replaces
  `date_all_day_field()` and the label is `t('(All day)')`. Cron passed an
  undefined `$start_date` to `oa_events_send_reminders()` (D7 bug); it now
  passes the current time.
- **Dependencies**: date_repeat + date_repeat_field (backdrop-contrib
  1.x-2.9.0, vendored by this task: the date field repeats, as in D7),
  date_ical, fullcalendar (+ colors/legend/options), fullcalendar_create,
  geophp/geofield/geofield_map/geocoder. Dropped: features, strongarm,
  entity, date_all_day, date_views (in core Date), paragraphs (oa_related's
  job; it fatals during profile install) and oa_layouts.
- **Waits on other P3 apps**: the oa_event_detail view has a relationship to
  the `subscribe_section_content` flag (oa_notifications, task 7): until
  that flag exists, event pages show a Views error message about it. Its
  `field_oa_related` field (oa_related, task 13) is a broken handler until
  then, and `field_oa_media` uses oa_media's formatter (task 5).
- Geocoding the Location with Google needs an API key (none in the cloud);
  geocoder logs the failed request, as on D7.

## oa_events_import

- Node type `oa_ical_importer`, its instances (body, field_basic_file_file,
  oa_section_ref, og_group_ref), the Access field group, view
  open_atrium_ical_importers and the Feeds importer `ical_importer`
  (`feeds.feeds_importer.ical_importer`) are config. og_menu_single and diff
  per-type strongarm are node type settings. The "iCal Imports" page
  (`group/node/%/admin/ical`) stays a Page Manager export.
- Its access uses D7 OG's CTools access plugin `og_perm`, which Backdrop OG
  doesn't have (it has Layout access plugins): copied into
  `plugins/access/og_perm.inc` with module-prefixed function names.
- D7 implemented `hook_og_ui_get_group_admin()` as
  `oa_events_og_ui_get_group_admin()` (wrong module prefix); renamed.
- The node form alter merged into an unset `$form['#validate']` (fatal on
  PHP 8).

## Fixes outside these modules

- **FullCalendar library 1.5.1 → 1.6.4** (modules/contrib/fullcalendar,
  see its PORTING.md): fixes the `offsetTop` error in renderEvents (no events
  drawn) and the empty header title. 1.6.4 is what D7 Open Atrium's make file
  shipped.
- oa_sections `oa_sections_query_entityreference_alter()` read the protected
  `$query->alterMetaData`; every form with an oa_section_ref widget fataled
  (403 on node/add/oa-event). Now uses `getMetaData()`.
- oa_core `oa_core_node_access()`: for an unsaved node, 'update' is also
  allowed to its author when they may *create* the type in the space, so
  members (who only get "create", as in D7) see save_draft's "Publish".
- feeds `hook_requirements('install')` loaded importers from config, which
  broke the profile install; it now returns early at install time.
- date_ical's bundled iCalcreator and ParserVcalendar get
  `#[\AllowDynamicProperties]` (PHP 8.2 deprecations on every import).

## Tests

- `oa_eventsWeb` covers events.feature's three scenarios with the same
  steps and expectations (create with date/time/location; the calendar
  section lists the event and "Upcoming Events"; iCal export).
- `oa_events_importWeb`: importing an .ics file into a space/section
  (single and repeating events, re-import doesn't duplicate) and the iCal
  Imports page.
- Checked in Chromium: month/week/day views and navigation, drag to move an
  event (saves the date), fullcalendar_create's click-to-add modal, no JS
  errors.
