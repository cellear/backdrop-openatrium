<?php

/**
 * @file
 * Provides Color integration on behalf of taxonomy.module.
 */

/**
 * Implements hook_colors_info().
 */
function taxonomy_colors_info() {
  return array(
    'taxonomy_term' => array(
      'title' => 'Taxonomy term',
      'short_description' => t('Enable this vocabulary'),
      'long_description' => t('Colors on a per-taxonomy basis. After enabling a vocabulary, you can set colors for individual taxonomy terms below.'),
      'function' => '_colors_taxonomy_term_callback',
      'multiple_function' => 'taxonomy_get_vocabularies',
    ),
  );
}

/**
 * Wrapper around taxonomy_get_tree().
 *
 * @param string $vid
 *   The vocabulary machine name (Backdrop vocabularies have no numeric ID).
 *
 * @return array
 *  An array keyed by term ID, containing the term name.
 */
function _colors_taxonomy_term_callback($vid) {
  $terms = array();
  foreach (taxonomy_get_tree($vid) as $term) {
    $terms[$term->tid] = $term->name;
  }
  return $terms;
}

/**
 * Implements hook_colors_classes().
 */
function taxonomy_colors_classes($entity) {
  if (!colors_variable_get('colors_taxonomy_term_enabled', FALSE)) {
    return array();
  }

  list($entity_type, $bundle) = colors_entity_type_bundle($entity);
  if (!$entity_type || !$bundle) {
    return array();
  }
  $field_info = field_info_fields();
  $tids = array();
  foreach (array_keys(field_info_instances($entity_type, $bundle)) as $key) {
    if (empty($entity->{$key}) || !is_array($entity->{$key})) {
      continue;
    }
    foreach ($entity->{$key} as $language => $term) {
      if (!is_array($term)) {
        continue;
      }
      foreach ($term as $content) {
        if (isset($content['tid'])) {
          $tids[] = $content['tid'];
        }
        // support entityreference to taxonomy terms
        elseif (isset($content['target_id']) && isset($field_info[$key]) &&
          ($field_info[$key]['type'] == 'entityreference') &&
          ($field_info[$key]['settings']['target_type'] == 'taxonomy_term')) {
          $tids[] = $content['target_id'];
        }
      }
    }
  }

  $class_names = array();
  foreach (taxonomy_get_vocabularies() as $vid => $vocab) {
    if (colors_variable_get('colors_taxonomy_term_' . $vid . '_enabled', FALSE)) {
      // If enabled, get all the terms in the taxonomy.
      foreach (taxonomy_get_tree($vid) as $term) {
        if (in_array($term->tid, $tids)) {
          $class_names[] = 'colors-taxonomy-term-' . $term->tid;
        }
      }
    }
  }
  return $class_names;
}
