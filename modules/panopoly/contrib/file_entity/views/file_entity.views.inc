<?php
/**
 * @file
 * Views integration: the D7 file_entity fields core lacks.
 */

/**
 * Implements hook_views_data_alter().
 */
function file_entity_views_data_alter(&$data) {
  $data['file_managed']['schema_type'] = array(
    'title' => t('Schema type'),
    'help' => t('Filter files by schema, such as public or private.'),
    'filter' => array(
      'handler' => 'views_handler_filter_file_entity_schema_type',
    ),
  );
  $data['file_managed']['link'] = array(
    'title' => t('Link'),
    'help' => t('Provide a simple link to the file entity.'),
    'field' => array(
      'handler' => 'views_handler_field_file_entity_link',
      'real field' => 'fid',
      'additional fields' => array('fid'),
    ),
  );
  $data['file_managed']['download'] = array(
    'title' => t('Download link'),
    'help' => t('Provide a simple link to download the file entity.'),
    'field' => array(
      'handler' => 'views_handler_field_file_entity_link_download',
      'real field' => 'fid',
      'additional fields' => array('fid'),
    ),
  );
  $data['file_managed']['usage'] = array(
    'title' => t('Usage link'),
    'help' => t('Provide a simple link to view the usage of the file entity.'),
    'field' => array(
      'handler' => 'views_handler_field_file_entity_link_usage',
      'click sortable' => TRUE,
      'real field' => 'fid',
      'additional fields' => array('fid'),
    ),
    'sort' => array(
      'handler' => 'views_handler_sort',
    ),
  );
}
