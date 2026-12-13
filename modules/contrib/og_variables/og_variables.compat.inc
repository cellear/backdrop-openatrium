<?php
/**
 * @file
 * D7 Variable module API names, mapped onto og_variables.
 *
 * Open Atrium code calls variable_realm_get('og', 'node_123', ...),
 * variable_store_list_all() and variable_get_value(). Decision 5 of the port
 * plan drops the Variable module, so these thin wrappers keep those calls
 * working. Only the 'og' realm is supported: other realms read and write the
 * site-wide value. Each function is skipped if something else defines it.
 */

/**
 * Splits a D7 og realm key ('node_123') into array(group_type, gid).
 */
function _og_variables_parse_realm_key($key) {
  $pos = strrpos((string) $key, '_');
  if ($pos === FALSE) {
    return array('node', (int) $key);
  }
  return array(substr($key, 0, $pos), (int) substr($key, $pos + 1));
}

if (!function_exists('variable_realm_get')) {
  /**
   * D7 variable_realm_get(): a variable's value in a realm.
   */
  function variable_realm_get($realm, $key, $name = NULL, $default = NULL) {
    if ($realm != 'og') {
      return isset($name) ? og_variables_get_global($name, $default) : array();
    }
    list($group_type, $gid) = _og_variables_parse_realm_key($key);
    if (!isset($name)) {
      return og_variables_list($gid, $group_type, TRUE);
    }
    return og_variables_get($name, $default, $gid, $group_type);
  }
}

if (!function_exists('variable_realm_set')) {
  /**
   * D7 variable_realm_set(): sets a variable in a realm.
   */
  function variable_realm_set($realm, $key, $name, $value, $rebuild = TRUE) {
    if ($realm == 'og') {
      list($group_type, $gid) = _og_variables_parse_realm_key($key);
      og_variables_set($name, $value, $gid, $group_type);
    }
  }
}

if (!function_exists('variable_realm_del')) {
  /**
   * D7 variable_realm_del(): deletes a variable from a realm.
   */
  function variable_realm_del($realm, $key, $name, $rebuild = TRUE) {
    if ($realm == 'og') {
      list($group_type, $gid) = _og_variables_parse_realm_key($key);
      og_variables_del($name, $gid, $group_type);
    }
  }
}

if (!function_exists('variable_store_list_all')) {
  /**
   * D7 variable_store_list_all(): names stored for a realm key (own only).
   */
  function variable_store_list_all($realm, $key) {
    if ($realm != 'og') {
      return array();
    }
    list($group_type, $gid) = _og_variables_parse_realm_key($key);
    return array_keys(og_variables_load($group_type, $gid));
  }
}

if (!function_exists('variable_get_value')) {
  /**
   * D7 variable_get_value(): value in the current context (group, if any).
   */
  function variable_get_value($name, $options = array()) {
    $options = (array) $options;
    $default = NULL;
    if (isset($options['default'])) {
      $default = $options['default'];
    }
    elseif (isset($options['defaults'])) {
      // oa_basetheme passes 'defaults'.
      $default = $options['defaults'];
    }
    return og_variables_get($name, $default);
  }
}

if (!function_exists('variable_set_value')) {
  /**
   * D7 variable_set_value(): sets the site-wide value of a mapped variable.
   */
  function variable_set_value($name, $value, $options = array()) {
    $info = og_variables_get_info($name);
    if (!empty($info['config'])) {
      config_set($info['config'], $info['key'], $value);
    }
  }
}

if (!function_exists('variable_cache_clear')) {
  /**
   * D7 variable_cache_clear().
   */
  function variable_cache_clear() {
    backdrop_static_reset('og_variables_get_info');
    og_variables_reset();
  }
}
