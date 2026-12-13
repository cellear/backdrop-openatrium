<?php
/**
 * @file
 * Theme settings.
 */

/**
 * Implements hook_form_system_theme_settings_alter().
 */
function oa_theme_form_system_theme_settings_alter(&$form, &$form_state) {
  // Ensure this include file is loaded when the form is rebuilt from the cache.
  $form_state['build_info']['files']['form'] = backdrop_get_path('theme', 'oa_theme') . '/theme-settings.php';

  // Add theme settings here.
  $form['oa_theme_theme_settings'] = array(
    '#title' => t('Theme Settings'),
    '#type' => 'fieldset',
  );

  // Copyright.
  $copyright = theme_get_setting('copyright', 'oa_theme');
  $form['oa_theme_theme_settings']['copyright'] = array(
    '#title' => t('Copyright'),
    '#type' => 'text_format',
    '#format' => !empty($copyright['format']) ? $copyright['format'] : NULL,
    '#default_value' => !empty($copyright['value']) ? $copyright['value'] : t('Backdrop CMS is open source software.'),
  );

  return $form;
}
