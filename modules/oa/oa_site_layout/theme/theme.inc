<?php

/**
 * Default preprocess functions.
 */

/**
 * Implements hook_preprocess_PANE().
 */
function template_preprocess_pane_oa_tabs(&$vars) {
  // Backdrop port: menu_local_tabs() returns rendered HTML in Backdrop; build
  // the D7 render array.
  $tabs = array(
    '#theme' => 'menu_local_tasks',
    '#primary' => menu_primary_local_tasks(),
    '#secondary' => menu_secondary_local_tasks(),
  );
  if (!empty($vars['hide_primary'])) {
    unset($tabs['#primary']);
  }
  if (!empty($vars['hide_secondary'])) {
    unset($tabs['#secondary']);
  }
  $vars['tabs'] = $tabs;
}

/**
 * Implements hook_preprocess_PANE().
 */
function template_preprocess_pane_oa_action_links(&$variables) {
  // Backdrop port: menu_local_actions() returns themed HTML; take the render
  // array of the action links from menu_local_tasks() instead.
  $tasks = menu_local_tasks();
  $links = isset($tasks['actions']['output']) ? $tasks['actions']['output'] : array();

  // Theme action links as buttons.
  if (!empty($links)) {
    foreach (element_children($links) as $key) {
      $links[$key]['#link']['localized_options']['attributes'] = array(
        'class' => array('btn', 'btn-primary', 'btn-sm'),
      );
    }
  }

  $variables['action_links'] = '';
  if (!empty($links)) {
    $variables['action_links'] = '<ul class="action-links">' . render($links) . '</ul>';
  }
}

/**
 * Implements hook_preprocess_PANE().
 */
function template_preprocess_pane_oa_help(&$vars) {
  // Backdrop port: Backdrop has no menu_get_active_help(); hook_help() text
  // is shown by Layout's help block, so it is left empty here (as in the
  // Panels Everywhere port's pane_messages).
  $vars['help'] = '';
}

/**
 * Implements hook_preprocess_PANE().
 */
function template_preprocess_pane_oa_title(&$vars) {
  $vars['title'] = theme('head_title');
}

/**
 * Implements hook_preprocess_PANE (D7: process)().
 */
function template_preprocess_pane_oa_breadcrumb(&$vars) {
  $vars['breadcrumb'] = theme('breadcrumb', array('breadcrumb' => backdrop_get_breadcrumb()));
}

/**
 * Implements hook_preprocess_PANE (D7: process)().
 */
function template_preprocess_pane_oa_messages(&$vars) {
  $vars['messages'] = theme('status_messages');
}

/**
 * Implements hook_preprocess_PANE().
 *
 * Backdrop port: the site header pane (see
 * oa_site_layout_default_page_manager_handlers_alter()).
 */
function template_preprocess_pane_oa_site_header(&$vars) {
  $vars['header'] = system_header_block(array());
}
