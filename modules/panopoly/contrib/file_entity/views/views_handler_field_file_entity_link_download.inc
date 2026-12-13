<?php
/**
 * @file
 * D7 file_entity views_handler_field_file_link_download.
 */

/**
 * Field handler to present a link to download the file.
 *
 * @ingroup views_field_handlers
 */
class views_handler_field_file_entity_link_download extends views_handler_field_file_entity_link {

  /**
   * Renders the link.
   */
  function render_link($file, $values) {
    if (!file_access('download', $file)) {
      return;
    }
    $this->options['alter']['make_link'] = TRUE;
    $uri = file_download_uri($file);
    $this->options['alter']['path'] = $uri['path'];
    $this->options['alter'] = backdrop_array_merge_deep($this->options['alter'], $uri['options']);
    $text = !empty($this->options['text']) ? $this->options['text'] : t('Download');
    return $text;
  }
}
