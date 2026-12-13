# panopoly_magic (Backdrop port)

Weaves together the chaos magic: live previews and usability tweaks for the
Panels IPE. Ported from Panopoly 7.x-1.x (first commit of this folder is the
unmodified D7 source; changes are marked "Backdrop port" in the code).

What it does:

- "Add content" dialog: widget previews in four modes (single, automatic,
  manual, disabled; default single).
- Pane configuration forms: live preview (automatic, manual or off), "Add"/
  "Save" buttons, settings grouped into fieldsets, extra Views pane options
  (display type, view mode, title, pager), seldom used pane styles hidden.
- Field panes on panelized entities: edit the field value in the IPE modal via
  FAPE, with live preview, saved on Finish.
- Views `panel_pane` display: "Display type override" and "View mode
  override" allow options.

## Settings

Config file `panopoly_magic.settings` (D7 used `panopoly_magic_*` variables):
`live_preview` (1 automatic, 2 manual, 0 off), `pane_add_preview`
(3 single, 1 automatic, 0 manual, 2 disabled), `pane_show_description`,
`show_panels_styles`, `strip_js_from_preview`, `preview_use_legacy_fieldset`,
`hidden_view_mode_options`, `modal_style`.

Read them with `panopoly_magic_setting($name)`. A D7-style variable
(`variable_set('panopoly_magic_live_preview', 0)` or `$conf[...]` in
settings.php) still overrides config; the Panopoly Behat steps set them that
way. Saving the settings form writes config and deletes such a variable.
`panopoly_magic_update_1000()` moves D7 variables into config.

The form is at `admin/panopoly/settings/panopoly_magic`. panopoly_admin builds
that path from `hook_apps_app_info()` as in D7; without panopoly_admin this
module registers it itself (as a hidden callback).

## Changes from D7

- `.info`: `backdrop = 1.x`; `features` dependency dropped (the D7 module only
  included an empty features file); `panels` and `views_content` listed
  explicitly (both were implied in D7).
- `hook_process_HOOK()` doesn't exist in Backdrop. Our
  `panopoly_magic_process_panels_add_content_modal()` and Panels'
  `template_process_panels_add_content_modal()` are appended to the theme
  registry's preprocess functions, in the D7 order
  (`panopoly_magic_theme_registry_alter()`; Panels' port got the same fix).
- `system/panopoly-magic` loads `core/includes/form.inc`.
- `entity_save()` → `$entity->save()`, `entity_language()` → `$entity->langcode`,
  template `$classes`/`$attributes` are arrays.
- JS: `Drupal.*` → `Backdrop.*`. The D7 Wysiwyg/TinyMCE hooks stay (inert);
  CKEditor 5 editors now trigger the live preview on `change:data`.
- D7 updates 7101–7106 removed (`hook_update_last_removed()` = 7106).

## Tests

`tests/panopoly_magic.test` (D7 had only Behat): settings/config/variable
override/settings form; add-content dialog in all four modes; pane form live
preview in all three modes; Views handler swap. Test plugins in
`tests/modules/panopoly_magic_test`. Run:
`scripts/test-site.sh test PanopolyMagicSettingsTestCase PanopolyMagicPreviewTestCase`.

Behat (2026-12-12, site A with panopoly_test enabled and the administrator
role given every permission, `PANOPOLY_BEHAT_WINDOW_SIZE=1400x1000`):

| Feature | Result | Remaining failures |
|---|---|---|
| panopoly_magic/add_content_preview | 5/5 | |
| panopoly_magic/display_type | 2/2 | |
| panopoly_magic/view_modes | 6/6 | |
| basic_ipe | 1/1 | |
| panopoly_magic/form_improvements | 1/3 | IPE bottom bar covers the "Settings"/"Style" links (click intercepted) |
| panopoly_magic/livepreview | 2/14 | "Add text/table/content list/spotlight" widgets: panopoly_widgets |
| panopoly_magic/seldom_used_panes | 0/2 | "Add text": panopoly_widgets |
| panopoly_magic/fape | 0/2 | IPE bar covers the "Settings" link (the Plain text format problem was fixed by panopoly_wysiwyg, PR 53) |
| hidden_view_mode_options | 0/4 | widgets; search view modes need panopoly_search; IPE bar click |

The "click intercepted" failures come from the Behat window: screenshots show
800x400 even with `PANOPOLY_BEHAT_WINDOW_SIZE` set (the resize hook runs once
per run, but the browser session restarts per scenario), so the fixed IPE bar
covers links. FAPE in the IPE modal was
checked by hand instead: edit body in CKEditor 5, live preview updates,
Continue, Finish, Save stores the new body.

## Known gaps

- Stylizer alters are kept but inert: the CTools port leaves out the stylizer
  module.
- Field collection handling for FPP previews is kept but unused (no
  field_collection on Backdrop).
