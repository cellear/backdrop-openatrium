<?php
/**
 * @file
 * Theme and preprocess functions for admin.
 *
 * Backdrop port: Backdrop has no "compact mode", so the D7
 * theme_system_compact_link() override and the compact handling are gone.
 * The D7 theme_user_admin_permissions() override (written for D7's markup) is
 * dropped: Backdrop's own version differs and pages under admin/ normally use
 * the admin theme (Seven).
 */

/**
 * Implements template_preprocess_views_ui_display_tab_setting().
 */
function oa_basetheme_preprocess_views_ui_display_tab_setting(&$variables) {
  if (isset($variables['settings_links'])) {
    $variables['settings_links'] = str_replace('class="label"', 'class="views-admin-label"', $variables['settings_links']);
  }
}

/**
 * Returns HTML for an administrative block for display.
 *
 * @ingroup themeable
 */
function oa_basetheme_admin_block($variables) {
  $block = $variables['block'];
  $output = '';

  // Don't display the block if it has no content to display.
  if (empty($block['show'])) {
    return $output;
  }

  $output .= '<div class="admin-panel panel panel-default">';
  if (!empty($block['title'])) {
    $icon = empty($block['icon']) ? '' : '<span class="admin-panel-icon">' . icon($block['icon']) . '</span> ';
    $output .= '<div class="panel-heading"><h3 class="panel-title">' . $icon . $block['title'] . '</h3></div>';
  }
  if (!empty($block['content'])) {
    $output .= $block['content'];
  }
  else {
    $output .= '<div class="description panel-body">' . $block['description'] . '</div>';
  }
  $output .= '</div>';

  return $output;
}

/**
 * Returns HTML for the content of an administrative block.
 *
 * @ingroup themeable
 */
function oa_basetheme_admin_block_content($variables) {
  $content = $variables['content'];
  $output = '';

  if (!empty($content)) {
    $output .= '<ul class="admin-list list-group">';
    foreach ($content as $item) {
      $output .= '<li class="list-group-item">';
      $output .= '<dt>' . l($item['title'], $item['href'], $item['localized_options']) . '</dt>';
      if (isset($item['description'])) {
        $output .= '<dd>' . filter_xss_admin($item['description']) . '</dd>';
      }
      $output .= '</li>';
    }
    $output .= '</ul>';
  }
  return $output;
}

/**
 * Returns HTML for an administrative page.
 *
 * @ingroup themeable
 */
function oa_basetheme_admin_page($variables) {
  $container = '';
  foreach ($variables['blocks'] as $block) {
    $container .= theme('admin_block', array('block' => $block));
  }
  if ($container === '') {
    return t('You do not have any administrative items.');
  }

  return '<div class="admin container clearfix"><div class="row"><div class="col-md-12 clearfix">' . $container . '</div></div></div>';
}
