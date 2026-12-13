<?php
/**
 * @file
 * D7 file_entity views_handler_filter_schema_type.
 */

/**
 * Filter by the file's stream wrapper scheme (public, private, ...).
 *
 * @ingroup views_filter_handlers
 */
class views_handler_filter_file_entity_schema_type extends views_handler_filter_in_operator {

  function get_value_options() {
    if (!isset($this->value_options)) {
      $this->value_title = t('File Schema types');
      $options = array();
      foreach (file_get_stream_wrappers(STREAM_WRAPPERS_VISIBLE) as $type => $info) {
        $options[$type] = t($info['name']);
      }
      asort($options);
      $this->value_options = $options;
    }
  }

  function op_simple() {
    if (empty($this->value)) {
      return;
    }
    $this->ensure_my_table();
    $field = "$this->table_alias.uri";
    $not_in = $this->operator == 'not in';
    $condition = $not_in ? db_and() : db_or();
    foreach ($this->value as $scheme) {
      $condition->condition($field, db_like($scheme) . '://%', $not_in ? 'NOT LIKE' : 'LIKE');
    }
    $this->query->add_where($this->options['group'], $condition);
  }
}
