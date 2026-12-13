# Porting learnings

See also backdrop-panopoly's LEARNINGS/porting.md; everything there applies.

- 2026-12-13: On Backdrop `node_object_prepare()` requires a `Node` object;
  create it with `entity_create('node', $values)` first (D7 code passes a
  stdClass).
- 2026-12-13: Running the Backdrop test sites next to the D7 baseline: the
  baseline's MariaDB container listens on 3306 (host network), so start the
  local mysqld with `mysqld_safe --port=3307` (socket clients are unaffected)
  and use `PORT_A=8090 PORT_B=8091 scripts/test-site.sh ...`.
- 2026-12-13 (htmlmail): Backdrop's vendored Mail System returns
  `mailsystem_get_classes()` as `array('labels' => ..., 'descriptions' => ...)`,
  not D7's flat class list; it also skips `*Delegate*` classes. To capture a
  formatted mail in a SimpleTest, `mailsystem_set(array($id => array('format'
  => 'MyMailSystem', 'mail' => 'TestingMailSystem')))` and read
  `backdropGetMails()`.
- 2026-12-13 (htmlmail): `realpath(NULL)` (common in D7 templates) is a PHP 8.1
  deprecation that SimpleTest reports as an exception; use `realpath('.')`.
  Backdrop's standard profile doesn't enable Bartik: `theme_enable()` it in a
  test that needs a second theme.
- 2026-12-13: Backdrop vocabularies are config with no numeric ID. D7 modules
  that store or key by `vid` (og_vocab) should use the machine name; terms
  carry it in `$term->vocabulary`, and `TaxonomyVocabulary` isn't an entity,
  so use `hook_taxonomy_vocabulary_delete()`, not `hook_entity_delete()`.
- 2026-12-13: Backdrop's taxonomy admin pages and forms check site-wide
  permissions (`edit terms in X`, `administer taxonomy`) inside the page code,
  so changing a menu item's access callback isn't enough for group admins.
  og_vocab wraps the page callback and adds the permissions to
  `backdrop_static('user_access')` for that request.
- 2026-12-13: `og_context('node', $node)` doesn't set the context a later
  `og_context()` returns: OG (D7 2.x and Backdrop) caches it per group ID.
  In tests, set context with a `hook_og_context_negotiation_info()` provider
  enabled by `og_context_negotiation_set()`.
- 2026-12-13: Backdrop's test runner runs as user 1 in the test process (like
  D7), so `og_user_access()`/`user_access()` calls made directly in a test
  method pass for any permission unless you swap `$GLOBALS['user']`.
- 2026-12-13: Backdrop's `_menu_parents_recurse()` ignores the `$indent`
  passed for deeper levels (always appends `· `); D7 code that passes its own
  indent and checks option titles needs a local copy (og_menu_single did).
- 2026-12-13: Backdrop saves extra node type form values only if the key
  exists in `$type->settings`: declare them in `hook_node_type_load()` (default
  NULL works) instead of D7's `variable_set($key . '_' . $type)`.
- 2026-12-13: OG group admin overview is `node/<nid>/group`, not
  `group/node/<nid>/admin` (that prefix is only for sub-pages).
- 2026-12-13: PHP 8: D7 `$x = FALSE; $x['a'][] = ...` raises "Automatic
  conversion of false to array is deprecated", which SimpleTest reports as an
  exception. Build the array explicitly.
- 2026-12-13 (theme port): Backdrop SimpleTest only discovers `*.tests.info`
  in module directories, so theme tests live in a hidden test module
  (`modules/oa/oa_themes_test`). CTools' `_ctools_list_themes()` caches the
  enabled themes in a plain `static`, so a test that enables themes in setUp()
  can't see their Panels plugin dirs via `ctools_plugin_get_directories()`.
- 2026-12-13 (theme port): D7 themes' gulp-sass-glob imports
  (`@import "dir/**/*";`) need expanding before Dart Sass;
  `themes/build/build-css.sh` does it. Bootstrap 3 CSS clashes with Backdrop's
  admin bar (`a.alert` badge, `ul` margins, Radix hover-dropdown JS on its
  `.dropdown` lists): fixed in oa_basetheme's backdrop.css / radix.script.js.
- 2026-12-13 (theme port): with Bartik's replacement, `user/login` renders in
  the admin theme (Seven) on the openatrium profile, so front-end theme tests
  must use another page.
- 2026-12-13 (theme helpers): Backdrop 1.27+ no longer renders IE
  conditional comments: `backdrop_add_css()` ignores `browsers` and drops
  IE-only items. conditional_styles renders them itself from a `#post_render`
  on the `styles` element.
- 2026-12-13 (theme helpers): D7 modules that add CSS in
  `hook_preprocess_html()` must use `hook_preprocess_page()` on Backdrop
  (no html.tpl.php; page.tpl.php calls `backdrop_get_css()` at render time).
- 2026-12-13 (theme helpers): D7 color math (`_color_unpack`/`_pack` copies)
  throws PHP 8 deprecations: `hexdec('#fff')` (strip the `#`) and implicit
  float→int in `<<` (round first; D7's truncation was also off by one).
- 2026-12-13 (theme helpers): a module that defines hook implementations on
  behalf of other modules (D7 colors' `node_colors_info()` in an include)
  should load those files unconditionally from its .module: checking
  `module_exists()` at load time fails when it is enabled in the same
  `module_enable()` call as the other module, and the menu is built without
  them.
- 2026-12-13 (theme helpers): in SimpleTests, values the child site saved
  aren't visible through the test runner's statics: reset `colorizer_load`-style
  `backdrop_static()` caches and reload config (`backdrop_static_reset('config')`)
  before asserting.
- 2026-12-13 (small UI C): Backdrop's `node_access('create', $type)` also
  needs 'access content'; the `testing` profile doesn't grant it, so test
  users need it explicitly or every create check is FALSE.
- 2026-12-13 (small UI C): menu links saved in code with `customized` 0 to a
  path that has no default menu item (e.g. `filter/tips`, any node path) are
  deleted by the next `menu_rebuild()` / cache flush. Save them with
  `'customized' => 1` (the menu UI does). Matters for og_menu_single/oa_wiki.
- 2026-12-13 (small UI C): fields created in a test's setUp() after Views is
  enabled are missing from Views data until `views_invalidate_cache()` plus
  `backdrop_static_reset()`; a view using them silently drops the handler.
- 2026-12-13 (small UI C): the vendored search_api_facetapi (1.x-1.29.5)
  keys active searches by `facet@searcher` and facet results by facet name,
  not by facet name / field as in D7 1.x: D7 query type plugins built
  against older search_api_facetapi find no results until adapted.
- 2026-12-13 (small UI C): `drupal_sort_weight` exists only in Backdrop's
  D7 compatibility layer and isn't a valid `uasort()` callback name there;
  use `backdrop_sort($array, array('weight' => SORT_NUMERIC))`.
- 2026-12-13 (small UI C): Backdrop core menus only put `class="menu"` on the
  top-level `<ul>`; D7 JS selecting nested `ul.menu` must use descendant
  selectors (`ul.menu li ...`).
- 2026-12-13: A page callback that prints output and returns NULL (D7's way
  to skip page rendering, e.g. JSON autocomplete callbacks) gets a full HTML
  page appended on Backdrop. Call `backdrop_exit()` after printing, or use a
  JSON delivery callback (select2widget).
- 2026-12-13: Backdrop Flag no longer invokes the Flag 2.x `hook_flag($action, ...)`;
  use `hook_flag_flag()` / `hook_flag_unflag()`. `hook_flag_unflag()` runs
  *before* the flagging row is deleted, so `is_flagged()` is still TRUE there
  (trash_flag works around it when rebuilding node grants).
- 2026-12-13: The vendored backdrop-contrib `select2` module turns every
  select and autocomplete textfield into Select2 by default. Elements that set
  up Select2 themselves need class `no-select2`.
- 2026-12-13: Field API fills in default widget/formatter settings only at the
  top level: an instance that sets part of a nested settings array loses the
  other nested defaults. Merge them in code.
- 2026-12-13: jQuery 3 `.data('fooBar')` reads `data-foo-bar`, not
  `data-fooBar` (which HTML lowercases). D7 code with camelCase data
  attributes needs `.attr('data-fooBar')`.
- 2026-12-13: Converting a D7 `hook_views_default_views()` export: run the
  export's PHP (`$view = new view(); ...`) on a Backdrop site with the module
  enabled, `$view->save()`, dump `config('views.view.NAME')->get()` to JSON,
  then add `_config_name`, `module`, `storage: 4`, `core: 0` and ship it in
  the module's `config/` (trash_flag).
- 2026-12-13: Backdrop runs `hook_entity_delete()` after the entity's rows
  are deleted (D7 ran it before), so the deleted entity can't be loaded from
  the hook. D7 code that counts "still loadable references" there is off by
  one (found porting message's delete-on-reference cleanup).
- 2026-12-13: `scripts/php-router.php` used to overwrite `?q=` on `/`, so
  Backdrop's machine-name JS (`/?q=system/transliterate/...`) got the front
  page and machine names failed validation ("cannot be longer than 64
  characters"). Fixed; backdrop-panopoly's router has the same bug.
- 2026-12-13: D7 Entity API exportables port cleanly to Entity Plus's
  `EntityPlusControllerExportable`: `hook_default_<type>()` still works and
  defaults are created on module enable. In a module's own `hook_install()`
  call `entity_plus_defaults_rebuild(array('<type>'))` first if you need its
  default entities (e.g. as bundles for field instances).
- 2026-12-13: Converting a D7 views_default export to Backdrop config: include
  the .inc on a bootstrapped Backdrop site, `unset($view->core,
  $view->api_version, $view->disabled)`, set `$view->module`, `$view->save()`,
  and export `config('views.view.<name>')->get()` to the module's config/.
- 2026-12-13: SimpleTest setUp() on Backdrop runs cron once after installing
  (`backdrop_cron_run()`, as install.php does). Modules that record a
  "last run" time in cron (message_digest) look as if they already ran;
  reset that state in the test before calling the cron hook.
- 2026-12-13: Backdrop's test reporter strips HTML from assertion messages,
  so `<p>text</p>` shows as `text`. Rendered output from the `plain_text`
  format is wrapped in `<p>`; compare with `strip_tags()`.
- 2026-12-13: Backdrop's flag has no `fid`: `{flagging}` and `{flag_counts}`
  key on `flag_name`, flags are config, `import_roles`/`show_on_page` in
  default flags are ignored (use permissions and `show_in_links`).
- 2026-12-13: PHP 8.2+ flags `$this->foo = ...` in test setUp() as a
  deprecated dynamic property (counted as a test exception); declare the
  properties on the test class.
- 2026-12-13: Backdrop's `_field_write_instance()` keeps only the top-level
  instance keys in `field_defaults_instance()`. D7 modules that add their own
  top-level instance keys (reference_option_limit's `options_limit*`) lose them
  silently on save; store them in `$instance['settings']` instead.
- 2026-12-13: D7 `node_type_form_submit()` saved every extra form value as a
  `{key}_{type}` variable; Backdrop's only saves keys already in
  `$type->settings`. Modules that add fields to the node type form (fasttoggle)
  need their own submit handler.
- 2026-12-13: Modules with runtime-built variable names (fasttoggle) port
  easily by keeping the D7 names as keys of one config file behind a tiny
  get/set/del helper; `system_settings_form()` with `#config` then saves them.
- 2026-12-13: In a SimpleTest, Views data from modules enabled in `setUp()` is
  missing in the test runner process until `module_implements_reset();
  views_include_handlers(TRUE); views_invalidate_cache();`. A Views handler
  that calls helpers in its module's `.views.inc` must include that file
  itself: Backdrop loads it only while building Views data.
- 2026-12-13: `ajax_render()` prepends a `settings` command, so check AJAX
  responses by searching the commands, not `$commands[0]`.
- 2026-12-13: The full `scripts/test-site.sh test` run on this repo includes
  vendored projects whose tests already fail (comment_alter, conditional_fields,
  feeds, entityreference_prepopulate); pass class names to run what you touch.
- 2026-12-13: Name API functions so they can't be read as hooks: a shim's
  `og_variables_enable(array $names)` was called by Backdrop as
  hook_enable() at module install and fataled ("Too few arguments"). Same
  risk for `_disable`, `_install`, `_info`, `_init`, `_load` suffixes.
- 2026-12-13: Per-context config overrides (replacement for D7 variable
  realms): write values into the global `$config[$file][$key]` array (the
  settings.php override mechanism) and `backdrop_static_reset('config')`;
  `config_get()` then returns them, `Config::getOriginal()` still gives the
  stored value, and `Config::set()` ignores writes equal to the override.
  See modules/contrib/og_variables.
- 2026-12-13: Backdrop's equivalent of D7's `hook_page_build()` page override is the menu route handler (`system.core:menu_route_handler`, set to `layout_route_handler` by Layout). Panels Everywhere installs its own handler that falls back to Layout's; to hand Layout content you already built, swap the router item's page callback and `menu_set_item(NULL, $item)` (Layout's main-content block calls the page callback itself). See modules/contrib/panels_everywhere/PORTING.md.
- 2026-12-13: Backdrop's standard profile front page `home` is a Layout page (`layout_page_callback`), not D7's `node` listing; tests that check the front page need `site_frontpage` = `node`. The default theme is Basis, not Bartik.
- 2026-12-13: `module_exists('block')` is TRUE on Backdrop (Custom blocks) but there's no `{block}` table; CTools' block pane queried it (fixed in backdrop-panopoly PR 68).
- 2026-12-13: Field instances installed from config JSON don't fire
  `hook_field_create_instance()`; modules relying on it (OG roles,
  og_user_node) need an explicit call in hook_install (oa_core does
  `og_field_create_instance()`).
- 2026-12-13: The vendored paragraphs module queries the DB in
  `hook_requirements('install')`, which fatals during profile install; it is
  not in the openatrium profile until oa_related (P3) deals with it.
  (Fixed in P3 task 13: the check now skips the `install` phase; see
  modules/contrib/paragraphs/PORTING.md.)
- 2026-12-13: scripts/test-site.sh routes a class to site A only if the
  class's own file contains `profile = 'openatrium'`; a shared base class
  isn't enough.
- 2026-12-13: Profiles enabling node access modules (og_access) need
  `node_access_rebuild()` at the end of install, or private group content is
  visible to everyone.
- 2026-12-13: Backdrop 1.35's Views node access filter
  (`views_handler_filter_node_access`) leaves `gid`/`realm` unqualified. In a
  view that also joins `og_membership` (also has `gid`) the SQL is ambiguous;
  Views swallows the error and the view is empty for every user without
  "administer nodes", while uid 1 sees everything. oa_core swaps in
  `oa_core_views_handler_filter_node_access`. Check views as a plain user.
- 2026-12-13: The openatrium profile lacked `comment` (fasttoggle_comment
  needs it). install.sh resolved it, SimpleTest didn't, so test sites ran
  without comment: no Comment class in tests and Panelizer "view modes"
  warnings in every web test. Diff `module_list()` of an installed site with
  the profile's dependencies[] to find such gaps.
- 2026-12-13: D7 `drupal_mail()`'s 6th argument was `$from`; Backdrop
  `backdrop_mail()`'s is `$reply` (Reply-To). Ported callers that passed a
  From address must set it in `hook_mail_alter()` instead (OaEmail).
- 2026-12-13: Creating message types runs
  `message_notify_field_attach_create_bundle()`, which overwrites the
  bundle's display settings (`field.bundle.message.*`) installed from
  config. Modules shipping those settings must re-save them in hook_install()
  after creating the types (oa_messages).
- 2026-12-13: Message entities are only viewable with "create messages";
  Views' "Rendered entity" field checks entity access, so a message view
  shows empty rows without it (OA granted it via oa_permissions).
- 2026-12-13: `system_settings_form()` without `$form['#config']` saves
  nothing on Backdrop (only a "deprecated" watchdog entry and, without the
  Drupal compatibility layer, an error message). Set `#config` on the form,
  or per element for other config files.
- 2026-12-13: SimpleTest: config written by a web request isn't seen by the
  test process until `backdrop_static_reset('config')`.
- 2026-12-13 (oa_users): Backdrop field tokens use the field machine name
  with underscores (`[user:field_user_display_name]`), not D7's hyphens.
- 2026-12-13 (oa_users): Backdrop has no user edit categories
  (`hook_user_categories()`); merge D7 category forms into user_profile_form.
  Its account e-mail label is "Email address" (D7: "E-mail address").
- 2026-12-13 (oa_users): In a SimpleTest, realname keeps a static cache in
  the test process: `backdrop_static_reset('realname_load_multiple')` before
  checking `user_format_name()` after a form save in the child site.
- 2026-12-13 (oa_panopoly_users): Backdrop's `system.core:user_login_appearance`
  "simplified" wraps a Page Manager login panel in Backdrop's own bare box;
  set it to `default` to get D7's themed login page.
- 2026-12-13: Panels styles missing from Page Manager *pages* (not handlers)
  aren't seen by `hook_default_page_manager_handlers_alter()`; use
  `hook_default_page_manager_pages_alter()` (oa_core does both).
- 2026-12-13 (D7 baseline): Docker Hub can answer 429 for `mariadb:10.6`;
  `docker pull mirror.gcr.io/library/mariadb:10.6` and tag it.
- 2026-12-13: Vendored backdrop-contrib test suites are often stale against
  their own Backdrop port. Usual causes: content types created in tests have
  comments disabled/closed (`settings` comment_enabled / comment_default) and
  field labels hidden by default; no hook_node_info() (ship
  `config/node.type.*.json` in the test module); `TaxonomyVocabulary` objects;
  no field instance IDs; node IDs don't start at 1 on test sites; Field UI
  pages need `administer fields`; unlimited file widgets use `files[..][]`.
- 2026-12-13: `og_context('node', $node)` caches the context under that
  group's ID, so a later bare `og_context()` doesn't see it (D7 OG 2.x too).
  To force a context in tests, add an OG context provider and enable it with
  `og_context_negotiation_set()`.
- 2026-12-13: Panopoly's profile-specific SimpleTests run in this repo under
  the testing profile; PanopolyThemeWebTestCase now detects the missing
  panopoly profile and enables what the profile would (backdrop-panopoly
  PR 70). Other Panopoly classes that set `$profile = 'panopoly'` pass only
  because their setUp() enables what they need.
- 2026-12-13: Running backdrop-panopoly's test-site.sh next to this repo's
  sites: its DB names (backdrop, bdtest) are hard-coded, so a copy with other
  DB names plus SITE_A/SITE_B/PORT_A/PORT_B overrides is needed.
- 2026-12-13: Backdrop OG defaults `og.settings:og_group_manager_full_access`
  to TRUE; Open Atrium sets it FALSE (oa_permissions strongarm). With TRUE a
  space's author passes every OG permission check regardless of roles.
- 2026-12-13: A Features permission export ports cleanly as "apply each
  exported permission once, the first time it exists" from hook_install() and
  hook_modules_enabled() (oa_permissions): it handles permissions of modules
  ported later without dependency cycles.
- 2026-12-13: Backdrop 1.35 core already contains the D7 node access LEFT
  JOIN fix (d.o 3176634) that Open Atrium patched into D7 core.
- 2026-12-13: Creating a space by API needs `group_group = 1` as well as
  `group_access`; without it og_access writes no grants and a "private"
  space is public.
- 2026-12-13: Vendored backdrop-contrib diff 1.x-3.5.1: "plain"/marked-down
  diff states never work (`diff_extract_state()` returns '' not NULL, so
  `diff_markdown_state()` skips them; upstream issue #44, patched here), and
  `raw_plain` is no longer in `diff_available_states()`, so
  `diff_diffs_show(..., 'raw_plain')` silently renders `raw`. Use
  `_diff_body_rows($old, $new, 'raw_plain')` directly.
- 2026-12-13: D7 `hook_date_format_types()`/`hook_date_formats()` have no
  Backdrop hook: save the format with `system_date_format_save()` in
  hook_install (set `module` so the UI can't delete it) and clear
  `formats.<name>` from system.date on uninstall.
- 2026-12-13: Backdrop's filter_html always strips `style`, and CKEditor 5's
  GHS follows it, so D7 wysiwyg_filter style whitelists can't be ported as
  config. For list styles use CKEditor's ListProperties with
  `styles: {useAttribute: true}` (stores `<ol type="a">`) via
  hook_ckeditor5_config_alter().
- 2026-12-13 (oa_sections): Backdrop's `node_access_acquire_grants()` ignores
  grant `priority` (D7 kept only the highest-priority grants). Modules that
  relied on a priority-1 grant to override og_access need a
  `hook_node_access_records_alter()` that drops lower-priority grants, run
  last via `hook_module_implements_alter()` (og_subgroups' alter adds
  og_access grants). oa_core does this.
- 2026-12-13 (oa_teams): Field instances for OG audience fields installed
  from config leave Entity Plus's property info cache stale; the first save
  of that bundle fails with "Unknown data property
  og_group_ref__og_membership". Call `entity_property_info_cache_clear()` in
  the module's hook_install().
- 2026-12-13 (oa_sections): Backdrop's save_draft shows "Publish" only if
  `node_access('update')` passes for the node being created, and only on
  types with `settings.draft_enabled` (its install sets that just for types
  that exist then). OG can't see an unsaved node's groups; oa_core's
  hook_node_access() checks its audience field instead. Behat features that
  "press Publish" depend on both.
- 2026-12-13 (oa_teams): A form that keeps a node from a Panels context and
  `node_save()`s it may drop the node's og_group_ref (the team left its
  space). Reload with `node_load($nid, NULL, TRUE)` before saving.
- 2026-12-13 (oa_site_layout): Backdrop's `menu_local_tabs()` and
  `menu_local_actions()` return themed HTML, not render arrays. Code that
  alters tabs/actions must start from `menu_local_tasks()` (`tabs`/`actions`
  `['output']`).
- 2026-12-13 (oa_widgets): `system_settings_form()` saves nothing without
  `$form['#config']`; D7 settings forms ported to config need it.
- 2026-12-13 (oa_widgets): spaces created in code need `group_group = 1`,
  or og_access writes no grants and private spaces look public.
- 2026-12-13 (command_buttons): entities a module creates on enable should be
  created in `hook_modules_enabled()` for all existing types (config-installed
  node types may not reach `hook_node_type_insert()`), and idempotently.
- 2026-12-13 (command_buttons): core link instances need
  `settings.attributes.configurable_class` or link.module warns on every form.
- 2026-12-13 (oa_toolbar): Backdrop's `menu_get_item('user/1/bookmarks')`
  falls back to the ancestor router item (user/%), so D7 code that builds
  links from configured paths with `drupal_valid_path()` + `menu_get_item()`
  lists pages of missing apps under the ancestor's title. Check
  `$item['href'] == $path`.
- 2026-12-13 (oa_toolbar): oa_responsive_regions renders each tray twice
  (desktop and hidden mobile copy), so ids like `#contextual-tabs` appear
  twice; tests should not assert a count of 1.
- 2026-12-13 (oa_contextual_tabs): `og_ui_get_group_admin()` checks
  `ctype_digit($etid)`, which is FALSE for integers on PHP 8.1+; pass the id
  as a string.
- 2026-12-13 (oa_toolbar): D7 `theme_get_setting('logo')` is NULL on
  Backdrop; use `backdrop_get_logo()` (URL) / `backdrop_get_logo_info()`.
- 2026-12-13 (oa_toolbar): panes that cache their output by context only
  (oa_buttons' add_space_content) collide when the same pane type appears
  twice on a page with different settings (toolbar mini panels): include the
  settings in the cache key.
- 2026-12-13 (oa_toolbar): CTools role access rules in D7 exports use
  numeric rids (2 = authenticated); Backdrop's ported role plugin compares
  role machine names, so change them to `authenticated`.
- 2026-12-13 (oa_worktracker): OG loads group content *during*
  `field_attach_insert()` (og_check_field_cardinality() on the
  cardinality-1 og_group_ref), so Backdrop's persistent node cache stores
  the node without the fields inserted after og_group_ref; the next request
  shows a Task with no status/priority. oa_core now resets the node cache in
  hook_node_insert() for all group content.
- 2026-12-13 (oa_worktracker): `$query->alterMetaData` is protected on
  Backdrop (use `getMetaData()`), and `$query->condition('1', '0')` is quoted
  as a column `1`; use `$query->where('1 = 0')`. Both were in oa_sections'
  entityreference query alter.
- 2026-12-13 (oa_worktracker): options_element is Backdrop core since 1.12
  (`options` module, `#type => 'options'`); the vendored contrib copy fatals
  ("Cannot redeclare form_options_expand()"). Depend on `options`.
- 2026-12-13 (oa_worktracker): node types installed from config don't create
  comment's `comment_body` field base, so a shipped
  `field.instance.comment.comment_node_X.comment_body` is ignored. Call
  `_comment_body_field_create()` in hook_install() if the field is missing.
- 2026-12-13 (oa_worktracker): D7 Entity API's "Rendered entity" CTools pane
  (`entity_view`) has no Backdrop home; oa_worktracker carries a port
  (`plugins/content_types/entity_view.inc`, core `entity_view()`).
- 2026-12-13 (oa_worktracker): `variable_get_value()` (og_variables shim) only
  sees an OG context applied in hook_init(); node/add pages have none. Read
  per-space values with `og_variables_get($name, NULL, oa_core_get_space_context())`.
- 2026-12-13 (oa_worktracker): list fields with an `allowed_values_function`
  are cached per field for the request by `list_allowed_values()`; per-space
  values need the callback to set `$cacheable = FALSE`.
- 2026-12-13 (oa_archive): a saved flag config wins over
  `hook_flag_default_flags_alter()`, so a module that changes another
  module's default flag (D7 Features Override) must also rewrite
  `flag.flag.<name>` in its hook_install(). Same for config views: D7
  `hook_views_default_views_alter()` becomes a config rewrite.
- 2026-12-13 (oa_archive): `batch_set()` from a flag hook only runs when the
  flag came from a form (the confirm link type). Flagging from code or a
  toggle link leaves the batch unprocessed (D7 too); do the work directly
  there.
- 2026-12-13 (oa_related): Backdrop paragraphs render with their own
  `paragraphs_item` theme hook, not Entity API's `entity`: D7
  `hook_preprocess_entity()` for paragraphs becomes
  `hook_preprocess_paragraphs_item()`, and templates print
  `implode(' ', $classes_array)` and `backdrop_attributes($attributes)`.
- 2026-12-13 (oa_related): Features Template (field instances per content
  type) ports as a sync function that creates/deletes instances from the
  same template, run on install, `hook_modules_enabled()`,
  `hook_node_type_insert()` and the settings submit.
- 2026-12-13 (oa_related): `backdropPostAJAX()` with an array trigger finds
  the button by its HTML `value`; pass the button name alone when a theme
  changed the value (oa_related shows icons). Wrap it in
  `libxml_use_internal_errors(TRUE)` when the response has HTML5 tags
  (paragraphs' `<details>`, `<svg>`), or DOMDocument warnings count as test
  exceptions.
- 2026-12-13: `menu_get_item()` returns FALSE on 404 pages; OG context
  providers that read `$item['path']` (oa_core's URL provider,
  og_session_context) warned there. Guard with `empty($item['path'])`.
- 2026-12-13: `oa_core_get_groups_by_parent(..., $subspaces = TRUE)`
  includes the parent nid itself in its result (D7 too).
- 2026-12-13 (oa_comment): Backdrop's `comment_form()` always takes a Comment
  entity argument; D7 code that passes NULL and sets `$form_state['comment']`
  (CTools modal reply callbacks) must build one with
  `entity_create('comment', array('nid' => ..., 'pid' => ..., 'node_type' => 'comment_node_TYPE'))`.
  `vancode2int()` is `comment_alphadecimal_to_int()`; the `comment_TYPE` and
  `comment_default_mode_TYPE` variables are node type settings
  (`comment_enabled` + `comment_default`, `comment_mode`).
- 2026-12-13 (oa_comment): Nodes saved with `entity_create()` + `save()`
  outside a form get no `comment` value (`comment_node_prepare()` only runs
  for forms), so comments are hidden. Set `'comment' => COMMENT_NODE_OPEN`
  explicitly in scripts and tests.
- 2026-12-13 (oa_comment): D7 Open Atrium gave authenticated users the comment
  permissions only through oa_worktracker's permission export; on Backdrop
  oa_comment and oa_discussion grant them on install.
- 2026-12-13 (oa_comment): A `hook_oa_settings_form()` value that belongs
  somewhere else (node type settings) still gets saved to oa_core.settings by
  `system_settings_form_submit()`. Save it in the module's submit handler and
  `unset($form_state['values'][...])` there: child submit handlers run first.
- 2026-12-13 (oa_files): Backdrop's `file_icon_url()` / `file_icon_path()`
  require a `File` entity; D7 code passing a DB row needs
  `entity_create('file', array('filemime' => ..., 'uri' => ...))`.
- 2026-12-13 (oa_files): A SimpleTest following a URL built with `url()`
  (base path + `?query`) must split it before `backdropGet()`: pass
  `backdrop_parse_url()`'s path and `query` separately, or the query is
  encoded into the path.
- 2026-12-13 (oa_files): Section layouts come from the section form's JS.
  To give an API-created section its type's layout, set
  `$node->panelizer['page_manager']` to
  `panelizer_entity_plugin_get_handler('node')->get_default_panelizer_object('oa_section.page_manager', $name)`
  with `did = NULL`, then `node_save()`.
- 2026-12-13 (oa_notifications): Backdrop's `SelectQuery::$alterMetaData` is
  protected (public in D7). `hook_query_TAG_alter()` code reading
  `$query->alterMetaData[...]` fatals; use `$query->getMetaData('...')`
  (oa_sections' entityreference alter broke every node form with a section
  select).
- 2026-12-13 (oa_notifications): Backdrop's `node_form_submit_build_node()`
  still runs form-level `#submit` handlers (D7 behaviour), so D7 modules that
  add `$form['#submit'][]` on node forms keep working even though the Save
  button has its own `#submit`.
- 2026-12-13 (oa_notifications): In a SimpleTest, `backdropGetToken()` uses
  the test runner's private key, which may not match the child site's;
  follow a link the page rendered instead of building a token URL.
- 2026-12-13 (oa_notifications): the profile's realname pattern is
  `[user:field_user_display_name]`, so users without a display name have an
  empty `{realname}` row; anything matching on real names (recipient
  autocomplete) skips them, as in D7 OA.
- 2026-12-13 (oa_wiki): node types shipped as `config/node.type.*.json` fire
  neither `hook_node_type_insert()` nor `hook_node_info()`, so D7 code that
  reacts to new types that way (oa_adminrole's member "own" OG permissions)
  skipped them, and members got no save_draft "Publish" button. oa_adminrole
  now also reads the module's config/ in `hook_modules_installed()`.
- 2026-12-13 (oa_wiki): Backdrop's `entity_uri()` calls the entity class's
  `uri()`; a per-bundle `'uri callback'` from `hook_entity_info_alter()` is
  ignored (only entity tokens look at it).
- 2026-12-13 (oa_wiki): Converting Features field instance exports: run
  `field_create_instance()` with the D7 arrays on a bootstrapped Backdrop
  site that has the node type, then dump `config('field.instance.node.<type>.<field>')`
  with `_config_name` added. Defaults come out normalized.
- 2026-12-13 (oa_media): A Features override of another module's view becomes
  an in-place edit of that module's `views.view.*` config in `hook_install()`
  (`config()->set('display.default.display_options.filters.X', ...)`).
  Backdrop's `config_install_default_config()` never overwrites existing
  config, so shipping a second copy in `config/` does nothing.
- 2026-12-13 (oa_media): Views' file reverse relationship
  (`reverse_FIELD_node`) only exists once the file field has an instance on a
  node type; code that joins through its alias (`FIELD_file_managed`) must
  check `$query->relationships` first.
- 2026-12-13 (oa_media): Visiting `user` (Activity) in a test raises an
  "Undefined array key value" warning from oa_recent_activity's exposed
  `field_oa_message_section_target_id` numeric filter (oa_river, pre-existing).
- 2026-12-13: Backdrop's `cache($bin)` strips a `cache_` prefix and reads the
  class from setting `cache_class_<bin>`; `new BackdropDatabaseCache($bin)`
  adds `cache_` itself. D7 code passing `'cache_foo'` to the class constructor
  hits a nonexistent `cache_cache_foo` table and silently never caches (feeds).
  Backdrop cache classes have no D7 `clear()`.
- 2026-12-13: Backdrop's `user_save($account)` takes no `$edit` array; D7
  `user_save($account, array('status' => 0))` silently does nothing.
- 2026-12-13 (oa_related): `og_get_group_audience_fields()` caches per
  bundle in a static that nothing resets when an audience field is added.
  A hook that asks OG about a new node type during `node_type_save()`
  (before og_group_ref is attached) leaves "no audience fields" cached;
  Entity Plus then builds property info without
  `og_group_ref__og_membership` and saving such nodes throws "Unknown data
  property". Reset that static after the check.
- 2026-12-13 (oa_discussion): CTools' comment form / comment wrapper panes
  passed a stdClass comment; Backdrop's comment form needs a `Comment`
  entity (fixed in backdrop-panopoly PR 71). Panelizer pages with "New
  Reply" forms depend on it.
- 2026-12-13 (oa_discussion): D7 Open Atrium apps got OG permissions
  ("og permissions" in `*.app.inc`) from the Apps module on enable, and
  site comment permissions from oa_worktracker's defaultconfig. Neither
  exists on Backdrop: grant them in the app's hook_install().
  oa_adminrole only reacts to `hook_node_info()` types, so config-installed
  types need `oa_adminrole_update_permissions()`/`_og_permissions()` too.
- 2026-12-13 (oa_appearance): `hook_custom_theme()` can't override the admin
  theme on admin paths: system module's implementation runs last and wins.
  Use a `theme callback` on the router item (it overrides all
  hook_custom_theme() results). og_ui makes `group/*/*/admin/*` admin paths.
- 2026-12-13 (oa_appearance): Backdrop's `theme_image()` takes `uri`, not
  D7's `path`; module JS that used `Drupal.behaviors`/`$(window).load()` needs
  `Backdrop.behaviors` and `$(window).on('load')` (jQuery 3).
- 2026-12-13 (oa_admin): Views silently drops field/filter handlers on a
  field table that has no instance on the base table's entity (no join), so
  a ported view looks fine but loses columns until a bundle gets the field.
- 2026-12-13 (oa_admin): Backdrop core's content listing is the view
  `node_admin_content` at `admin/content/node` (default tab of
  `admin/content`); replace it with a page display at the same path and
  disable the core view (D7 OA replaced admin_views' System display).
- 2026-12-13 (oa_home): A Page Manager page from a module enabled on a
  running site has no route until the next menu rebuild in a *later*
  request (CTools' export cache of the enabling request doesn't have it):
  `state_set('menu_rebuild_needed', TRUE)` in hook_install().
- 2026-12-13: Colorizer's `colorizer_load()` keeps a static cache; tests must
  `backdrop_static_reset('colorizer_load')` after posting the colors form.
  Views exposed filters with `remember` keep values in the session between
  test requests: pass them empty explicitly.
- 2026-12-13: Search API recalculates index fields on every cache flush and
  drops fields whose entity property doesn't exist yet (e.g. a field added
  by a later app). Re-add them when the instance appears, and clear Facet
  API's `facetapi:` cache and delta-map statics, or the facet block is
  missing. Backdrop's Facet API reads facet settings only from `{facetapi}`.
- 2026-12-13: Menu callbacks delivered by `backdrop_json_deliver` must return
  arrays, not objects (an object breaks system_page_delivery_callback_alter).
- 2026-12-13: Core verticalTabs/collapse behaviors throw on hash routes like
  `#/space/4` (jQuery selector), and Backdrop.attachBehaviors() stops at the
  first throw. AngularJS apps must guard them (see oa_sitemap_app.js).
- 2026-12-13: In SimpleTests, the test process's entity cache stays stale
  after a request saves a node even with node_load($nid, NULL, TRUE): flush
  `cache('entity_node')` or check through the site.
- 2026-12-13 (oa_events): D7 apps granted their OG permissions (e.g.
  members' "create oa_event content") through `hook_apps_app_info()`'s
  `og permissions`, applied by the Apps module. Backdrop has no Apps, so
  each app's hook_install must grant them (see oa_events.install).
- 2026-12-13 (oa_events): Backdrop's `SelectQuery::$alterMetaData` is
  protected; D7 query alters that read it directly fatal. Use
  `$query->getMetaData('key')`.
- 2026-12-13 (oa_events): a vendored module whose `hook_requirements()`
  reads config at the 'install' phase (feeds loads importers) makes
  `install.sh` fail with the misleading "config_.../active/ not found";
  SimpleTest's profile install still works, so only `test-site.sh setup`
  shows it.
- 2026-12-13 (oa_events): D7 OG's CTools access plugins (og_perm,
  og_member, ...) aren't in Backdrop OG (Layout access plugins only); a Page
  Manager export using them is always denied. oa_events_import carries a copy
  of og_perm.
- 2026-12-13 (oa_events): FullCalendar 1.5.1 breaks on jQuery 3 (offsetTop
  error, no events); 1.6.4 works. Space-section pages pick their layout from
  the section type only through the section form's JS, so tests that create
  sections by API must set `$node->panelizer['page_manager']` themselves (as
  the Behat FeatureContext does).
- 2026-12-13 (oa_subspaces): og_subgroups caches parents/children per group
  (static + cache table) and cleared them on membership changes only for the
  configured `og_subgroups_default_fields_<type>` fields; with none
  configured, lookups follow every audience field but caches went stale. Now
  cleared for any group-in-group membership.
- 2026-12-13 (og_subgroups test): Drupal 7 SimpleTest's default profile was
  `standard` (with an `article` type); Backdrop's is `testing`, and its
  standard profile has `post`, not `article`. D7 tests that use article need
  `backdropCreateContentType(array('type' => 'article'))`. D7 Entity API's
  `entity_feature` test entity (`entity_test`, keys pid/name, bundle main) is
  stood in by `og_subgroups/tests/og_subgroups_entity_test`.
- 2026-12-13 (oa_clone): `backdropCreateNode()` creates nodes with comments
  open whatever the type says; on Panels node pages ctools'
  node_comment_wrapper then builds the comment form with a stdClass comment
  and Backdrop's comment_form() warns. Pass `'comment' => COMMENT_NODE_HIDDEN`
  for space/section nodes in tests.
- 2026-12-13 (oa_clone): OA activity messages are created in a shutdown
  function; tests (and Behat steps that create content in code) must call
  `oa_messages_shutdown_send_messages()` before checking the river.
