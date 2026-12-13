<?php

/**
 * @file
 * Contains administrative pages and functions for fieldable entity panes.
 */

/**
 * Page callback for settings page.
 */
function fieldable_panels_panes_settings() {
  $form = array();

  $form['fpp_revision_locking'] = array(
    '#type' => 'radios',
    '#title' => t('Should FPP CTools content panes reference FPP entities by entity ID or revision ID?'),
    '#description' => t('For example, a panelized entity can revert the entity to previous revision and FPPs will also revert if they are referenced by revision ID. This also allows for editorial workflows using e.g. the Workbench Moderation or Revisioning modules.'),
    '#options' => array(
      'legacy' => t('Legacy: Use entity ID for all FPPs.'),
      'lock' => t('Recommended: Use revision ID for non-reusable FPPs only; will also force each FPP update to create a new revision.'),
    ),
    '#default_value' => config_get('fieldable_panels_panes.settings', 'revision_locking'),
  );

  $form['fpp_hide_contextual_links'] = array(
    '#type' => 'checkbox',
    '#title' => t('Hide the FPP contextual menus?'),
    '#description' => t('Being able to edit FPPs directly can cause problems with the editorial workflows when using e.g. Panelizer.'),
    '#default_value' => config_get('fieldable_panels_panes.settings', 'hide_contextual_links'),
    '#disabled' => !module_exists('contextual'),
  );

  $form['fpp_blocks_expose'] = array(
    '#type' => 'checkbox',
    '#title' => t('Make fieldable panels panes available as blocks'),
    '#description' => t('Fieldable Panels Panes that are reusable will be made available as blocks.'),
    '#default_value' => config_get('fieldable_panels_panes.settings', 'blocks_expose'),
  );

  $form['fpp_allow_reusable_access'] = array(
    '#type' => 'checkbox',
    '#title' => t('Allow access to the "reusable" option on the pane edit form after initial creation'),
    '#description' => t('This only allows the pane te be made reusable. Reusable panes cannot be changed back to non reusable panes.<br />Warning: enabling this option could break the editorial workflows using e.g. the Workbench Moderation or Revisioning modules, and could cause other problems too.'),
    '#default_value' => config_get('fieldable_panels_panes.settings', 'allow_reusable_access'),
  );

  $form['bundles'] = array(
    '#type' => 'fieldset',
    '#title' => t('FPP Types Exposed as Blocks'),
    '#description' => t('Select FPP types to be exposed as blocks. If none is selected, then all FPP types will be exposed as blocks.'),
    '#collapsible' => TRUE,
    '#collapsed' => TRUE,
    '#states' => array(
      'visible' => array(
        ':input[name="fpp_blocks_expose"]' => array('checked' => TRUE),
      ),
    ),
  );

  // Render checkbox for each FPP bundle if any FPP bundles exist.
  $bundles = fieldable_panels_panes_get_bundle_labels();
  if (!empty($bundles)) {
    foreach ($bundles as $bundle => $info) {
      $form['bundles']['fpp_expose_' . $bundle] = array(
        '#type' => 'checkbox',
        '#title' => $info . ' (' . $bundle . ')',
        '#default_value' => in_array($bundle, (array) config_get('fieldable_panels_panes.settings', 'expose_bundles')),
      );
    }
  }

  // Remove fieldset description and add markup if no FPP bundles exist.
  else {
    $form['bundles']['empty'] = array(
      '#markup' => t('<p>No FPP types exist.</p>'),
    );
    $form['bundles']['#description'] = NULL;
  }

  $form['actions']['#type'] = 'actions';
  $form['actions']['submit'] = array(
    '#type' => 'submit',
    '#value' => t('Save configuration'),
  );

  return $form;
}

/**
 * Submit handler for fieldable_panels_panes_settings().
 */
function fieldable_panels_panes_settings_submit($form, &$form_state) {
  $values = $form_state['values'];
  $config = config('fieldable_panels_panes.settings');
  foreach (array('revision_locking', 'hide_contextual_links', 'blocks_expose', 'allow_reusable_access') as $key) {
    $value = $values['fpp_' . $key];
    $config->set($key, $key == 'revision_locking' ? $value : (bool) $value);
  }
  $exposed = array();
  foreach (array_keys(fieldable_panels_panes_get_bundle_labels()) as $bundle) {
    if (!empty($values['fpp_expose_' . $bundle])) {
      $exposed[] = $bundle;
    }
  }
  $config->set('expose_bundles', $exposed);
  $config->save();
  backdrop_set_message(t('The configuration options have been saved.'));
}

/**
 * Page callback: list the fieldable panels pane types.
 *
 * Replaces the Drupal 7 CTools Export UI list page.
 */
function fieldable_panels_panes_types_list_page() {
  $base = 'admin/structure/fieldable-panels-panes/';
  $is_admin = user_access('administer fieldable panels panes');
  $rows = array();
  foreach (fieldable_panels_panes_type_load_all() as $name => $type) {
    $links = array();
    $links['list'] = array('title' => t('List'), 'href' => $base . $name . '/list');
    if ($is_admin || user_access('create fieldable ' . $name)) {
      $links['add_entity'] = array('title' => t('Add Entity'), 'href' => $base . $name . '/add');
    }
    if ($is_admin) {
      $links['edit_entity'] = array('title' => t('Edit'), 'href' => $base . $name . '/edit');
      if (module_exists('field_ui')) {
        $links['field'] = array('title' => t('Manage Fields'), 'href' => $base . $name . '/fields');
        $links['display'] = array('title' => t('Manage Display'), 'href' => $base . $name . '/display');
      }
      $links['export_entity'] = array('title' => t('Export'), 'href' => $base . $name . '/export');
      $links['delete_entity'] = array('title' => t('Delete'), 'href' => $base . $name . '/delete');
    }
    $rows[] = array(
      check_plain($type->title) . ' <small>' . t('(Machine name: @type)', array('@type' => $name)) . '</small>'
        . (strlen($type->description) ? '<div class="description">' . filter_xss_admin($type->description) . '</div>' : ''),
      array('data' => array('#type' => 'dropbutton', '#links' => $links)),
    );
  }

  return array(
    '#theme' => 'table',
    '#header' => array(t('Name'), t('Operations')),
    '#rows' => $rows,
    '#empty' => t('There are no fieldable panels pane types.'),
  );
}

/**
 * Form constructor: add or edit a fieldable panels pane type.
 */
function fieldable_panels_panes_type_form($form, &$form_state, $name = NULL) {
  $type = $name ? fieldable_panels_panes_type_object_load($name) : FALSE;
  $form_state['type'] = $type;

  if ($type) {
    backdrop_set_title(t('Edit %title', array('%title' => $type->title)), PASS_THROUGH);
  }

  $form['title'] = array(
    '#type' => 'textfield',
    '#title' => t('Title'),
    '#description' => t('The human-readable name of this type.'),
    '#default_value' => $type ? $type->title : '',
    '#required' => TRUE,
    '#maxlength' => 255,
  );
  $form['name'] = array(
    '#type' => 'machine_name',
    '#default_value' => $type ? $type->name : '',
    '#maxlength' => 128,
    '#disabled' => (bool) $type,
    '#machine_name' => array(
      'exists' => 'fieldable_panels_panes_type_name_exists',
      'source' => array('title'),
    ),
  );
  $form['description'] = array(
    '#type' => 'textarea',
    '#title' => t('Description'),
    '#description' => t('The administrative description of this type. Also used as the icon tooltip when attempting to add an item of this type via the Panels interface.'),
    '#default_value' => $type ? $type->description : '',
  );

  $form['actions'] = array('#type' => 'actions');
  $form['actions']['submit'] = array(
    '#type' => 'submit',
    '#value' => t('Save'),
  );
  if (!$type && module_exists('field_ui')) {
    $form['actions']['save_continue'] = array(
      '#type' => 'submit',
      '#value' => t('Save and add fields'),
    );
  }

  return $form;
}

/**
 * Machine name "exists" callback for pane types.
 */
function fieldable_panels_panes_type_name_exists($name) {
  if (in_array($name, array('view', 'add', 'list', 'import', 'settings', 'manage'))) {
    return TRUE;
  }
  return (bool) fieldable_panels_panes_type_object_load($name);
}

/**
 * Submit handler for fieldable_panels_panes_type_form().
 */
function fieldable_panels_panes_type_form_submit($form, &$form_state) {
  $values = $form_state['values'];
  $type = (object) array(
    'name' => $values['name'],
    'title' => $values['title'],
    'description' => $values['description'],
  );
  fieldable_panels_panes_type_save($type);
  backdrop_set_message(t('%title has been saved.', array('%title' => $type->title)));

  if ($form_state['triggering_element']['#parents'][0] == 'save_continue') {
    $form_state['redirect'] = 'admin/structure/fieldable-panels-panes/' . $type->name . '/fields';
  }
  else {
    $form_state['redirect'] = 'admin/structure/fieldable-panels-panes';
  }
}

/**
 * Form constructor: confirm deletion of a pane type.
 */
function fieldable_panels_panes_type_delete_form($form, &$form_state, $name) {
  $type = fieldable_panels_panes_type_object_load($name);
  $form_state['type'] = $type;
  return confirm_form($form,
    t('Are you sure you want to delete %title?', array('%title' => $type->title)),
    'admin/structure/fieldable-panels-panes',
    t('This action will permanently remove this item from your database.'),
    t('Delete'),
    t('Cancel')
  );
}

/**
 * Submit handler for fieldable_panels_panes_type_delete_form().
 */
function fieldable_panels_panes_type_delete_form_submit($form, &$form_state) {
  $type = $form_state['type'];
  fieldable_panels_panes_type_delete($type->name);
  backdrop_set_message(t('The item has been deleted.'));
  $form_state['redirect'] = 'admin/structure/fieldable-panels-panes';
}

/**
 * Form constructor: export a pane type as config JSON.
 */
function fieldable_panels_panes_type_export_form($form, &$form_state, $name) {
  $config = config('fieldable_panels_panes.type.' . $name);
  $form['code'] = array(
    '#type' => 'textarea',
    '#title' => t('Export'),
    '#description' => t('Configuration for %file. Import it on another site with the configuration manager or the Import page.', array('%file' => $config->getName() . '.json')),
    '#default_value' => backdrop_json_encode($config->get(), TRUE),
    '#rows' => 10,
    '#attributes' => array('readonly' => 'readonly'),
  );
  return $form;
}

/**
 * Form constructor: import a pane type from config JSON.
 */
function fieldable_panels_panes_type_import_form($form, &$form_state) {
  $form['code'] = array(
    '#type' => 'textarea',
    '#title' => t('Paste the exported pane type here'),
    '#required' => TRUE,
    '#rows' => 10,
  );
  $form['actions'] = array('#type' => 'actions');
  $form['actions']['submit'] = array(
    '#type' => 'submit',
    '#value' => t('Import'),
  );
  return $form;
}

/**
 * Validate handler for fieldable_panels_panes_type_import_form().
 */
function fieldable_panels_panes_type_import_form_validate($form, &$form_state) {
  $data = json_decode($form_state['values']['code'], TRUE);
  if (empty($data['name']) || !preg_match('/^[a-z0-9_]+$/', $data['name']) || empty($data['title'])) {
    form_set_error('code', t('The import data is not a valid pane type.'));
    return;
  }
  $form_state['import'] = $data;
}

/**
 * Submit handler for fieldable_panels_panes_type_import_form().
 */
function fieldable_panels_panes_type_import_form_submit($form, &$form_state) {
  $data = $form_state['import'];
  fieldable_panels_panes_type_save((object) array(
    'name' => $data['name'],
    'title' => $data['title'],
    'description' => isset($data['description']) ? $data['description'] : '',
  ));
  backdrop_set_message(t('%title has been imported.', array('%title' => $data['title'])));
  $form_state['redirect'] = 'admin/structure/fieldable-panels-panes';
}

/**
 * List all entities for the given type.
 *
 * @param string $type
 *   The FPP type to process.
 */
function fieldable_panels_panes_entities_list_page($type) {
  return views_embed_view('fieldable_pane_entities', 'default', $type);
}

/**
 * Page callback to add a new pane entity.
 *
 * @param string $type
 *   The FPP type to process.
 */
function fieldable_panels_panes_entities_add_page($type) {
  $form_state = array(
    'entity' => fieldable_panels_panes_create(array('bundle' => $type)),
    'add submit' => TRUE,
  );

  // Default these to reusable.
  $form_state['entity']->reusable = TRUE;
  return backdrop_build_form('fieldable_panels_panes_entity_edit_form', $form_state);
}

/**
 * Page callback to view a entity.
 *
 * This represents an administrative view only. It is not available to
 * the general public. These entities are meant to be viewed as panel
 * panes (or blocks).
 *
 * @param object $entity
 *   The FPP object to process.
 */
function fieldable_panels_panes_entity_view_page($entity) {
  return fieldable_panels_panes_view($entity, 'preview');
}

/**
 * Page callback to view a entity.
 *
 * @param object $entity
 *   The FPP object to process.
 */
function fieldable_panels_panes_entity_edit_page($entity) {
  $form_state = array(
    'entity' => $entity,
    'add submit' => TRUE,
  );

  return backdrop_build_form('fieldable_panels_panes_entity_edit_form', $form_state);
}

/**
 * Menu callback -- ask for confirmation of node deletion.
 */
function fieldable_panels_panes_entity_delete_form($form, &$form_state, $entity) {
  $form_state['entity'] = $entity;
  return confirm_form($form,
    t('Are you sure you want to delete %title?', array('%title' => $entity->title)),
    'admin/structure/fieldable-panels-panes/view/' . $entity->fpid,
    t('This action cannot be undone. Note that deleting this entity will not delete panes using it, they will exist but will display nothing.'),
    t('Delete'),
    t('Cancel')
  );
}

/**
 * Execute node deletion.
 */
function fieldable_panels_panes_entity_delete_form_submit($form, &$form_state) {
  if ($form_state['values']['confirm']) {
    $entity = $form_state['entity'];
    fieldable_panels_panes_delete($entity->fpid);
    watchdog('fieldable_panels_pane', '@type: deleted %title.', array('@type' => $entity->bundle, '%title' => $entity->title));
    backdrop_set_message(t('@type %title has been deleted.', array('@type' => fieldable_panels_panes_get_bundle_label($entity->bundle), '%title' => $entity->title)));
  }

  $form_state['redirect'] = '<front>';
}

/**
 * Menu callback -- ask for confirmation of revision deletion.
 */
function fieldable_panels_panes_entity_delete_revision_form($form, &$form_state, $entity) {
  $form_state['entity'] = $entity;
  return confirm_form($form,
    t('Are you sure you want to delete the revision from %revision-date?', array('%revision-date' => format_date($entity->timestamp))),
    'admin/structure/fieldable-panels-panes/view/' . $entity->fpid,
    t('This action cannot be undone.'),
    t('Delete'),
    t('Cancel')
  );
}

/**
 * Execute revision deletion.
 */
function fieldable_panels_panes_entity_delete_revision_form_submit($form, &$form_state) {
  if ($form_state['values']['confirm']) {
    $entity = $form_state['entity'];
    fieldable_panels_panes_delete_revision($entity->fpid, $entity->vid);
    watchdog('fieldable_panels_pane', '@type: deleted revision of %title from %date.', array(
      '@type' => $entity->bundle,
      '%title' => $entity->title,
      '%date' => format_date($entity->timestamp),
    ));
    backdrop_set_message(t('The revision from %date has been deleted.', array('%date' => format_date($entity->timestamp))));
  }

  $form_state['redirect'] = 'admin/structure/fieldable-panels-panes/view/' . $entity->fpid . '/revision';
}

/**
 * Page callback to edit access control of an entity pane.
 *
 * @param string $op
 *   Either 'edit' or 'view' to determine which type of access.
 * @param object $entity
 *   The entity to control access to.
 */
function fieldable_panels_panes_entity_edit_access_page($op, $entity) {
  if (!module_exists('ctools')) {
    return array(
      '#markup' => '<p>' . t('Editing per-pane access rules needs the CTools module.') . '</p>',
    );
  }
  ctools_include('context-access-admin');
  // @todo -- add view_access field.
  $argument = $op . ':' . $entity->fpid;

  ctools_include('object-cache');

  // Ensure that if they visit this page fresh, any cached data is removed:
  if (empty($_POST)) {
    ctools_object_cache_clear('fieldable_panels_panes', $argument);
  }
  else {
    $access = ctools_object_cache_get('fieldable_panels_panes', $argument);
  }

  if (empty($access)) {
    $access = $entity->{$op . '_access'};
  }

  $form_state = array(
    'access' => $access,
    'module' => 'fieldable_panels_panes',
    'callback argument' => $argument,
    // A bug in context-access-admin requires this until it's fixed.
    'argument' => $argument,
    'contexts' => fieldable_panels_panes_get_base_context($entity),
    'no_redirect' => TRUE,
  );

  $output = backdrop_build_form('ctools_access_admin_form', $form_state);

  if (!empty($form_state['executed'])) {
    ctools_object_cache_clear('fieldable_panels_panes', $argument);
    $entity->{$op . '_access'} = $form_state['access'];

    fieldable_panels_panes_save($entity);
    backdrop_set_message(t('The access control has been updated.'));
    backdrop_goto($_GET['q']);
  }

  return $output;
}

/**
 * List all entities for the given type.
 *
 * @param object $entity
 *   The FPP object to process.
 *
 * @return array
 *   Render array.
 */
function fieldable_panels_panes_entity_list_revisions_page($entity) {
  return views_embed_view('fieldable_pane_entity_revisions', 'default', $entity->fpid);
}

/**
 * Callback to make a revision current.
 *
 * This is an operation only and has no output; it is assumed a destination
 * will be provided, though it will go ahead and redirect you to the view of
 * the entity.
 *
 * It is token protected.
 *
 * @param object $entity
 *   The FPP object to process.
 */
function fieldable_panels_panes_entity_make_current_page($entity) {
  if (!isset($_GET['token']) || !backdrop_valid_token($_GET['token'], $entity->fpid . ':' . $entity->vid)) {
    return MENU_ACCESS_DENIED;
  }

  // Since this was loaded with a different revision, a simple save will make
  // that current without creating a new revision or disturbing the 'current'
  // revision.
  fieldable_panels_panes_save($entity);

  backdrop_set_message(t('The revision has been made current.'));
  backdrop_goto("admin/structure/fieldable-panels-panes/view/$entity->fpid");
}
