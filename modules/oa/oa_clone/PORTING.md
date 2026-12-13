# oa_clone: Backdrop port notes

Source: oa_clone 7.x-2.13 (Open Atrium 7.x-2.652). The first commit on this
module is the unmodified D7 code. Needs the node_clone project
(`modules/contrib/node_clone`, module name `clone`, vendored in P0).

## Features → config / code

- `config/`: field bases field_oa_clone_enabled / field_oa_clone_space and
  their instances on the space_type vocabulary (Space Blueprints).
- Conditional fields: the D7 export defined three dependencies under the same
  array key, so only the last one ever existed (Space to clone visible when
  Type = "Clone an existing Space"). That one ships as
  `conditional_field.taxonomy_term.space_type.field_oa_clone_space.settings`.
- Strongarm `clone_use_node_type_name = 1` → `clone.settings` in
  hook_install() ("Clone this space" tab title).
- D7 exports are kept in `legacy/`.

## Code

- `entity_metadata_wrapper()` on blueprint terms → `oa_clone_space_type_clone_node()`
  (field_get_items()).
- Clone page: `page_manager_node_edit()` lives in ctools here
  (`ctools/page_manager/plugins/tasks/node_edit.inc`); it titles new nodes
  "Create <type>", so the clone title is set after it. The menu item's
  `file` (clone.pages.inc) is dropped since the page callback is ours;
  clone.pages.inc is loaded where needed. `variable_get('clone_*')` →
  `config_get('clone.settings', ...)`.
- "Create Blueprint from this Space" checks `edit terms in space_type`
  (Backdrop permissions use the machine name) or `administer taxonomy`.
- og_vocab cloning: vocabularies are config, so every vid is a machine name
  (og_vocab handoff). New vocabulary machine name `<name>_<nid>`; terms get
  `vocabulary` and `parent`. The raw `INSERT INTO {og_vocab}` works with
  machine names. Not covered by a test yet (no app ships a group vocabulary).
- Cloned og_menu_single links are saved with `customized = 1`, or Backdrop
  deletes links to node paths on the next menu rebuild.
- `oa_clone_node_presave()` (oa_wizard space creation) runs only if
  oa_wizard (P3 task 10) is enabled.
- `hook_node_delete()`: EntityFieldQuery results are keyed by term ID.

## Tests

D7 had none. `oa_cloneWeb` (new) covers spaces.feature scenario 3 (subspace
listed on its parent space, inherited membership, private subspace) and the
clone flows: subspace form with `?oa_parent_space=`, self-parent validation,
Create Blueprint from this Space → prefilled term form, creating a space from
the blueprint clones its section, the section's content and its subspace (the
batch runs), deleting the space deletes its blueprint, and the Clone tab on a
discussion post. 137 passes.
