<?php

/**
 * @file
 * Provides common routines and declarations for Fasttoggle.
 */

/**
 * Displays the current state of a setting (e.g. "published", "active").
 */
define('FASTTOGGLE_LABEL_STATUS', 0x0000);

/**
 * Displays the action that will be performed (e.g. "unpublish", "block").
 */
define('FASTTOGGLE_LABEL_ACTION', 0x0001);

/**
 * Read custom strings from settings.php
 */
define('FASTTOGGLE_LABEL_CUSTOM', 0x0002);

/**
 * Return a link in the resulting HTML format.
 */
define('FASTTOGGLE_FORMAT_HTML', 0x0000);

/**
 * Return a link as the structure passed to l().
 */
define('FASTTOGGLE_FORMAT_LINK_ARRAY', 0x0001);

/**
 * Return a link as the structure for a form build.
 */
define('FASTTOGGLE_FORMAT_FORM', 0x0002);

/**
 * Reads a Fasttoggle setting.
 *
 * D7 Fasttoggle kept its settings in many variables whose names are built at
 * runtime (e.g. fasttoggle_comment_status_settings,
 * fasttoggle_add_to_node_links_node_article). The Backdrop port keeps the same
 * names as keys of the fasttoggle.settings config file.
 *
 * @param string $name
 *   The D7 variable name.
 * @param mixed $default
 *   Returned when the setting is not set.
 */
function fasttoggle_variable_get($name, $default = NULL) {
  $value = config_get('fasttoggle.settings', $name);
  return isset($value) ? $value : $default;
}

/**
 * Saves a Fasttoggle setting. See fasttoggle_variable_get().
 */
function fasttoggle_variable_set($name, $value) {
  config_set('fasttoggle.settings', $name, $value);
}

/**
 * Deletes a Fasttoggle setting. See fasttoggle_variable_get().
 */
function fasttoggle_variable_del($name) {
  config_clear('fasttoggle.settings', $name);
}
