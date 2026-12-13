<?php

/**
 * @file
 * Backdrop port: renders Backdrop's site header (logo, site name, menus).
 *
 * Stands in for oa_toolbar's toolbar mini panel in the site template until
 * oa_toolbar is ported (see oa_site_layout_default_page_manager_handlers_alter()).
 */

$plugin = array(
  'title' => t('Site header'),
  'single' => TRUE,
  'icon' => 'icon_page.png',
  'description' => t("Backdrop's site header: logo, site name, user menu and main menu."),
  'category' => t('Page elements'),
);

function oa_site_layout_pane_oa_site_header_content_type_render($subtype, $conf, $panel_args) {
  $block = new stdClass();
  $block->content = theme('pane_oa_site_header');
  return $block;
}

function oa_site_layout_pane_oa_site_header_content_type_admin_info($subtype, $conf) {
  $block = new stdClass();
  $block->title = t('Site header');
  $block->content = t("Backdrop's site header.");
  return $block;
}
