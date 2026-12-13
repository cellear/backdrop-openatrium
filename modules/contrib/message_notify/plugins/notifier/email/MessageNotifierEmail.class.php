<?php

/**
 * Email notifier.
 */
class MessageNotifierEmail extends MessageNotifierBase {

  public function deliver(array $output = array()) {
    $plugin = $this->plugin;
    $message = $this->message;

    $options = $plugin['options'];

    $account = user_load($message->uid);
    $mail = !empty($options['mail']) ? $options['mail'] : $account->mail;

    $languages = language_list();
    if (!$options['language override']) {
      $lang = !empty($account->language) && isset($languages[$account->language]) ? $languages[$account->language] : language_default();
    }
    else {
      $lang = !empty($message->language) && isset($languages[$message->language]) ? $languages[$message->language] : language_default();
    }

    // The subject in an email can't be with HTML, so strip it.
    $output['message_notify_email_subject'] = strip_tags($output['message_notify_email_subject']);

    // Pass the message entity along to hook_backdrop_mail().
    $output['message_entity'] = $message;

    $result = backdrop_mail('message_notify', $message->type, $mail, $lang, $output);
    return $result['result'];
  }

}
