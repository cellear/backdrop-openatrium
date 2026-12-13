<?php
/**
 * @file
 * Install profile helpers: a "Choose a theme" installer task.
 *
 * An install profile adds the task with:
 * @code
 * require_once backdrop_get_path('module', 'panopoly_theme') . '/panopoly_theme.profile.inc';
 * $tasks += panopoly_theme_profile_theme_selection_install_task($install_state);
 * @endcode
 */

/**
 * Returns the install task that lets the user choose the starting theme.
 */
function panopoly_theme_profile_theme_selection_install_task(&$install_state) {
  $tasks['panopoly_theme_selection_form'] = array(
    'display_name' => st('Choose a theme'),
    'type' => 'form',
  );
  return $tasks;
}

/**
 * Form to choose the starting theme from the available themes.
 *
 * Drupal 7 defaulted to the contrib theme Responsive Bartik; the Backdrop port
 * defaults to core Bartik.
 */
function panopoly_theme_selection_form($form, &$form_state) {
  backdrop_set_title(st('Choose a theme'));

  // List the available themes, minus the admin and testing themes.
  $themes = array();
  $excluded = array('test_theme', 'update_test_basetheme', 'update_test_subtheme', 'block_test_theme', 'stark', 'seven');
  foreach (system_rebuild_theme_data() as $theme) {
    if (empty($theme->info['hidden']) && !in_array($theme->name, $excluded)) {
      $screenshot = '';
      if (!empty($theme->info['screenshot']) && file_exists($theme->info['screenshot'])) {
        $screenshot = theme('image', array('uri' => $theme->info['screenshot']));
      }
      $themes[$theme->name] = $screenshot . '<strong>' . check_plain($theme->info['name']) . '</strong><br><p><em>' . check_plain($theme->info['description']) . '</em></p><p class="clearfix"></p>';
    }
  }

  $form['theme_wrapper'] = array(
    '#title' => st('Starting Theme'),
    '#type' => 'fieldset',
  );
  $form['theme_wrapper']['theme'] = array(
    '#type' => 'radios',
    '#options' => $themes,
    '#default_value' => 'bartik',
  );
  $form['submit'] = array(
    '#type' => 'submit',
    '#value' => st('Choose theme'),
  );

  return $form;
}

/**
 * Form submit handler: enables the chosen theme and makes it the default.
 */
function panopoly_theme_selection_form_submit($form, &$form_state) {
  $theme = !empty($form_state['values']['theme']) ? $form_state['values']['theme'] : 'bartik';
  theme_enable(array($theme));
  config_set('system.core', 'theme_default', $theme);

  // Use Panopoly's logo with Bartik. Backdrop keeps one site-wide logo
  // setting (system.core) instead of D7's per-theme logo_path.
  if ($theme == 'bartik') {
    $site_config = config('system.core');
    $site_config->set('site_logo_theme', FALSE);
    $site_config->set('site_logo_path', backdrop_get_path('module', 'panopoly_theme') . '/images/panopoly_icon_theme.png');
    $site_config->save();
  }

  // Flush theme caches so things are right.
  system_rebuild_theme_data();
  backdrop_theme_rebuild();
}
