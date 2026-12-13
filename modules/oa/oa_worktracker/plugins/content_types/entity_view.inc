<?php

/**
 * @file
 * "Rendered entity" pane (entity_view).
 *
 * Backdrop port of Drupal 7 Entity API's ctools/content_types/entity_view.inc:
 * the Task Panelizer defaults use it, and Backdrop has no Entity API module.
 * Backdrop core's entity_view() renders a single entity.
 */

$plugin = array(
  'title' => t('Rendered entity'),
  'defaults' => array('view_mode' => 'full'),
  'content type' => 'oa_worktracker_entity_view_content_type_info',
);

/**
 * Get the entity content type info.
 */
function oa_worktracker_entity_view_content_type_info($entity_type) {
  $types = oa_worktracker_entity_view_content_type_content_types();
  if (isset($types[$entity_type])) {
    return $types[$entity_type];
  }
}

/**
 * Implements hook_PLUGIN_content_type_content_types().
 *
 * Rendered entity use entity types machine name as subtype name.
 */
function oa_worktracker_entity_view_content_type_content_types() {
  $types = array();
  foreach (entity_get_info() as $entity_type => $info) {
    // Drupal 7 checked entity_type_supports($entity_type, 'view').
    if (!empty($info['view modes'])) {
      $types[$entity_type] = array(
        'title' => t('Rendered @entity_type', array('@entity_type' => $info['label'])),
        'category' => t('Entity'),
        'required context' => new ctools_context_required(t('Entity'), $entity_type),
      );
    }
  }
  return $types;
}

/**
 * Returns an edit form for a entity.
 */
function oa_worktracker_entity_view_content_type_edit_form($form, &$form_state) {
  $conf = $form_state['conf'];
  $entity_type = $form_state['subtype_name'];
  $entity_info = entity_get_info($entity_type);

  $options = array();
  if (!empty($entity_info['view modes'])) {
    foreach ($entity_info['view modes'] as $mode => $settings) {
      $options[$mode] = $settings['label'];
    }
  }

  if (count($options) > 1) {
    $form['view_mode'] = array(
      '#type' => 'select',
      '#options' => $options,
      '#title' => t('View mode'),
      '#default_value' => $conf['view_mode'],
    );
  }
  else {
    $form['view_mode_info'] = array(
      '#type' => 'item',
      '#title' => t('View mode'),
      '#description' => t('Only one view mode is available for this entity type.'),
      '#markup' => $options ? current($options) : t('Default'),
    );
    $form['view_mode'] = array(
      '#type' => 'value',
      '#value' => $options ? key($options) : 'default',
    );
  }

  return $form;
}

/**
 * Save selected view mode.
 */
function oa_worktracker_entity_view_content_type_edit_form_submit(&$form, &$form_state) {
  if (isset($form_state['values']['view_mode'])) {
    $form_state['conf']['view_mode'] = $form_state['values']['view_mode'];
  }
}

/**
 * Implements hook_PLUGIN_content_type_render().
 */
function oa_worktracker_entity_view_content_type_render($entity_type, $conf, $panel_args, $context) {
  if (empty($context) || $context->empty || !is_object($context->data)) {
    return;
  }
  $entity = $context->data;
  list($entity_id) = entity_extract_ids($entity_type, $entity);
  // Reload, as Drupal 7 did (the context may hold a partial object).
  $entities = entity_load($entity_type, array($entity_id));
  if (empty($entities[$entity_id])) {
    return;
  }
  $block = new stdClass();
  $block->module = 'entity';
  $block->delta = $entity_type . '-' . str_replace('-', '_', $conf['view_mode']);
  $block->content = entity_view($entities[$entity_id], $conf['view_mode']);
  return $block;
}

/**
 * Implements hook_PLUGIN_content_type_admin_title().
 */
function oa_worktracker_entity_view_content_type_admin_title($entity_type, $conf, $contexts) {
  $entity_info = entity_get_info($entity_type);
  $view_mode = $conf['view_mode'];
  if (isset($entity_info['view modes'][$view_mode])) {
    $view_mode = $entity_info['view modes'][$view_mode]['label'];
  }
  return t('Rendered @entity_type using view mode "@view_mode"', array('@entity_type' => $entity_info['label'], '@view_mode' => $view_mode));
}
