# fasttoggle: Backdrop port notes

- Source: fasttoggle as shipped in openatrium-7.x-2.652 (its .info says 7.x-1.x-dev; the packaging block says 7.x-1.7).
- Used by: oa_comment (depends on fasttoggle_comment; sets `fasttoggle_comments_rw_only` = 0, `fasttoggle_comment_status_settings` = {status_status}, `fasttoggle_label_style` = 1, and adds an access check so authors can unpublish their own comments via `hook_fasttoggle_available_links()`).

## What's ported

- `fasttoggle` (API, toggle callback with token, confirmation form, AJAX response, settings page, block), `fasttoggle_node`, `fasttoggle_comment`, including their Views fields.
- **Dropped:** `fasttoggle_user`, `fasttoggle_field`, `fasttoggle_modr8` submodules. Open Atrium doesn't enable them (modr8 has no Backdrop port). Port from the D7 tarball if ever needed.

## Changes

- **Settings → config.** D7 used many variables with runtime-built names (`fasttoggle_{type}_{group}_settings`, `fasttoggle_add_to_node_links_node_{type}`, ...). They are now keys of the single `fasttoggle.settings` config file, under the same names, through `fasttoggle_variable_get/set/del()` (in fasttoggle.inc). The settings form uses `#config`. `fasttoggle_update_1000()` moves D7 variables into config. **P2: oa_comment's strongarm values become `fasttoggle.settings` keys.**
- Node type form: D7 relied on `node_type_form_submit()` saving extra values as `{key}_{type}` variables; Backdrop doesn't, so fasttoggle_node adds a submit handler that saves them (same names, same array_keys format). `hook_node_type_delete()` now deletes the right keys (D7 deleted names without `_node`).
- `fasttoggle_do_toggle_option()`: returns 404 / an AJAX alert when the user has no allowed toggle for the object (D7 raised notices and continued). Confirmation form: D7 used an undefined `$object` for the cancel path.
- Comment links: `fasttoggle_get_allowed_links()` is now called with the comment ID; D7 passed none, so its static cache let the first comment's access result apply to every comment on the page (wrong with oa_comment's per-author access).
- Comment `title_field` is `subject`. Templates: `classes_array` → `classes`.
- Removed dead D6 code: `fasttoggle_comment_link()` / `fasttoggle_comment_load_comment()` (called functions that don't exist), `hook_views_handlers()`. Views handlers registered with `hook_autoload_info()`; `views_api` version `'3.0'`.
- Not ported: fasttoggle_node's `node_admin_content` form alter (Backdrop's content overview is a View: add the "Publish Link (Fasttoggle)" field to it instead). The spaces/purl branch is kept but inert (no such modules).
- `drupal_*()` → `backdrop_*()`; library `drupal.ajax` → `backdrop.ajax`. Backdrop's ajax.js still posts `js=true`, which the toggle callback checks.

## Tests

D7 had none. `FasttoggleTestCase`: settings page and node type form save to config (and type delete clears it); node status/sticky toggles via confirmation form and AJAX (replacement link, labels, both label styles, `hook_fasttoggle_toggle()`), bad token and no-permission refusals; comment status toggle for comment admins and, through a test module copying oa_comment's access hook, for the comment's author only; node comment setting cycle including `fasttoggle_comments_rw_only`; Views fields defined, autoloaded and rendered. 233 passes, 0 fails.

## Gaps

- User/field/modr8 toggles (see above). Custom labels (`fasttoggle_labels`) are offered on the settings form only if set (put them in `fasttoggle.settings` via settings.php `$config` overrides); untested, as in D7.
