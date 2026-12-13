<?php
/**
 * @file
 * Code for Theme functions for OpenAtrium favorites widgets
 */


/**
 * Implements hook_theme()
 */
function oa_favorites_theme() {
  return array(
    'oa_favorites_favorites_button' => array(
      'template'  => 'oa-favorites-favorites-button',
      // Drupal 7 declared D6-style 'arguments', which D7 ignored.
      'variables' => array(
        'title' => NULL,
        'spaces_favorite' => NULL,
        'oa_toolbar_btn_class' => '',
      ),
      'path' => backdrop_get_path('module', 'oa_favorites') . '/templates',
    ),
  );
}
