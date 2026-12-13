# og_session_context: Backdrop port notes

Source: og_session_context 7.x-1.0, exactly as shipped in Open Atrium
7.x-2.652 (`profiles/openatrium/modules/contrib/og_session_context`). No
backdrop-contrib port existed.

## What it does

Adds a "Sessions" provider to OG context (admin/config/group/context). On a
group page, or a page of a node in a group (also `comment/reply/%` and
`comment/%`), the group ID is stored in `$_SESSION['oa_space_id']`
(`OG_SESSION_CONTEXT_ID`); on other pages that stored group becomes the
context. `hook_exit()` also stores whatever `og_context()` resolved. Anonymous
users get no session from this module (page cache stays usable).

## Changes

- `.info`: Backdrop format.
- `drupal_session_started()` → `backdrop_session_started()`;
  `variable_get('session_inc', 'includes/session.inc')` →
  `settings_get('session_inc', 'core/includes/session.inc')`.
- `hook_exit()` returns early if `og_context()` isn't loaded (hook_exit can run
  on early-bootstrap pages).
- API unchanged: `og_session_context_get_context()`,
  `og_session_context_set_context()`, `OG_SESSION_CONTEXT_ID` (oa_core reads
  the session key directly).

## Gaps / notes

- The provider is off until enabled in `og_context.settings`
  (`og_context_negotiation_group_context`). OA's oa_core enables it; that is
  P2 work. The test enables it with `og_context_negotiation_set()`.
- D7 had no tests. `tests/og_session_context.test` is new: provider registered,
  context remembered after visiting a group or group content page, used on a
  non-group page, not set for anonymous users without a session.
- 2026-12-13 (P3 task 13): `og_session_context_get_context()` returns early
  when `menu_get_item()` is FALSE (404 pages); it raised "array offset on
  false" warnings there. Same guard in oa_core's URL context provider.
