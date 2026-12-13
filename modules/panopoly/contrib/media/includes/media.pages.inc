<?php

/**
 * @file
 * Common pages for the Media module.
 */

/**
 * Page callback: CTools modal for editing a file.
 *
 * D7 used file_entity's edit form; Backdrop core's equivalent is
 * file_manage_form(). Entity translation support was dropped (Backdrop has
 * no entity_translation module).
 */
function media_file_edit_modal($file, $js) {
  ctools_include('modal');
  ctools_include('ajax');

  $form_state = array(
    'ajax' => $js,
    'build_info' => array('args' => array($file)),
  );
  form_load_include($form_state, 'inc', 'file', 'file.pages');

  $output = ctools_modal_form_wrapper('file_manage_form', $form_state);

  if ($js) {
    $commands = $output;

    if (!empty($form_state['executed'])) {
      $commands = array(ctools_modal_command_dismiss(t('File saved')));
      $preview = media_get_thumbnail_preview(file_load($file->fid));
      $commands[] = ajax_command_replace('.media-item[data-fid=' . $file->fid . ']', render($preview));
    }

    print ajax_render($commands);
    backdrop_exit();
  }

  // Otherwise, just return the output.
  return $output;
}
