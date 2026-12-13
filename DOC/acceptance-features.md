# Acceptance features (the "done" spec)

Open Atrium ships no Behat suite, so `tests/behat/features/` holds features
written against the D7 baseline (decision 2 in
[open-atrium-plan.md](open-atrium-plan.md)). They pass on D7 and are the spec
for the port: **don't change them to make the port pass** (as with Panopoly's
features); change them only if they are wrong about D7.

Run: `d7-baseline/run-behat.sh` (D7). The Backdrop run is wired up in P4
(reuse backdrop-panopoly's `tests/behat` Backdrop driver).

| Feature | Scenarios | Covers |
|---|---|---|
| spaces | 3 | create public/private space with the form, creator becomes manager, subspace listed on parent |
| space_access | 4 | private space and its content: 200 for members, 403 for others; public visible; listings don't leak |
| membership | 3 | manager adds member (og_ui form), join request is pending, member sees space on dashboard |
| sections | 3 | team-restricted section: team member 200, other space member 403; section created via type chooser |
| teams | 2 | create team in a space, team page lists members |
| discussion | 3 | post, reply (comment), discussion section lists topics |
| wiki | 2 | document page create; edit keeps revisions |
| events | 3 | event with date/time/location, calendar section shows it, iCal export |
| files | 3 | single-file document opens the file, attachments listed, private file 403 for non-members |
| notifications | 2 | members emailed about a new post (`@mail`); "Do not send notifications" skips it |
| river | 2 | space recent activity shows "X created Y"; user activity page |
| worktracker | 2 | space manager creates/assigns a task (status/priority), tasks section lists tasks |
| search | 1 | search finds visible content, hides private-space content |
| dashboard | 2 | user page lists only my spaces; edit profile |

36 scenarios, 399 steps, all green on D7 (2026-12-13; run twice plus once on a
fresh `build.sh`).

## How they're written

- Setup uses API steps in `bootstrap/FeatureContext.php` (`Given spaces:`,
  `Given content in spaces:`, `... is a member of the space ...`, teams,
  typed sections); the behaviour under test goes through the UI.
- No `@javascript`: everything runs with Goutte. Where the UI needs JS (media
  browser, notification recipients widget, plupload) the feature sets the data
  by API and tests the user-visible result. Selenium is configured in
  `behat.yml` if a later feature needs it.
- Every scenario fails if it logs a PHP error or warning to dblog
  (`@allow_php_errors` to opt out).
- FeatureContext uses APIs D7 and Backdrop share where possible. Known
  Backdrop adjustments for P4: `node_object_prepare()` needs a `Node` entity
  (`entity_create()`), `variable_*` for mail capture, Section Type term names.

## D7 behaviour the features pin down (surprises)

- Create links need space context: visit the space, then `node/add/...`.
  `?og_group_ref=` alone gives 403 for non-site-admins.
- Plain space members can create discussions, documents and events but not
  tasks, sections or teams (space managers can).
- A document page with exactly one attachment redirects to the file.
- Members can't follow content (no flag permission); notification recipients
  come from the space's notification list (set on the space form).
- Members can't see node revision pages (`view revisions` is admin-only).

Last updated: 2026-12-13 by claude
