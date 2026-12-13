<?php
/**
 * @file
 * Helper functions for the OA basetheme.
 */

/**
 * Returns Bootstrap panel classes.
 */
function _oa_basetheme_get_bootstrap_panel_classes() {
  return array(
    'panel-default',
    'panel-primary',
    'panel-success',
    'panel-info',
    'panel-warning',
    'panel-danger'
  );
}

/**
 * Returns the current active theme.
 */
function _oa_basetheme_current_theme() {
  global $theme;
  return $theme ? $theme : config_get('system.core', 'theme_default');
}

/**
 * Returns a setting from Backdrop config, with a default.
 *
 * Stands in for D7 variable_get()/variable_get_value() of settings owned by
 * Open Atrium modules that are not ported yet (oa_layouts, oa_core). The
 * config file and key names are the expected names after their port.
 */
function _oa_basetheme_setting($config_file, $key, $default) {
  $value = config_get($config_file, $key);
  return isset($value) ? $value : $default;
}

/**
 * Returns TRUE when the current page is rendered by Page Manager.
 */
function _oa_basetheme_is_panel_page() {
  return module_exists('page_manager') && function_exists('page_manager_get_current_page') && count((array) page_manager_get_current_page());
}

/**
 * Returns a menu built for rendering as a dropdown menu.
 */
function _oa_basetheme_dropdown_menu_tree($menu_name, $options = array()) {
  $menu_tree = menu_build_tree($menu_name, $options);
  $element = menu_tree_output($menu_tree);
  $element['#theme_wrappers'] = array();
  foreach (element_children($element) as $mlid) {
    _oa_basetheme_dropdown_menu_link_process($element[$mlid]);
  }
  return $element;
}

/**
 * Suggest the the menu link to render with a dropdown.
 */
function _oa_basetheme_dropdown_menu_link_process(&$element) {
  //$element['theme_hook_suggestion'] = 'menu_link__dropdown';
  $element['#theme'] = 'menu_link__dropdown';
  if (!empty($element['#below'])) {
    foreach (element_children($element['#below']) as $mlid) {
      _oa_basetheme_dropdown_menu_link_process($element['#below'][$mlid]);
    }
  }
}

/**
 * Returns a theme's colorizer.css with its default color scheme applied.
 *
 * colorizer.css is a template with @name placeholders and colorizer.inc
 * defines the schemes (the colorizer module's format). Used when the
 * colorizer module is not enabled. Looks in the theme, then its base themes.
 *
 * @param string $theme_name
 *   The theme to build the CSS for.
 *
 * @return string
 *   The CSS, or '' if the theme has no colorizer files.
 */
function _oa_basetheme_default_colorizer_css($theme_name) {
  $cache = &backdrop_static(__FUNCTION__, array());
  if (isset($cache[$theme_name])) {
    return $cache[$theme_name];
  }
  $cache[$theme_name] = '';

  $themes = list_themes();
  $candidates = array($theme_name);
  if (isset($themes[$theme_name]->base_themes)) {
    $candidates = array_merge($candidates, array_reverse(array_keys($themes[$theme_name]->base_themes)));
  }
  foreach ($candidates as $name) {
    $path = backdrop_get_path('theme', $name);
    if (!$path || !file_exists("$path/colorizer.inc") || !file_exists("$path/assets/css/colorizer.css")) {
      continue;
    }
    $info = array();
    include "$path/colorizer.inc";
    if (empty($info['schemes']['default']['colors'])) {
      continue;
    }
    $colors = $info['schemes']['default']['colors'];
    // Replace longer names first: @sidebar is a prefix of @sidebartopbg.
    uksort($colors, function ($a, $b) {
      return strlen($b) - strlen($a);
    });
    $replacements = array();
    foreach ($colors as $key => $value) {
      $replacements['@' . $key] = $value;
    }
    $css = strtr(file_get_contents("$path/assets/css/colorizer.css"), $replacements);
    // Drop declarations whose color the scheme doesn't define.
    $css = preg_replace('/^[^\n{}]*@[a-z]+[^\n{}]*;\s*$/m', '', $css);
    $cache[$theme_name] = $css;
    break;
  }
  return $cache[$theme_name];
}
