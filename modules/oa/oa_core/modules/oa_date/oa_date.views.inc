<?php

/**
 * @file
 * Provides views-specific functionality to oa_date.
 */

/**
 * Implements hook_views_data_alter().
 *
 * Replaces default handlers with custom handlers. (D7's hook_views_handlers()
 * registration is replaced by hook_autoload_info() in oa_date.module.)
 */
function oa_date_views_data_alter(&$data) {
  foreach ($data as $table => $data_table) {
    if (!is_array($data_table)) {
      continue;
    }
    foreach ($data_table as $field => $data_field) {
      if (!empty($data_field['field']['handler']) && $data_field['field']['handler'] === 'views_handler_field_date') {
        $data[$table][$field]['field']['handler'] = 'oa_date_handler_field_date';
      }
    }
  }
}
