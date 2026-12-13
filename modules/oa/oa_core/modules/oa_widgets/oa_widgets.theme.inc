<?php
/**
 * @file
 * Code for Theme functions for OpenAtrium widgets
 */


/**
 * Implements hook_theme()
 */
function oa_widgets_theme() {
  return array(
    'oa_widgets_content_visibility' => array(
      'template'  => 'oa-widgets-content-visibility',
      'variables' => array(
        'public' => NULL,
        'published' => TRUE,
        'archived' => FALSE,
        'title' => '',
        'accessors' => array(),
        'space_public_in_private' => FALSE,
        'oa_toolbar_btn_class' => '',
        'direction' => '',
        'links'  => array(),
      ),
      'path' => backdrop_get_path('module', 'oa_widgets') . '/templates',
    ),
    'oa_widgets_user_profile' => array(
      'template'  => 'oa-widgets-user-profile',
      'variables' => array(
        'picture' => '',
        'realname' => '',
        'name' => '',
        'links'  => array(),
      ),
      'path' => backdrop_get_path('module', 'oa_widgets') . '/templates',
    ),
    'oa_widgets_visibility_toolbar' => array(
      'template'  => 'oa-widgets-visibility-toolbar',
      'variables' => array(
        'public' => NULL,
        'published' => TRUE,
        'archived' => FALSE,
        'title' => '',
        'accessors' => array(),
        'space_public_in_private' => FALSE,
        'oa_toolbar_btn_class' => '',
        'direction' => '',
        'links'  => array(),
      ),
      'path' => backdrop_get_path('module', 'oa_widgets') . '/templates',
    ),
  );
}
