<?php
/**
 * @file
 * Theme functions for Open Atrium Modern Theme (Backdrop port).
 */

// Include all files from the includes directory.
$includes_path = dirname(__FILE__) . '/includes/*.inc';
foreach (glob($includes_path) as $filename) {
  require_once dirname(__FILE__) . '/includes/' . basename($filename);
}

/**
 * Implements template_preprocess_header().
 */
function oa_theme_preprocess_header(&$variables) {
  // Add copyright to theme.
  $copyright = theme_get_setting('copyright', 'oa_theme');
  if (!empty($copyright['value'])) {
    $variables['copyright'] = check_markup($copyright['value'], $copyright['format']);
  }
}

/**
 * Implements template_preprocess_page().
 *
 * Holds D7 oa_theme_preprocess_html() (Backdrop's page.tpl.php is the HTML
 * document).
 */
function oa_theme_preprocess_page(&$variables) {
  // Add the needed fonts from Google.
  backdrop_add_css('https://fonts.googleapis.com/css?family=Open+Sans:400,700,300', array('type' => 'external'));

  // Determine if page title is being displayed by an OA title pane.
  if (function_exists('panels_get_current_page_display') && ($display = panels_get_current_page_display()) && !empty($display->content)) {
    $found = FALSE;
    foreach ($display->content as $pane) {
      if ($pane->type == 'pane_oa_title') {
        $found = TRUE;
        break;
      }
    }
    if (!$found) {
      $variables['classes'][] = 'oa-no-page-title';
    }
  }
}
