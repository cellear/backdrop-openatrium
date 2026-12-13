# Radix Layouts (Backdrop port of 7.x-3.4)

31 responsive Panels layout plugins (Bootstrap-style grid) used by Panopoly:
`radix_burr`, `radix_boxton`, `radix_phelan`, … Requires Panels.

This is the **Drupal 7 Panels plugin** version, ported from
https://www.drupal.org/project/radix_layouts 7.x-3.4. It is not the
backdrop-contrib `radix_layouts` project, which provides Backdrop Layout
module layouts. They share a machine name: don't install both.

Port changes:

- `.info`: `backdrop = 1.x`, `type = module`.
- `drupal_get_path()` → `backdrop_get_path()`.
- Templates: `$classes` is an array in Backdrop, so templates print
  `implode(' ', $classes)` when it is one.

Tests: `tests/RadixLayoutsWebTestCase.test` (every layout is discovered,
has its icon in the layout chooser, and renders every region).

Original authors: see the drupal.org project page. License: GPL-2.0+.
