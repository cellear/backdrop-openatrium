# oa_date: Backdrop port notes

Source: oa_core 7.x-2.92 (first commit is the unmodified D7 code).

| D7 | Backdrop |
|---|---|
| `hook_date_format_types()` + `hook_date_formats()` ("Relative Date", `l, F j`) | `oa_date_save_format()` in `hook_install()` writes `formats.oa_date` to `system.date` config (module `oa_date`, so the UI can't delete it). An existing pattern is kept. `hook_uninstall()` clears it. |
| dependency date_api | dropped (core keeps all formats in `system.date`) |
| `hook_views_handlers()` + `files[]` | `hook_autoload_info()` |
| `oa_date_handler_field_date` | Same class; reads the value with `get_value()`; other site formats come from `system_get_date_formats()` patterns instead of `date_format_*` variables. |

Behaviour fixes:

- D7's `render()` read `$this->options['reldate']` (left over from the reldate
  module) for non-relative formats, so picking another format in the
  "Custom formats" select rendered nothing. It now reads `oa_date`.
- `theme('views_nodate')` doesn't exist; an empty value renders `''`.

Exported views that use `date_format: oa_date` (oa_core's
open_atrium_content, trash_flag's trash bin) now get the `l, F j` pattern
instead of Backdrop's fallback to `medium`.

Tests: `OaDateTestCase` (format config, uninstall/reinstall,
`oa_date_format_date()`, Views handler swap, rendering for the three option
combinations, handler options form).
