<?php

/**
 * @file
 * Contains preprocess functions for Panels Everywhere themes.
 */

/**
 * Output the panels everywhere task handler.
 *
 * This is usually a panel, and this is used in place of
 * theme('page') so there will be no page.tpl.php
 */
function theme_panels_everywhere_page($vars) {
  $page = &$vars['page'];
  $task = page_manager_get_task('site_template');

  $content = new stdClass();
  $content->title = theme('head_title');
  $content->content = isset($page['content']) ? $page['content'] : '';

  $args = array($content);
  $contexts = ctools_context_handler_get_task_contexts($task, '', $args);

  // @todo -- we need a way to insert the page content into the panel
  // if for some reason they left out the page content pane.
  $info = ctools_context_handler_render_handler($task, '', $page['#handler'], $contexts, $args, FALSE);

  if (is_array($info['content']) && isset($info['content']['#prefix'])) {
    unset($info['content']['#prefix']);
  }
  if (is_array($info['content']) && isset($info['content']['#suffix'])) {
    unset($info['content']['#suffix']);
  }
  
  // @todo -- is this even necessary?
  $page['#panels_everywhere_site_template'] = array(
    'name' => 'site_template',
    'task' => $task,
    'subtask' => '',
    'contexts' => $contexts,
    'arguments' => $args,
  );

  return is_array($info['content']) ? backdrop_render($info['content']) : $info['content'];
}

/**
 * Customize the page title.
 */
function theme_head_title($vars) {
  $head_title = array();
  $page_title = backdrop_get_title();
  if (!empty($page_title)) {
    $head_title[] = strip_tags($page_title);
  }

  // Optionally include the site name in the title.
  if (config_get('panels_everywhere.settings', 'head_title_include_name')) {
    $site_name = config_get('system.core', 'site_name');
    if (!empty($site_name)) {
      $head_title[] = strip_tags($site_name);
    }
  }

  // Optionally use the site's slogan if the page title is empty.
  if (empty($page_title) && config_get('panels_everywhere.settings', 'head_title_include_slogan')) {
    $site_slogan = config_get('system.core', 'site_slogan');
    if (!empty($site_slogan)) {
      $head_title[] = strip_tags($site_slogan);
    }
  }

  return implode((string) config_get('panels_everywhere.settings', 'head_title_separator'), $head_title);
}

/**
 * Default preprocess functions.
 *
 * Backdrop port: Backdrop's theme() has no "process" phase, so the D7
 * template_process_*() work is done at the end of each preprocess function.
 * D7 theme settings (toggle_name, toggle_slogan, toggle_main_menu,
 * toggle_secondary_menu) don't exist in Backdrop: the site name and slogan
 * come from system.core, the logo from backdrop_get_logo() (if the site
 * shows one), the main menu from main-menu and the secondary menu from
 * user-menu (D7's default secondary menu source).
 */

function template_preprocess_pane_header(&$vars) {
  $vars['site_name'] = filter_xss_admin((string) config_get('system.core', 'site_name'));
  $vars['site_slogan'] = filter_xss_admin((string) config_get('system.core', 'site_slogan'));
  $vars['front_page'] = url();
  $vars['logo'] = backdrop_get_logo();
  $vars['title'] = backdrop_get_title();
}

function template_preprocess_pane_messages(&$vars) {
  $vars['tabs'] = menu_local_tabs();
  $vars['action_links'] = theme('ctools_menu_local_actions_wrapper', array('links' => menu_local_actions()));
  // Backdrop has no help module and no menu_get_active_help(); hook_help()
  // text is shown by Layout's help block, so it is left empty here.
  $vars['help'] = '';
  $vars['messages'] = theme('status_messages');
}

/**
 * Override Pane Navigation in Panels.
 */
function template_preprocess_pane_navigation(&$vars) {
  $vars['main_menu'] = menu_navigation_links('main-menu');
  $vars['secondary_menu'] = menu_navigation_links('user-menu');
  $vars['mission'] = '';

  if (!empty($vars['main_menu'])) {
    $vars['main_menu'] = theme('links__system_main_menu', array(
      'links' => $vars['main_menu'],
      'attributes' => array('id' => 'main-menu', 'class' => array('links', 'clearfix', 'inline')),
      'heading' => t('Main menu')
    ));
  }
  if (!empty($vars['secondary_menu'])) {
    $vars['secondary_menu'] = theme('links__system_secondary_menu', array(
      'links' => $vars['secondary_menu'],
      'attributes' => array('id' => 'secondary-menu', 'class' => array('links', 'clearfix', 'inline')),
      'heading' => t('Secondary menu')
    ));
  }
  $vars['breadcrumb'] = theme('breadcrumb', array('breadcrumb' => backdrop_get_breadcrumb()));
}
