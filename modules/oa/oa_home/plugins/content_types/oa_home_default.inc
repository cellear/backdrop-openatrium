<?php

/**
 * @file
 * Provides a panels pane that shows the default home page
 * This is a simple pane that just renders a tpl template that
 * you can override in your own theme
 */

$plugin = array(
  'title' => t('Default Home Panel'),
  'description' => t('A panel displays the default Open Atrium home page.'),
  'single' => TRUE,
  'category' => array(t('OA Admin'), -9),
  'edit form' => 'oa_home_default_edit_form',
  'render callback' => 'oa_home_default_render',
);


/**
 * Render callback for the panel.
 */
function oa_home_default_render($subtype, $conf, $args, $context = NULL) {
  global $user;
  if (!empty($conf)) {
    // $conf is empty during popup previews, so don't load css
    backdrop_add_css(backdrop_get_path('module', 'oa_home') . '/oa_home_default.css');
    // Add any brand-specific styling.
    module_invoke_all('oa_core_brand');
  }
  $block = new stdClass();
  $block->title = '';
  $vars = array();
  if (!$user->uid) {
    // Backdrop port: no block_load()/_block_render_blocks(); render the
    // user login block's content with its subject, as D7's block did.
    $login_block = module_invoke('user', 'block_view', 'login');
    if (!empty($login_block['content'])) {
      $vars['login'] = array(
        '#prefix' => '<div id="block-user-login" class="block block-user">',
        '#suffix' => '</div>',
        'subject' => array(
          '#markup' => '<h2 class="block-title">' . check_plain($login_block['subject']) . '</h2>',
        ),
        'content' => array(
          '#prefix' => '<div class="content">',
          '#suffix' => '</div>',
          'form' => $login_block['content'],
        ),
      );
    }
  }
  else {
    $user_record = user_load($user->uid);
    $name = oa_core_realname($user_record);
    $vars['username'] = $name;
  }
  $block->content = theme('oa_home_default', $vars);
  oa_core_body_classes('oa-home');
  return $block;
}


/**
 * Edit form for the panel.
 */
function oa_home_default_edit_form($form, &$form_state) {
  return $form;
}
