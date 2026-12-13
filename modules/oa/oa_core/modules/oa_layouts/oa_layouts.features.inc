<?php
/**
 * @file
 * oa_layouts.features.inc
 *
 * Backdrop port: the Panelizer defaults moved to oa_core; strongarm
 * variables became config (config/oa_layouts.settings.json) or are set by
 * oa_core; the Footer menu is created in hook_install().
 */

/**
 * Implements hook_ctools_plugin_api().
 */
function oa_layouts_ctools_plugin_api($module = NULL, $api = NULL) {
  if ($module == "page_manager" && $api == "pages_default") {
    return array("version" => "1");
  }
  if ($module == "panels" && $api == "pipelines") {
    return array("version" => "1");
  }
  if ($module == "panels_mini" && $api == "panels_default") {
    return array("version" => "1");
  }
}
