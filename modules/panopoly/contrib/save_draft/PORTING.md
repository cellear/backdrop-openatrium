# save_draft (vendored)

backdrop-contrib `save_draft` 1.x-1.4.4 (Panopoly D7 pins 1.4), copied
unchanged except for its test, which was stale upstream:

- Button label properties were assigned to themselves (all NULL); now
  "Publish", "Save as draft", "Unpublish".
- On a published node the module labels the main button "Update", not "Save".
- With scheduling enabled (Backdrop's default) the hidden "Schedule
  publication" button is the primary one, so the draft button is secondary.
- Delete is a link in Backdrop core, not a submit button, so the Delete cases
  of the validation test are gone.

Each change is marked "Backdrop port (Panopoly)" in `tests/save_draft.test`.
`SaveDraftTestCase`: 179 passes, 0 fails.
