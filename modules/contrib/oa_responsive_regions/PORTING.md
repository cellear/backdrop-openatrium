# oa_responsive_regions: Backdrop port notes

Source: oa_responsive_regions 7.x-1.2 (first commit is unmodified).

- `hook_page_build()` (none in Backdrop) added CSS/JS when the page had trays.
  Now `oa_responsive_regions_add_assets()` runs when a tray region, toggle or
  mobile menu pane renders.
- Panels Everywhere page lookup uses the port's
  `panels_everywhere_should_override()` + `panels_everywhere_select_handler()`
  instead of a copy of D7's page_build; returns FALSE with no site template.
- Templates: `classes_array` → `classes` (array, imploded in the tpl);
  theme hooks declare `variables`; JS `.bind()` → `.on()`.
- Tests (new): `OaResponsiveRegionsWebTestCase` 52/0 (site B), with hidden
  `oa_responsive_regions_test` (a site template with a left tray + toggles).
