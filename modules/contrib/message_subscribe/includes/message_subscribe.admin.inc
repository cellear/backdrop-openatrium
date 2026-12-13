<?php

/**
 * @file
 * Administration settings for Message subscribe.
 */

/**
 * Menu callback; Admin settings form.
 */
function message_subscribe_admin_settings($form, &$form_state) {
  $config = config('message_subscribe.settings');
  $form['#config'] = 'message_subscribe.settings';

  $form['default_notifiers'] = array(
    '#type' => 'select',
    '#title' => t('Default message notifiers'),
    '#description' => t('Which message notifiers will be added to every subscription.'),
    '#default_value' => (array) $config->get('default_notifiers'),
    '#multiple' => TRUE,
    '#options' => message_notify_get_notifiers_as_options(),
    '#required' => FALSE,
  );

  $form['notify_own_actions'] = array(
    '#type' => 'checkbox',
    '#title' => t('Notify author of their own submissions'),
    '#description' => t('Determines if the user that caused the message notification receive a message about their actions. e.g. If I add a comment to a node, should I get an email saying I added a comment to a node?'),
    '#default_value' => $config->get('notify_own_actions'),
  );

  $prefix = message_subscribe_flag_prefix();
  $flag_views = (array) $config->get('flag_views');

  // For every subscription flag, show a view selection.
  if (module_exists('views')) {
    $form['flag_views'] = array('#tree' => TRUE);
    foreach (message_subscribe_flag_get_flags() as $flag) {
      $params = array('@title' => $flag->title);
      $form['flag_views'][$flag->name] = array(
        '#type' => 'select',
        '#title' => t('View for flag <em>@title</em>', $params),
        '#description' => t('Select the View that should be used for flag @title.', $params),
        '#options' => views_get_views_as_options(),
        '#default_value' => isset($flag_views[$flag->name]) ? $flag_views[$flag->name] : $prefix . $flag->entity_type . ':default',
        '#required' => TRUE,
      );
    }
  }

  $form['flag_prefix'] = array(
    '#type' => 'textfield',
    '#title' => t('Flag prefix'),
    '#description' => t('The prefix that will be used to identify subscription flags. This can be used if you already have flags defined with another prefix e.g. "follow".'),
    '#default_value' => $config->get('flag_prefix'),
    '#required' => FALSE,
  );

  $form['use_queue'] = array(
    '#type' => 'checkbox',
    '#title' => t('Use queue'),
    '#description' => t('Use the queue to process the Messages.'),
    '#default_value' => $config->get('use_queue'),
  );

  return system_settings_form($form);
}
