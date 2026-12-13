<?php
/**
 * @file
 * Admin forms for og_variables.
 */

/**
 * Form: choose which variables groups may override.
 */
function og_variables_admin_settings_form($form, &$form_state) {
  $options = array();
  foreach (og_variables_get_info() as $name => $info) {
    $options[$name] = t('@title (%name)', array('@title' => $info['title'], '%name' => $name));
  }
  $enabled = og_variables_allowed();
  // Keep enabled names nobody declares (their module may be disabled).
  $form['undeclared'] = array(
    '#type' => 'value',
    '#value' => array_diff($enabled, array_keys($options)),
  );
  $form['variables'] = array(
    '#type' => 'checkboxes',
    '#title' => t('Variables groups can override'),
    '#options' => $options,
    '#default_value' => array_intersect($enabled, array_keys($options)),
    '#description' => t('Group administrators with the "Manage variables" group permission can set these per group. Child groups inherit their parent group\'s values.'),
  );
  $form['actions']['#type'] = 'actions';
  $form['actions']['submit'] = array(
    '#type' => 'submit',
    '#value' => t('Save configuration'),
  );
  return $form;
}

/**
 * Submit handler for og_variables_admin_settings_form().
 */
function og_variables_admin_settings_form_submit($form, &$form_state) {
  $list = array_merge(array_keys(array_filter($form_state['values']['variables'])), $form_state['values']['undeclared']);
  config_set('og_variables.settings', 'variables', array_values($list));
  backdrop_set_message(t('The configuration options have been saved.'));
}

/**
 * Returns the value a group would have without its own override.
 */
function og_variables_inherited_value($name, $group_type, $gid) {
  $lineage = og_variables_lineage($group_type, $gid);
  array_shift($lineage);
  foreach ($lineage as $group) {
    $values = og_variables_load($group[0], $group[1]);
    if (array_key_exists($name, $values)) {
      return $values[$name];
    }
  }
  return og_variables_get_global($name);
}

/**
 * Form: a group's variable overrides.
 */
function og_variables_group_form($form, &$form_state, $group_type, $gid) {
  $form_state['og_variables_group'] = array($group_type, $gid);
  $own = og_variables_load($group_type, $gid);
  $form['variables'] = array('#tree' => TRUE);
  foreach (og_variables_allowed() as $name) {
    $info = og_variables_get_info($name);
    if (!$info) {
      continue;
    }
    $element = og_variables_form_element($info);
    $element['#default_value'] = og_variables_get($name, NULL, $gid, $group_type);
    $inherited = og_variables_inherited_value($name, $group_type, $gid);
    $suffix = array_key_exists($name, $own) ? t('Overridden in this group.') : t('Inherited.');
    if (is_scalar($inherited) && $info['type'] != 'boolean') {
      $suffix .= ' ' . t('Default: %value', array('%value' => (string) $inherited));
    }
    $element['#description'] = trim($info['description'] . ' ' . $suffix);
    $form['variables'][$name] = $element;
  }
  if (!element_children($form['variables'])) {
    $form['empty'] = array('#markup' => '<p>' . t('No variables can be overridden per group.') . '</p>');
    return $form;
  }
  $form['actions']['#type'] = 'actions';
  $form['actions']['submit'] = array(
    '#type' => 'submit',
    '#value' => t('Save configuration'),
  );
  $form['actions']['reset'] = array(
    '#type' => 'submit',
    '#value' => t('Reset to defaults'),
    '#submit' => array('og_variables_group_form_reset'),
  );
  return $form;
}

/**
 * Builds a form element for a variable from its info.
 */
function og_variables_form_element(array $info) {
  $element = array('#title' => check_plain($info['title']));
  switch ($info['type']) {
    case 'boolean':
      $element['#type'] = 'checkbox';
      break;

    case 'text':
      $element['#type'] = 'textarea';
      break;

    case 'number':
      $element['#type'] = 'number';
      break;

    case 'select':
      $element['#type'] = 'select';
      $element['#options'] = isset($info['options']) ? $info['options'] : array();
      break;

    default:
      $element['#type'] = 'textfield';
      break;
  }
  if (isset($info['element'])) {
    $element = $info['element'] + $element;
  }
  return $element;
}

/**
 * Submit handler: store values that differ from the inherited ones.
 */
function og_variables_group_form_submit($form, &$form_state) {
  list($group_type, $gid) = $form_state['og_variables_group'];
  $own = og_variables_load($group_type, $gid);
  foreach ($form_state['values']['variables'] as $name => $value) {
    $info = og_variables_get_info($name);
    if ($info['type'] == 'boolean') {
      $value = (bool) $value;
    }
    $inherited = og_variables_inherited_value($name, $group_type, $gid);
    if ($value == $inherited && !array_key_exists($name, $own)) {
      continue;
    }
    if ($value == $inherited) {
      og_variables_del($name, $gid, $group_type);
    }
    elseif (!array_key_exists($name, $own) || $own[$name] !== $value) {
      og_variables_set($name, $value, $gid, $group_type);
    }
  }
  backdrop_set_message(t('The configuration options have been saved.'));
}

/**
 * Submit handler: delete the group's overrides.
 */
function og_variables_group_form_reset($form, &$form_state) {
  list($group_type, $gid) = $form_state['og_variables_group'];
  foreach (og_variables_allowed() as $name) {
    og_variables_del($name, $gid, $group_type);
  }
  backdrop_set_message(t('The group now uses the default values.'));
}
