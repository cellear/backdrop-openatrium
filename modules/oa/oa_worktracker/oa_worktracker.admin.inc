<?php
/**
 * @file
 * Work Tracker settings form.
 *
 * Drupal 7 built this page from the Variable module's 'oa_worktracker'
 * variable group (legacy/oa_worktracker.variable.inc). Values are in
 * oa_worktracker.settings; spaces override them on the og_variables group
 * form.
 */

/**
 * Form constructor: site-wide Work Tracker settings.
 */
function oa_worktracker_settings_form($form, &$form_state) {
  module_load_include('inc', 'og_variables', 'og_variables.admin');
  $form['#config'] = 'oa_worktracker.settings';
  $config = config('oa_worktracker.settings');
  $info = og_variables_get_info();
  foreach (oa_worktracker_og_variable_names() as $name) {
    $variable = $info[$name];
    $key = $variable['key'];
    $value = $config->get($key);
    if ($value === NULL) {
      $value = $variable['default'];
    }
    if ($variable['type'] == 'oa_worktracker_allowed_values') {
      $form[$key] = oa_worktracker_form_element_allowed_values($variable, $value, $variable['description']);
    }
    else {
      $form[$key] = og_variables_form_element($variable);
      $form[$key]['#default_value'] = $value;
      $form[$key]['#description'] = $variable['description'];
    }
  }
  return system_settings_form($form);
}

/**
 * Builds the options element for an 'oa_worktracker_allowed_values' variable.
 *
 * Port of Drupal 7 oa_worktracker_form_element_allowed_values().
 *
 * @param array $variable
 *   The variable info (hook_og_variables_info()).
 * @param array $value
 *   array('options' => ..., 'default_value' => ...).
 * @param string $description
 *   The element description.
 */
function oa_worktracker_form_element_allowed_values(array $variable, $value, $description = '') {
  module_load_include('inc', 'og_variables', 'og_variables.admin');
  if (!is_array($value) || !isset($value['options'])) {
    $value = $variable['default'];
  }
  $element = array(
    '#type' => 'options',
    '#title' => check_plain($variable['title']),
    '#key_type' => 'custom',
    '#key_type_toggled' => TRUE,
    '#options' => $value['options'],
    '#default_value' => $value['default_value'],
    '#oa_worktracker_variable' => $variable,
    '#element_validate' => array('oa_worktracker_form_element_validate_allowed_values'),
  );

  // Add some text attempting to explain the key/value thing
  $description .= ' ' . t('The key is what gets stored in the database and <em>sholdn\'t</em> be changed when there is already data using it. However, the value can be changed as much as you like!');

  // If this is a numeric field, be sure to tell the user!
  if (!empty($variable['numeric'])) {
    $description .= ' <strong>' . t('The keys for this field must be whole numbers.') . '</strong>';
  }
  $element['#description'] = $description;

  return $element;
}

/**
 * Element validate: checks the allowed values and stores them in the
 * Drupal 7 format, array('options' => ..., 'default_value' => ...).
 */
function oa_worktracker_form_element_validate_allowed_values($element, &$form_state) {
  $variable = $element['#oa_worktracker_variable'];
  $input = $element['#value'];
  $value = array(
    'options' => isset($input['options']) ? $input['options'] : array(),
    'default_value' => isset($input['default_value']) ? $input['default_value'] : '',
  );
  if (is_array($value['default_value'])) {
    $value['default_value'] = reset($value['default_value']);
  }
  $numeric = !empty($variable['numeric']);
  foreach ($value['options'] as $key => $label) {
    if ($numeric && !is_numeric($key)) {
      form_error($element, t('The key %key is not a number.', array('%key' => $key)));
      return;
    }
    if (strpos($label, '|') !== FALSE) {
      form_error($element, t("Values cannot contain the pipe character '|'."));
      return;
    }
  }
  if ($numeric && !is_numeric($value['default_value'])) {
    form_error($element, t('The default value must be a number.'));
    return;
  }
  form_set_value($element, $value, $form_state);
}
