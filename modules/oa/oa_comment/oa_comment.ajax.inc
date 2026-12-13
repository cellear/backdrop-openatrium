<?php
/**
 * @file
 * Custom callbacks.
 */

/**
 * Handles menu callback for replying and editing comments in a ctools modal.
 *
 * @param object $parent
 *   The $node if this is a new comment or the parent $comment if we are
 *   replying to an existing comment.
 * @param string $action
 *   The action we are taking on the comment.
 * @param bool $js
 *   True if using javascript.
 * @param object $comment
 *   The comment we are acting on.
 */
function oa_comment_comment_actions($parent, $action, $js = NULL, $comment = NULL) {
  $reply = ($action == 'reply') ? TRUE : FALSE;
  $edit = ($action == 'edit') ? TRUE : FALSE;

  if (!$js) {
    $path = '';
    if ($reply) {
      $path = 'comment/reply/' . $parent->nid . (!empty($comment->cid) ? '/' . $comment->cid : '');
    }
    if ($edit) {
      $path = 'comment/' . $parent->cid . '/edit';
    }
    backdrop_goto($path);
  }

  // Get the correct form_id. Backdrop port: comment_form() always takes the
  // comment entity as its argument (D7 also accepted it in $form_state).
  if ($edit) {
    $form_id = 'comment_node_' . node_load($parent->nid)->type . '_form';
    $form_comment = $parent;
  }
  else {
    $form_id = 'comment_node_' . $parent->type . '_form';
    $form_comment = entity_create('comment', array(
      'nid' => $parent->nid,
      'pid' => !empty($comment->cid) ? $comment->cid : 0,
      'node_type' => 'comment_node_' . $parent->type,
    ));
  }

  // Set a title for the modal.
  $title = check_plain(ucwords($action));

  // Include ctools files.
  ctools_include('modal');
  ctools_include('ajax');

  // Build a custom form state.
  $form_state = array(
    'build_info' => array(
      'args' => array($form_comment),
    ),
    'ajax' => TRUE,
    'title' => $title,
  );

  // Render the commands array.
  $commands = ctools_modal_form_wrapper($form_id, $form_state);

  // After the form has been submitted.
  if (!empty($form_state['executed'])) {
    $commands = array();
    $commands[] = ctools_ajax_command_reload();
    $commands[] = ctools_modal_command_dismiss();
    if (isset($_GET['destination'])) {
      $commands[] = ctools_ajax_command_redirect($_GET['destination']);
    }
  }
  print ajax_render($commands);
  backdrop_exit();
}
