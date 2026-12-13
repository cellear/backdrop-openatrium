<?php
/**
 * @file
 * oa_files.features.inc
 *
 * Backdrop: Features is gone; these are the plain hooks it generated.
 */

/**
 * Implements hook_default_command_button().
 *
 * command_buttons creates the button on module enable
 * (command_buttons_defaults_rebuild() accepts the D7 entity_import() JSON).
 */
function oa_files_default_command_button() {
  $items = array();
  $items['add_file'] = '{
    "bundle" : "button",
    "name" : "add_file",
    "title" : "Add File",
    "language" : "und",
    "field_command_link" : { "und" : [
        { "url" : "oa-files\\/upload", "title" : "Add File", "attributes" : [] }
      ]
    },
    "field_link_icon" : { "und" : [ { "value" : "icon-upload" } ] }
  }';
  return $items;
}

/**
 * Implements hook_ctools_plugin_api().
 */
function oa_files_ctools_plugin_api($module = NULL, $api = NULL) {
  if ($module == "panelizer" && $api == "panelizer") {
    return array("version" => "1");
  }
}
