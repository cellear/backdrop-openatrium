# oa_comment: Backdrop port notes

Source: oa_comment 7.x-2.17 (Open Atrium 7.x-2.652). The first commit on this
module is the unmodified D7 code. P3 task 2.

## Features → config

- Strongarm (`fasttoggle_comments_rw_only` 0, `fasttoggle_comment_status_settings`
  {status_status}, `fasttoggle_label_style` 1) → keys of `fasttoggle.settings`,
  set in `hook_install()` (same names; see fasttoggle/PORTING.md).
- Views `oa_comment_topics` and `oa_comment_media` → `config/` (converted with
  `$view->save()` on a site, LEARNINGS recipe). D7 role IDs in the exposed
  filters' `remember_roles` became role names.
- `oa_comment_strip_sig` → `oa_comment.settings` (default `"-- "`).
- D7 exports kept in `legacy/`, unused. `app/` and the .make file dropped.

## Code

- Per-type comment settings: D7's `comment_TYPE` variable is Backdrop's node
  type settings. "Open" = `comment_enabled` + `comment_default` OPEN;
  unchecking on the OA settings form sets `comment_default` HIDDEN (existing
  content keeps its own value, as on D7). Helpers
  `oa_comment_type_comment_default()` / `oa_comment_type_set_open()`. The
  settings submit removes these values so oa_core's `system_settings_form()`
  doesn't also copy them into oa_core.settings.
- `oa_related_comment_TYPE` and `comment_paragraph_bundles` → keys of
  `oa_comment.settings`. `features_template_revert()` is replaced by
  `oa_comment_sync_related_instances()`, which creates/updates/deletes the
  `field_oa_related` instance on `comment_node_TYPE` from the template
  instance. Only runs with oa_related (P3 task 13) and the field base present;
  untested until then.
- Modal reply/edit (`oa/%ctools_js/comment/...`): `comment_form()` on Backdrop
  always takes a Comment entity argument, so the callback builds one for
  replies (D7 passed NULL plus `$form_state['comment']`). Added
  `oa/%ctools_js/comment/reply/%node` (reply to the content itself; D7 only
  had the `/%comment` variant). Edit access uses `comment_access('update')`
  (Backdrop renamed 'edit'). nojs keeps the parent cid in the redirect.
  `exit` → `backdrop_exit()`.
- `vancode2int()` → `comment_alphadecimal_to_int()` (in
  `oa_comment_thread_number()`, shared by the comment template and the media
  view).
- `comment_default_mode_TYPE` → node type setting `comment_mode`.
- `oa_users_build_user_details()` is called only if oa_users is there.
- `hook_form_comment_form_alter()`: CSS/JS via `#attached`; the textarea
  element is also made not required (the D7 code only cleared the wrapper).
- Views handlers autoload via `hook_autoload_info()`; the media view
  pre_build/query alters skip relationships that don't exist (they are
  broken until oa_media and oa_related add `field_oa_media` /
  `field_oa_related`).
- Comment form theme: preprocess renders from `$vars['form']` so parts printed
  separately are not printed twice.
- JS: fixed D7 typo `$(this.parents(...))` → `$(this).parents(...)`.
- Added `oa_date` dependency (last-date field handler extends its handler).

## Permissions

D7 Open Atrium granted `access comments`, `post comments`, `edit own comments`
and `skip comment approval` (administrator + authenticated) only through
oa_worktracker's permission export. `oa_comment_install()` grants them, so
comments work without oa_worktracker (oa_discussion grants the same).

## Tests

D7 had none. `OaCommentWebTestCase` (site A, 280 passes): install (fasttoggle
keys, settings, views, permissions); discussion.feature reply scenario (fill
`comment_body[und][0][value]`, press "Save", see reply and post) plus form
changes (no subject/preview/"Add new comment"), template thread numbers (#1,
#1.1); empty Save redirects without saving; signature/quote stripping; modal
reply/edit (nojs redirects, ajax `modal_display` with the form and parent,
403 for others); author unpublishing via Fasttoggle; OA settings form; topic
views (author's, replier's, section list; private space hidden).

The hidden `oa_comment_test` module creates a stand-in `oa_discussion_post`
type (open threaded comments, body, og_group_ref, oa_section_ref) when
oa_discussion isn't installed.

## Gaps

- `oa_comment_media` (attachments pane on discussion posts) needs oa_media and
  oa_related fields; its relationships are broken until then.
- Paragraphs-on-comments (`field_oa_related`) behaviour waits for oa_related.
- Submitting the modal form itself (AJAX POST) isn't tested; the non-modal
  pages are.
