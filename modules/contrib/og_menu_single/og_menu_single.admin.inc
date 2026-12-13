<?php
/**
 * @file
 * Group menu administration pages.
 */

/**
 * Form builder: the menu overview form for one group's part of the menu.
 */
function og_menu_single_menu_edit_form($form, &$form_state, $entity_type, $entity_id) {
  module_load_include('inc', 'menu', 'menu.admin');
  if ($entity_type != 'node') {
    $form['message'] = array('#markup' => t('Entity type currently not supported'));
    return $form;
  }
  elseif (!($plid = og_menu_single_get_link_mlid_or_create($entity_type, $entity_id))) {
    $form['message'] = array('#markup' => t('Unable to create menu for group. Please contact site administrator.'));
    return $form;
  }

  $replace_path = 'group/' . $entity_type . '/' . $entity_id . '/admin/menu';
  $tree = og_menu_single_children_items($plid);
  if (!$tree) {
    $form['message'] = array(
      '#markup' => t('There are no menu links yet. <a href="@link">Add link</a>.', array('@link' => url($replace_path . '/add'))),
    );
    return $form;
  }

  $form['#theme'] = 'menu_overview_form';
  $form['#attached']['css'] = array(backdrop_get_path('module', 'menu') . '/css/menu.css');
  // theme_menu_overview_form() renders these; the language filter is not
  // used on group menus.
  $form['langcode'] = array('#access' => FALSE);
  $form['langcode_filter'] = array('#access' => FALSE);

  $form = array_merge($form, _menu_overview_tree_form($tree));
  $form['#menu'] = menu_load(OG_MENU_SINGLE_MENU_NAME);

  foreach (element_children($form) as $mlid) {
    if (!isset($form[$mlid]['#item'])) {
      continue;
    }
    // The group link itself is not shown, so children start one level up.
    $form[$mlid]['#item']['depth'] = $form[$mlid]['#item']['depth'] - 1;
    if (!empty($form[$mlid]['operations']['#links'])) {
      foreach ($form[$mlid]['operations']['#links'] as $op => $link) {
        if (!empty($link['href'])) {
          $form[$mlid]['operations']['#links'][$op]['href'] = str_replace('admin/structure/menu', $replace_path, $link['href']);
        }
      }
    }
  }
  $form['actions'] = array('#type' => 'actions');
  $form['actions']['submit'] = array(
    '#type' => 'submit',
    '#value' => t('Save configuration'),
  );
  $form['#submit'][] = 'menu_overview_form_submit';
  return $form;
}
