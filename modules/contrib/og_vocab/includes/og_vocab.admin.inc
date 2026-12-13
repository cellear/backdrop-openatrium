<?php

/**
 * @file
 * OG-vocab admin settings.
 */

/**
 * Admin form settings.
 */
function og_vocab_admin_settings($form, &$form_state) {
  $config = config('og_vocab.settings');
  $form['#config'] = 'og_vocab.settings';
  $form['term_page_access'] = array(
    '#type' => 'checkbox',
    '#title' => t('Term page access'),
    '#description' => t('When enabled, access to taxonomy/term/[tid] will be controlled by OG-vocab'),
    '#default_value' => $config->get('term_page_access'),
  );
  $form['allow_shared_vocabularies'] = array(
    '#type' => 'checkbox',
    '#title' => t('Allow groups to share vocabularies'),
    '#description' => t('When using the %og_vocab module this settings allow groups to share the same vocabularies. Note: Only enable this setting if you have a trusted permission setup. In certain setups shared vocabularies can be edited/deleted by all group administrator.', array('%og_vocab' => 'OG Vocabulary')),
    '#default_value' => $config->get('allow_shared_vocabularies'),
  );
  $form['#submit'][] = 'og_vocab_admin_settings_submit';
  return system_settings_form($form);
}

/**
 * Submit handler; Re-build the menu tree.
 *
 * @see og_vocab_menu_alter()
 */
function og_vocab_admin_settings_submit($form, &$form_state) {
  if ($form['term_page_access']['#default_value'] != $form_state['values']['term_page_access']) {
    // Rebuild the menu tree after the setting is saved.
    state_set('menu_rebuild_needed', TRUE);
  }
}
