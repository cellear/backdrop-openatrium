<?php
/**
 * @file
 * Hooks provided by og_variables.
 */

/**
 * Declares variables that groups can override.
 *
 * Replaces D7 hook_variable_info() for per-group use. Keep the D7 variable
 * name as the key so oa_variable_get()/variable_realm_get() callers and
 * stored data keep working.
 *
 * @return array
 *   Keyed by variable name. Each item may have:
 *   - title, description: For the per-group form.
 *   - type: string (default), text, boolean, number, select or array.
 *   - options: For 'select'.
 *   - element: Extra Form API properties merged into the form element.
 *   - config, key: Config file and key holding the site-wide value (key
 *     defaults to the variable name). Without them the site-wide value is
 *     the declared default.
 *   - default: Used when neither group nor site has a value.
 */
function hook_og_variables_info() {
  $info['oa_layouts_minipanel_header'] = array(
    'title' => t('Minipanel for Header'),
    'type' => 'string',
    'config' => 'oa_layouts.settings',
    'key' => 'minipanel_header',
    'default' => 'oa_toolbar_panel',
  );
  return $info;
}

/**
 * Alters the declared variables.
 */
function hook_og_variables_info_alter(array &$info) {
}

/**
 * Acts after a group override was set or deleted.
 *
 * @param string|null $name
 *   The variable name; NULL when all of a group's overrides were deleted.
 * @param mixed $value
 *   The new value, or NULL on delete.
 */
function hook_og_variables_update($name, $value, $group_type, $gid) {
}
