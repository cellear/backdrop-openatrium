<?php

/**
 * @file
 * Views plugin definitions.
 */

/**
 * Implements hook_views_plugins().
 */
function admin_views_views_plugins() {
  $path = backdrop_get_path('module', 'admin_views');

  $plugins = array(
    // This just tells Views our themes are elsewhere.
    'module' => 'views',
    'display' => array(
      'system' => array(
        'title' => t('System'),
        'help' => t('Display the view as replacement for an existing menu path.'),
        'path' => "$path/plugins",
        'handler' => 'views_plugin_display_system',
        'theme' => 'views_view',
        'uses hook menu' => TRUE,
        'use ajax' => TRUE,
        'use pager' => TRUE,
        'accept attachments' => TRUE,
        'admin' => t('System'),
      ),
    ),
    'access' => array(
      'menu' => array(
        'title' => t('(Deprecated) Menu system path'),
        'help' => t('This has been deprecated. <strong>DO NOT USE!</strong>'),
        'handler' => 'views_plugin_access_menu',
        'uses options' => FALSE,
        'path' => "$path/plugins",
      ),
    ),
  );

  return $plugins;
}
