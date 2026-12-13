<?php
/**
 * @file
 * A pane rendered by the default preview callback.
 */

$plugin = array(
  'title' => t('Magic rendered pane'),
  'description' => t('A rendered pane for testing.'),
  'category' => t('Magic'),
  // Multiple-subtype form: ctools copies only a fixed set of keys into the
  // subtype of a 'single' plugin, and the preview keys aren't among them.
  'content types' => array(
    'magic_rendered' => array(
      'title' => t('Magic rendered pane'),
      'description' => t('A rendered pane for testing.'),
      'category' => t('Magic'),
      'preview settings' => array('text' => 'Magic preview text'),
    ),
  ),
  'render callback' => 'panopoly_magic_test_magic_rendered_render',
  'edit form' => 'panopoly_magic_test_magic_rendered_content_type_edit_form',
  'defaults' => array('text' => 'Magic default text'),
);

function panopoly_magic_test_magic_rendered_render($subtype, $conf, $args, $context) {
  $block = new stdClass();
  $block->title = 'Magic rendered title';
  $block->content = '<p class="magic-rendered">' . check_plain($conf['text']) . '</p>';
  return $block;
}

function panopoly_magic_test_magic_rendered_content_type_edit_form($form, &$form_state) {
  $form['text'] = array(
    '#type' => 'textfield',
    '#title' => t('Text'),
    '#default_value' => $form_state['conf']['text'],
  );
  return $form;
}

function panopoly_magic_test_magic_rendered_content_type_edit_form_submit($form, &$form_state) {
  $form_state['conf']['text'] = $form_state['values']['text'];
}
