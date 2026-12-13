<?php

/**
 * @file
 * OG vocab entityreference behavior handler.
 */

/**
 * OG vocab behavior handler.
 */
class OgVocabBehaviorHandler extends EntityReferenceBehaviorHandler {

  /**
   * {@inheritdoc}
   */
  public function access($field, $instance) {
    return $field['settings']['target_type'] == 'taxonomy_term' && $instance['widget']['type'] == 'og_vocab_complex';
  }

  /**
   * {@inheritdoc}
   */
  public function settingsForm($field, $instance) {
    $form = parent::settingsForm($field, $instance);
    if (!is_array($form)) {
      $form = array();
    }

    $settings = !empty($field['settings']['handler_settings']['behaviors']['og_vocab']) ? $field['settings']['handler_settings']['behaviors']['og_vocab'] : array();
    $settings += array(
      'use_context' => 'yes',
    );

    $form['use_context'] = array(
      '#type' => 'select',
      '#title' => t('Use context'),
      '#required' => TRUE,
      '#options' => array(
        'force' => t('Hide widget if no context found'),
        'yes' => t('Use if possible'),
        'no' => t('Do not use'),
      ),
      '#description' => t('Should the OG vocabularies appear according to OG context. Depends on OG-context module.'),
      '#default_value' => $settings['use_context'],
    );
    return $form;
  }

  /**
   * {@inheritdoc}
   */
  public function is_empty_alter(&$empty, $item, $field) {
    if (!empty($item['target_id']) && $item['target_id'] == 'autocreate') {
      $empty = FALSE;
    }
  }

  /**
   * {@inheritdoc}
   *
   * Create the terms typed into an autocomplete (tags) sub-widget.
   */
  public function presave($entity_type, $entity, $field, $instance, $langcode, &$items) {
    foreach ($items as $delta => $item) {
      if (isset($item['target_id']) && $item['target_id'] === 'autocreate') {
        $term = entity_create('taxonomy_term', array(
          'name' => $item['name'],
          'vocabulary' => $item['vocabulary'],
        ));
        $term->save();
        $items[$delta] = array('target_id' => $term->tid);
      }
    }
  }

}
