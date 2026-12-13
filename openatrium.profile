<?php
/**
 * @file
 * Enables modules and site configuration for an Open Atrium site installation.
 */

/**
 * Implements hook_form_FORM_ID_alter() for install_configure_form().
 *
 * Allows the profile to alter the site configuration form.
 */
function openatrium_form_install_configure_form_alter(&$form, $form_state) {
  // Pre-populate the site name with the server name.
  $form['site_information']['site_name']['#default_value'] = $_SERVER['SERVER_NAME'];
}

/**
 * Implements hook_install_tasks().
 */
function openatrium_install_tasks(&$install_state) {
  $tasks = array();

  // Add the Panopoly theme selection to the installation process. During the
  // early tasks the module isn't installed yet, so check the file exists.
  $file = backdrop_get_path('module', 'panopoly_theme') . '/panopoly_theme.profile.inc';
  if ($file != '/panopoly_theme.profile.inc' && file_exists($file)) {
    require_once BACKDROP_ROOT . '/' . $file;
    $tasks += panopoly_theme_profile_theme_selection_install_task($install_state);
  }

  return $tasks;
}

/**
 * Implements hook_form_FORM_ID_alter() for panopoly_theme_selection_form.
 *
 * Drupal 7 Open Atrium preselected its own theme in Panopoly's theme
 * selection install task.
 */
function openatrium_form_panopoly_theme_selection_form_alter(&$form, &$form_state, $form_id) {
  if (isset($form['theme_wrapper']['theme']['#options']['oa_theme'])) {
    $form['theme_wrapper']['theme']['#default_value'] = 'oa_theme';
  }
}
