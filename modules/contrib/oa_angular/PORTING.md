# oa_angular: Backdrop port notes

Source: oa_angular 7.x-2.0 (Open Atrium 7.x-2.652,
`profiles/openatrium/modules/contrib/oa_angular`). The first commit is the
unmodified D7 code. Ported as-is: AngularJS 1.3.7 (EOL) and the vendored
ng-modules, ng-treecontrol and ngDraggable scripts are unchanged.

- `.info`: `backdrop = 1.x`, `type = module`; packaging lines dropped.
- D7 variable `angular_version` → config `oa_angular.settings:angular_version`
  (default 1.3.7, the only version shipped).
- `oa_angular_add()`: `drupal_*` → `backdrop_*`. A module not found locally
  still falls back to the Google CDN, now added with `type => external`
  (Backdrop treats other paths as local files).
- Users: oa_files (treeview), oa_sitemap.
- AngularJS 1.3 runs on top of Backdrop's jQuery 3 without changes (checked in
  a browser with the Files & Folders widget; no console errors).
