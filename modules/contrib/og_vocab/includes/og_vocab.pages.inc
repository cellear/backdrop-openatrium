<?php

/**
 * @file
 * Group taxonomy admin pages.
 */

/**
 * Page callback; List the vocabularies of a group.
 *
 * Replaces D7's group-aware override of the taxonomy overview form: Backdrop
 * lists vocabularies on a plain page that only shows those the user has
 * site-wide access to.
 */
function og_vocab_group_vocabularies_page($group_type, $gid) {
  $path_prefix = "group/$group_type/$gid/admin/taxonomy";
  $can_admin = og_user_access($group_type, $gid, 'administer taxonomy');

  $vocabularies = array();
  foreach (og_vocab_relation_get_by_group($group_type, $gid) as $relation) {
    if ($vocabulary = taxonomy_vocabulary_load($relation->vid)) {
      $vocabularies[$vocabulary->machine_name] = $vocabulary;
    }
  }
  backdrop_sort($vocabularies, array('weight' => SORT_NUMERIC, 'name' => SORT_STRING));

  $rows = array();
  foreach ($vocabularies as $vocabulary) {
    $links = array(
      'list' => array(
        'title' => t('List terms'),
        'href' => "$path_prefix/$vocabulary->machine_name",
      ),
    );
    if ($can_admin) {
      $links['add'] = array(
        'title' => t('Add terms'),
        'href' => "$path_prefix/$vocabulary->machine_name/add",
      );
      $links['configure'] = array(
        'title' => t('Configure'),
        'href' => "$path_prefix/$vocabulary->machine_name/edit",
      );
    }
    $rows[] = array(
      array('data' => check_plain($vocabulary->name), 'class' => array('vocabulary-name')),
      array('data' => filter_xss_admin($vocabulary->description), 'class' => array('vocabulary-description')),
      array(
        'data' => array(
          '#type' => 'operations',
          '#links' => $links,
        ),
        'class' => array('vocabulary-operations'),
      ),
    );
  }

  $build['vocabularies'] = array(
    '#theme' => 'table',
    '#header' => array(t('Vocabulary name'), t('Description'), t('Operations')),
    '#rows' => $rows,
    '#empty' => t('No vocabularies available. <a href="@link">Add vocabulary</a>.', array('@link' => url("$path_prefix/add"))),
    '#attributes' => array('id' => 'taxonomy', 'class' => array('vocabulary-list')),
  );

  if ($can_admin && config_get('og_vocab.settings', 'allow_shared_vocabularies') && og_vocab_get_shared_vocabularies($group_type, $gid)) {
    $build['shared'] = backdrop_get_form('og_vocab_group_shared_vocabularies_form', $group_type, $gid);
  }

  return $build;
}

/**
 * Form builder; Attach shared vocabularies to a group.
 */
function og_vocab_group_shared_vocabularies_form($form, &$form_state, $group_type, $gid) {
  // Build options for all shared vocabularies.
  $options = array();
  foreach (og_vocab_get_shared_vocabularies($group_type, $gid) as $vocabulary) {
    $options[$vocabulary->machine_name] = filter_xss_admin($vocabulary->name);
  }
  // Build the default value.
  $default_value = array();
  foreach (og_vocab_relation_get_by_group($group_type, $gid) as $relation) {
    if (isset($options[$relation->vid])) {
      $default_value[$relation->vid] = $relation->vid;
    }
  }

  $form['og_vocab'] = array(
    '#type' => 'fieldset',
    '#collapsible' => TRUE,
    '#collapsed' => TRUE,
    '#title' => t('Existing vocabularies'),
    '#description' => t('Select new vocabularies to attach to this group by checking them below, or uncheck them to deattach from this group.'),
    '#tree' => TRUE,
  );
  $form['og_vocab']['relations'] = array(
    '#type' => 'checkboxes',
    '#title' => t('Vocabularies'),
    '#options' => $options,
    '#default_value' => $default_value,
  );
  $form['og_vocab']['context'] = array(
    '#type' => 'value',
    '#value' => array('group_type' => $group_type, 'gid' => $gid),
  );
  $form['actions'] = array('#type' => 'actions');
  $form['actions']['submit'] = array('#type' => 'submit', '#value' => t('Save'));
  return $form;
}

/**
 * Submit handler for existing vocabularies.
 */
function og_vocab_group_shared_vocabularies_form_submit($form, &$form_state) {
  $default_value = $form['og_vocab']['relations']['#default_value'];
  $new_value = array_filter($form_state['values']['og_vocab']['relations']);
  $context = $form_state['values']['og_vocab']['context'];

  $new_relations = array_diff($new_value, $default_value);
  if (!empty($new_relations)) {
    foreach ($new_relations as $vid) {
      og_vocab_relation_save($vid, $context['group_type'], $context['gid']);
    }
    backdrop_set_message(t('New vocabularies was attached to this group. You probably want to edit these vocabularies below and configure their group settings right away.'), 'warning');
  }

  $removed_relations = array_diff($default_value, $new_value);
  foreach ($removed_relations as $vid) {
    og_vocab_realtion_delete($context['group_type'], $context['gid'], $vid);
  }
}
