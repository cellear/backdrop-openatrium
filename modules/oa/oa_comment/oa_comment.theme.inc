<?php
/**
 * @file
 * Preprocess functions for comments.
 */

/**
 * Implements hook_theme().
 */
function oa_comment_theme($existing, $type, $theme, $path) {
  $path = backdrop_get_path('module', 'oa_comment') . '/templates';
  $views = array(
    'oa_comment_topics' => array(
      'comment_topics',
      'comment_user_topics',
      'comment_user_topics_replied',
    ),
    'oa_comment_media' => array(
      'commentnode_attachments',
    ),
  );
  $theme = array();
  foreach ($views as $view_name => $displays) {
    $key = 'views_view_fields__' . $view_name;
    $filename = str_replace('_', '-', $key);
    if (file_exists($path . '/' . $filename . '.tpl.php')) {
      // We found a general template for this entire view.
      $theme[$key] = array(
        'template' => $filename,
        'base hook' => 'views_view_fields',
        'preprocess functions' => array(
          'template_preprocess',
          'template_preprocess_views_view_fields',
          'oa_core_preprocess_views_view_fields',
        ),
        'variables' => array(
          'view' => NULL,
          'options' => NULL,
          'row' => NULL
        ),
        'path' => $path,
      );
    }
    else {
      // Otherwise check for specific display templates.
      foreach ($displays as $display) {
        $key = 'views_view_fields__' . $view_name . '__' . $display;
        $filename = str_replace('_', '-', $key);
        if (file_exists($path . '/' . $filename . '.tpl.php')) {
          $theme[$key] = array(
            'template' => $filename,
            'base hook' => 'views_view_fields',
            'preprocess functions' => array(
              'template_preprocess',
              'template_preprocess_views_view_fields',
              'oa_core_preprocess_views_view_fields',
            ),
            'variables' => array(
              'view' => NULL,
              'options' => NULL,
              'row' => NULL
            ),
            'path' => $path,
          );
        }
      }
    }
  }

  // Provide theme implementation for comments.
  $theme['oa_comment__comment'] = array(
    'template' => 'oa-comment--comment',
    'render element' => 'elements',
    'path' => $path,
  );
  $theme['oa_comment__comment_wrapper'] = array(
    'template' => 'oa-comment--comment-wrapper',
    'render element' => 'elements',
    'path' => $path,
  );
  // Provide a theme implementation for the comment form.
  $theme['comment_form'] = array(
    'template' => 'oa-comment--comment-form',
    'render element' => 'form',
    'path' => $path,
  );

  return $theme;
}

/**
 * Filter comment body for things like signature and blank lines
 *
 * Install text filters on comment body field if you want this stripped on
 * save, but here we just strip on display
 *
 * @param $text
 * @return string
 */
function oa_comment_filter_body($text) {
  // Remove signatures
  $strip_body_pattern = config_get('oa_comment.settings', 'oa_comment_strip_sig');
  if (!empty($strip_body_pattern)) {
    $sig_index = strpos($text, $strip_body_pattern . "\n");
    if ($sig_index !== FALSE) {
      $text = backdrop_substr($text, 0, $sig_index);
    }
    $sig_index = strpos($text, $strip_body_pattern . "<br>");
    if ($sig_index !== FALSE) {
      $text = backdrop_substr($text, 0, $sig_index);
    }
  }

  // Remove > at beginning of replies
  $lines = explode("\n", $text);
  foreach ($lines as $i => $line) {
    $lines[$i] = ltrim($line, '> ');
  }
  $text = implode("\n", $lines);

  // add any needed closing tags.
  $text = _filter_htmlcorrector($text);

  // Convert line breaks and ensure text has <p> tags
  $text = _filter_autop($text);

  // add any needed closing tags.
  $text = _filter_htmlcorrector($text);

  // Remove leading and trailing <br> tags
  $text = preg_replace('/^\s*(?:<br\s*\/?\s*>)+|(?:<br\s*\/?\s*>)+\s*$/i', '', $text);
  $text = preg_replace('/(?:<br\s*\/?\s*>)+\s*<\/div>/i', '</div>', $text);
  $text = preg_replace('/(?:<br\s*\/?\s*>)+\s*<\/p>/i', '</p>', $text);

  // Remove empty spans
  $text = preg_replace('/<span[^>]*>(&nbsp;|\s)*<\/span>/ui', '', $text);

  // Remove empty paragraphs
  $text = preg_replace('/<p[^>]*>(&nbsp;|\s|<br[^>]*>)*<\/p>/ui', '', $text);

  return $text;
}

/**
 * Implements hook_preprocess_comment().
 */
function oa_comment_preprocess_comment(&$vars) {
  // Include ctools files.
  ctools_include('modal');
  ctools_include('ajax');

  $comment = $vars['comment'];
  $vars['show_links'] = TRUE;

  // Convert thread to a human comment number
  $vars['thread'] = oa_comment_thread_number($comment->thread);

  // Add our template for individual comments.
  $vars['theme_hook_suggestions'][] = 'oa_comment__comment';
  // If we are using ajax don't display the action links.
  if (strpos($_GET['q'], 'ajax') > 0) {
    $vars['show_links'] = FALSE;
  }
  // Render the paragraph field if this comment contains one.
  if (!empty($vars['elements']['field_oa_related'])) {
    $vars['paragraphs'] = render($vars['elements']['field_oa_related']);
  }
  // Get the user picture.
  // Backdrop port: oa_users_build_user_details() (oa_users) is optional, as
  // in oa_messages; anonymous comments have no account to load.
  $account = $comment->uid ? user_load($comment->uid) : NULL;
  if ($account && function_exists('oa_users_build_user_details')) {
    $user_details = oa_users_build_user_details($account, 'oa_medium_thumbnail');
    $vars['user_picture'] = $user_details['picture'];
  }
  $vars['body'] = (!empty($comment->comment_body[LANGUAGE_NONE][0]['safe_value']))
    ? oa_comment_filter_body($comment->comment_body[LANGUAGE_NONE][0]['safe_value'])
    : NULL;
  $vars['comment_link'] = l(t('#!comment_id', array('!comment_id' => $vars['thread'])), 'node/' . $vars['node']->nid, array(
    'attributes' => array(
      'class' => array(
        'oa-pullout-left',
      ),
      'title' => t('Copy this link to share.'),
    ),
    'fragment' => 'comment-' . $comment->cid)
  );

  // Remove Reply link if comments are not threaded
  // Backdrop port: the mode is a node type setting.
  $node_type = node_type_get_type($vars['node']->type);
  $threaded = $node_type ? $node_type->settings['comment_mode'] : COMMENT_MODE_THREADED;
  if (!$threaded) {
    unset($vars['content']['links']['comment']['#links']['comment-reply']);
  }

  // Action links for each comment.
  // @todo Figure out how do add delete confirm_form in modal.
  $links = array();
  $comment_links = isset($vars['content']['links']['comment']['#links']) ? $vars['content']['links']['comment']['#links'] : array();
  foreach ($comment_links as $key => $link) {
    if (in_array($key, array('comment-edit', 'comment-reply'))) {
      // Convert these comment links to ajax callbacks
      $links[$key] = ctools_modal_text_button($link['title'], 'oa/nojs/' . $link['href'], $link['title']);
    }
    elseif (!isset($link['href'])) {
      $links[$key] = !empty($link['html']) ? $link['title'] : check_plain($link['title']);
    }
    else {
      $links[$key] = l($link['title'], $link['href'], $link);
    }
  }
  $vars['comment_links'] = $links;
}

/**
 * Implements hook_preprocess_comment_wrapper().
 */
function oa_comment_preprocess_comment_wrapper(&$vars) {
  // Add our template for comments using the combined comment widget.
  $vars['theme_hook_suggestions'][] = 'oa_comment__comment_wrapper';
}

/**
 * Implements hook_preprocess_comment_form().
 */
function oa_comment_preprocess_comment_form(&$vars) {
  $form = $vars['form'];
  // Make sure this is a modal.
  if (!empty($form['#action']) && strpos($form['#action'], 'ajax') !== FALSE) {
    // Only show the parent comment in the modal if there is one.
    if (!empty($form['#entity']->pid)) {
      $cid = $form['#entity']->pid;
      $comment = comment_load($cid);
      if ($comment) {
        $comment = comment_view($comment, $vars['form']['#node']);
        // Remove comment links in modal.
        $vars['comment_parent'] = backdrop_render($comment);
      }
    }
  }
  // Backdrop port: render from $vars['form'] so the parts printed here are
  // not printed again by backdrop_render_children().
  $vars['paragraph_buttons'] = isset($vars['form']['field_oa_related']) ? backdrop_render($vars['form']['field_oa_related']) : '';
  $vars['action_links'] = backdrop_render($vars['form']['actions']);
  // Render the rest of the comment form.
  $vars['comment_form'] = backdrop_render_children($vars['form']);
}
