<?php

/**
 * @file
 * Provides Color integration on behalf of og.module.
 */

/**
 * Implements hook_colors_info().
 */
function og_colors_info() {
  return array(
    'og' => array(
      'title' => 'Organic groups',
      'short_description' => t('Enable colors for organic groups'),
      'long_description' => t('Colors for organic groups. If enabled, you may set colors for each node type below.'),
      'function' => '_colors_og_callback',
    ),
  );
}

/**
 * Generates classes based on both entity_type and eid
 *
 * @return array
 *   An array keyed by group ID, containing the group label.
 */
function _colors_og_callback() {
  $groups = array();
  foreach (og_get_all_group_entity() as $entity_type => $label) {
    $entities = og_get_all_group($entity_type);
    foreach (entity_load_multiple($entity_type, $entities) as $id => $entity) {
      $groups[$entity_type . '_' . $id] = $entity->label();
    }
  }
  return $groups;
}

/**
 * Implements hook_colors_classes().
 *
 * Provide colors per og type.
 */
function og_colors_classes($entity) {
  $class_names = array();
  if (colors_variable_get('colors_og_enabled', FALSE)) {
    list($entity_type) = colors_entity_type_bundle($entity);
    list($id) = entity_extract_ids($entity_type, $entity);
    if (!empty($id)) {
      // og_get_entity_groups() returns group IDs keyed by group entity type.
      // D7 built the class from the member's entity type, which matches
      // _colors_og_callback() (keyed by group type) only for node groups;
      // use the group type, in the class form colors_build_css() writes.
      foreach (og_get_entity_groups($entity_type, $entity) as $group_type => $gids) {
        foreach ($gids as $gid) {
          $class_names[] = 'colors-og-' . $group_type . '-' . $gid;
        }
      }
    }
  }
  return $class_names;
}
