<?php
/**
 * @file
 * Theme functions for Open Atrium Basetheme (Backdrop port).
 *
 * Backdrop differences from the Drupal 7 theme (see PORTING.md):
 * - Backdrop's page.tpl.php is D7's html.tpl.php; the page body is rendered
 *   by a layout (Layout module), so D7 template_preprocess_html() work is done
 *   in oa_basetheme_preprocess_page() and the D7 page.tpl.php chrome (navbar,
 *   toolbar mini panel, space banner and menu, footer mini panel) moved to
 *   header.tpl.php and oa_basetheme_preprocess_layout().
 * - Bootstrap 3 JS is shipped in assets/vendor/bootstrap instead of loading it
 *   from a CDN when bootstrap_library is absent.
 */

// Include all files from the includes directory.
$includes_path = dirname(__FILE__) . '/includes/*.inc';
foreach (glob($includes_path) as $filename) {
  require_once dirname(__FILE__) . '/includes/' . basename($filename);
}

/**
 * Implements hook_css_alter().
 *
 * Changes the jQuery UI theme to a Bootstrap-like theme
 * from http://addyosmani.github.io/jquery-ui-bootstrap/
 */
function oa_basetheme_css_alter(&$css) {
  // Unset some panopoly css.
  if (module_exists('panopoly_admin')) {
    $panopoly_admin_path = backdrop_get_path('module', 'panopoly_admin');
    unset($css[$panopoly_admin_path . '/panopoly-admin.css']);
  }

  if (module_exists('panopoly_magic')) {
    $panopoly_magic_path = backdrop_get_path('module', 'panopoly_magic');
    unset($css[$panopoly_magic_path . '/css/panopoly-modal.css']);
  }

  // Add a custom jQuery UI theme.
  if (isset($css['core/misc/ui/jquery.ui.theme.css'])) {
    $css['core/misc/ui/jquery.ui.theme.css']['data'] =
      backdrop_get_path('theme', 'oa_basetheme') . '/assets/vendor/jqueryui/jquery-ui-1.10.0.custom.css';
  }
}

/**
 * Implements hook_js_alter().
 */
function oa_basetheme_js_alter(&$javascript) {
  $theme_path = backdrop_get_path('theme', 'oa_basetheme');

  // Add oa_basetheme-modal when required.
  if (module_exists('ctools')) {
    $ctools_modal = backdrop_get_path('module', 'ctools') . '/js/modal.js';
    $oa_basetheme_modal = $theme_path . '/assets/js/oa_basetheme.modal.js';
    if (!empty($javascript[$ctools_modal]) && empty($javascript[$oa_basetheme_modal])) {
      $javascript[$oa_basetheme_modal] = array_merge(
        backdrop_js_defaults(), array('group' => JS_THEME, 'data' => $oa_basetheme_modal));
    }
  }

  // Add oa_basetheme-field-slideshow when required.
  if (module_exists('field_slideshow')) {
    $field_slideshow = backdrop_get_path('module', 'field_slideshow') . '/field_slideshow.js';
    $oa_basetheme_field_slideshow = $theme_path . '/assets/js/oa_basetheme.slideshow.js';
    if (!empty($javascript[$field_slideshow]) && empty($javascript[$oa_basetheme_field_slideshow])) {
      $javascript[$oa_basetheme_field_slideshow] = array_merge(
        backdrop_js_defaults(), array('group' => JS_THEME, 'data' => $oa_basetheme_field_slideshow));
    }
  }

  // Add oa_basetheme-progress when required.
  $progress = 'core/misc/progress.js';
  $oa_basetheme_progress = $theme_path . '/assets/js/oa_basetheme.progress.js';
  if (!empty($javascript[$progress]) && empty($javascript[$oa_basetheme_progress])) {
    $javascript[$oa_basetheme_progress] = array_merge(
      backdrop_js_defaults(), array('group' => JS_THEME, 'data' => $oa_basetheme_progress));
  }
}

/**
 * Implements hook_module_implements_alter().
 *
 * Remove panopoly_core which uses this alter to set its own jquery_ui theme.
 * Should be done in a theme layer, not in panopoly_core.
 */
function oa_basetheme_module_implements_alter(&$implementations, $hook) {
  if ($hook == 'element_info_alter') {
    unset($implementations['panopoly_core']);
  }
}

/**
 * Implements hook_ctools_plugin_post_alter().
 */
function oa_basetheme_ctools_plugin_post_alter(&$plugin, &$info) {
  // Fix Panopoly bryant_flipped_flipped.inc filename.
  if ($info['type'] == 'layouts' && $plugin['module'] == 'panopoly_theme') {
    if (isset($plugin['theme']) && strpos($plugin['theme'], 'bryant_flipped') !== FALSE) {
      if (isset($plugin['file']) && strpos($plugin['file'], 'flipped_flipped') !== FALSE) {
        $plugin['file'] = str_replace('flipped_flipped', 'flipped', $plugin['file']);
      }
    }
  }
}

/**
 * Implements template_preprocess_page().
 *
 * Backdrop's page.tpl.php is the HTML document (D7 html.tpl.php), so this
 * holds the D7 oa_basetheme_preprocess_html() code.
 */
function oa_basetheme_preprocess_page(&$variables) {
  // Bootstrap 3 JS. Use bootstrap_library's copy when that module is enabled,
  // otherwise the copy shipped with this theme (D7 loaded it from a CDN). It
  // must load after jQuery but before jQuery UI, whose button/tooltip plugins
  // it would otherwise replace.
  if (!module_exists('bootstrap_library')) {
    $weight = -1;
    $jquery_ui_library = backdrop_get_library('system', 'ui');
    if (!empty($jquery_ui_library['js'])) {
      $jquery_ui_js = reset($jquery_ui_library['js']);
      if (isset($jquery_ui_js['weight'])) {
        $weight = $jquery_ui_js['weight'] - 1;
      }
    }
    backdrop_add_js(backdrop_get_path('theme', 'oa_basetheme') . '/assets/vendor/bootstrap/bootstrap.min.js', array(
      'group' => JS_LIBRARY,
      'weight' => $weight,
      'every_page' => TRUE,
    ));
  }

  // Backdrop core already adds the responsive viewport meta tag.

  // Colors: the colorizer module builds the active theme's colorizer.css
  // from the scheme chosen per site or space. Without it, apply the theme's
  // default scheme so the theme keeps its colors.
  if (!module_exists('colorizer')) {
    $colorizer_css = _oa_basetheme_default_colorizer_css($GLOBALS['theme_key']);
    if ($colorizer_css !== '') {
      backdrop_add_css($colorizer_css, array(
        'type' => 'inline',
        'group' => CSS_THEME,
        'weight' => 100,
      ));
    }
  }

  // Add some custom classes for panels pages.
  $variables['is_panel'] = _oa_basetheme_is_panel_page();
  if ($variables['is_panel'] && function_exists('panels_get_current_page_display')) {
    // Get the current panel display and add some classes to body.
    if ($display = panels_get_current_page_display()) {
      $variables['classes'][] = 'panel-layout-' . $display->layout;

      // Add a custom class for each region that has content.
      foreach (array_keys($display->panels) as $region) {
        $variables['classes'][] = 'panel-region-' . $region;
      }
    }
  }
}

/**
 * Implements template_preprocess_header().
 *
 * Holds the site-chrome part of D7 oa_basetheme_preprocess_page(): the OA
 * toolbar mini panel, user badge, space banner and space menu, and the main
 * menu as a Bootstrap dropdown. Each piece is only added when the module that
 * provides it (oa_toolbar, oa_layouts/panels_mini, oa_core) is enabled.
 */
function oa_basetheme_preprocess_header(&$variables) {
  $variables['user_badge'] = '';
  $variables['mobile_buttons'] = '';
  if (module_exists('oa_toolbar')) {
    // Add user_badge to header.
    $user_badge = module_invoke('oa_toolbar', 'block_view', 'oa_user_badge');
    $variables['user_badge'] = isset($user_badge['content']) ? render($user_badge['content']) : '';
    $variables['mobile_buttons'] = theme('oa_toolbar_mobile');
  }

  $variables['oa_toolbar_panel'] = '';
  if (module_exists('panels_mini')) {
    $toolbar_name = _oa_basetheme_setting('oa_layouts.settings', 'minipanel_header', 'oa_toolbar_panel');
    if (panels_mini_load($toolbar_name)) {
      $toolbar = panels_mini_block_view($toolbar_name);
      $variables['oa_toolbar_panel'] = isset($toolbar['content']) ? render($toolbar['content']) : '';
    }
  }

  $variables['oa_banner'] = '';
  $variables['oa_space_menu'] = '';
  if (module_exists('oa_core') && module_exists('ctools')) {
    ctools_include('content');
    if (ctools_get_content_type('oa_space_banner')) {
      $banner = ctools_content_render('oa_space_banner', '', array('banner_position' => 2));
      if (!empty($banner->content)) {
        $variables['oa_banner'] = render($banner->content);
      }
    }
    $space_id = oa_core_get_space_context();
    if (_oa_basetheme_setting('oa_core.settings', 'oa_space_menu_' . $space_id, TRUE) && ctools_get_content_type('oa_space_menu')) {
      $space_menu = ctools_content_render('oa_space_menu', '', array(), array());
      if (!empty($space_menu->content)) {
        $variables['oa_space_menu'] = render($space_menu->content);
      }
    }
  }

  // Format the main menu as a Bootstrap dropdown.
  $variables['main_menu'] = '';
  $main_menu_name = config_get('menu.settings', 'menu_main_links');
  if (empty($main_menu_name)) {
    $main_menu_name = 'main-menu';
  }
  $main_menu = _oa_basetheme_dropdown_menu_tree($main_menu_name, array(
    'min_depth' => 1,
    'max_depth' => 2,
  ));
  if (element_children($main_menu)) {
    $variables['main_menu'] = '<ul class="menu nav navbar-nav">' . backdrop_render($main_menu) . '</ul>';
  }

  // Add a copyright message.
  $variables['copyright'] = t('Backdrop CMS is open source software.');
}

/**
 * Implements template_preprocess_layout().
 *
 * Adds the OA footer mini panel (D7 page.tpl.php footer) to the layout's
 * footer region when it exists.
 */
function oa_basetheme_preprocess_layout(&$variables) {
  if (!empty($variables['admin']) || !module_exists('panels_mini')) {
    return;
  }
  $footer_name = _oa_basetheme_setting('oa_layouts.settings', 'minipanel_footer', 'oa_footer_panel');
  if (isset($variables['content']['footer']) && panels_mini_load($footer_name)) {
    $footer = panels_mini_block_view($footer_name);
    if (!empty($footer['content'])) {
      $variables['content']['footer'] = '<div class="footer-inner">' . render($footer['content']) . '</div>' . $variables['content']['footer'];
    }
  }
}
