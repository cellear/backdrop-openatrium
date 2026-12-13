# views_autocomplete_filters in Backdrop Panopoly

Vendored from https://github.com/backdrop-contrib/views_autocomplete_filters
at commit `6c00a1c` (1.x branch, no release tag yet). Only `PANOPOLY.md` and
`panopoly-smoke/` are ours.

## Against what Panopoly 7.x-1.x pins

Panopoly pins D7 `7.x-1.2` plus three patches. The Backdrop port is based on
later 7.x-1.x dev code, so it already has:

- #2374709 (clear autocomplete cache when dependent filters change): included.
- #2404893 (grammar correction): included (committed upstream in D7).
- #2317351 (dependent filters inside a CTools/Panels content pane, `exposed[...]`
  field names): applied 2026-12-13 to `js/views-autocomplete-filters-dependent.js`.
  Without it the "Add content item" title autocomplete found nothing: the pane
  form's form_id/form_token went to Views as exposed input, and Views then
  returned no rows (contentitem_widget.feature).

## Tests

The module has no tests (none in D7 either). Done = installs and works on
Backdrop 1.35.2, checked with `panopoly-smoke/`:

1. `scripts/dev-setup.sh` (repo root), then `php panopoly-smoke/setup-test-view.php`
2. `cd /opt/backdrop && php -S localhost:8080 -t /opt/backdrop <this dir>/panopoly-smoke/router.php`
   (router gives clean URLs under the PHP built-in server)
3. `node panopoly-smoke/pw.js`: types "App" in the exposed Title filter, expects
   suggestions "Apple pie", "Applesauce", selects one, submits, expects one result.

## Known quirk (not fixed)

The menu callback returns `backdrop_json_output()` with no
`delivery callback`, so a plain (non-AJAX) GET of
`autocomplete_filter/...` prints the JSON followed by a full HTML page. Real
autocomplete requests are XHR, which Backdrop doesn't wrap, so it works in the
browser. Fix upstream would be `'delivery callback' => 'backdrop_json_deliver'`
and returning arrays, like core `user_autocomplete()`.
