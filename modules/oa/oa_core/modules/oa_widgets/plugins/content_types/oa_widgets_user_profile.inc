<?php

/**
 * @file
 * Provides a panels pane that shows user information.
 */

$plugin = array(
  'title' => t('User Profile'),
  'description' => t('A small panel containing a user\'s name, picture, and links to user functionality.'),
  'single' => TRUE,
  'category' => array(t('Open Atrium'), -9),
  'edit form' => 'oa_widgets_user_profile_edit_form',
  'render callback' => 'oa_widgets_user_profile_render',
);


/**
 * Render callback for the panel.
 */
function oa_widgets_user_profile_render($subtype, $conf, $args, $context = NULL) {
  $block = new stdClass();
  $block->title = '';

  // Backdrop port: D7 also called oa_toolbar's
  // template_preprocess_oa_user_badge() here and discarded the result. The
  // user details come from oa_users (P2 task 5); without it the pane is
  // empty. D7 also overwrote the global $user with user_load().
  global $user;
  if ($user->uid && function_exists('oa_users_build_user_details')) {
    $account = user_load($user->uid);
    $vars = oa_users_build_user_details($account, 'oa_medium_thumbnail');
    $block->content = theme('oa_widgets_user_profile', $vars);
  }
  return $block;
}


/**
 * Edit form for the panel.
 */
function oa_widgets_user_profile_edit_form($form, &$form_state) {
  return $form;
}
