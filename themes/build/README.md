# Theme CSS build

The compiled CSS is committed (`oa_basetheme/assets/css/`, `oa_theme/assets/css/`),
so nothing here is needed to run the themes. To change the styling, edit the
theme's `scss/` and rebuild:

```sh
cd themes/build && npm install && cd ../..
themes/build/build-css.sh themes/oa_basetheme
themes/build/build-css.sh themes/oa_theme
```

Backdrop-specific CSS fixes that are not in the D7 Sass go in
`oa_basetheme/assets/css/backdrop.css` (plain CSS, not built).

D7 used gulp (p2-theme-core) with bower. The first committed CSS was built
2026-12-13 with Dart Sass 1.x and the pinned packages in `package.json`; it
matches the D7 release's compiled CSS rule for rule (2,837 vs 2,829 rule
blocks for oa_basetheme, 242 vs 242 for oa_theme; differences are @extend
ordering and autoprefixer's vendor prefixes, which are no longer needed).
