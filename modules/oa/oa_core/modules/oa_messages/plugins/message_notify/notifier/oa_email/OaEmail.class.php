<?php

/**
 * @file
 * Provides a message notifier that extends the default's email capabilities
 * with some Open Atrium specific additions.
 */

// Backdrop: the parent class (MessageNotifierEmail) autoloads through
// message_notify_autoload_info(); this class through oa_messages_autoload_info().
/**
 * Email notifier.
 */
class OaEmail extends MessageNotifierEmail {

  /**
   * Override parent deliver() function.
   */
  public function deliver(array $output = array()) {
    $plugin = $this->plugin;
    $message = $this->message;
    $options = $plugin['options'];

    $account = user_load($message->uid);
    $mail = !empty($options['mail']) ? $options['mail'] : $account->mail;

    // Backdrop: fall back to the default language when the account's or
    // message's language isn't enabled (D7 raised a notice), as
    // MessageNotifierEmail does.
    $languages = language_list();
    if (empty($options['language override'])) {
      $lang = !empty($account->language) && isset($languages[$account->language]) ? $languages[$account->language] : language_default();
    }
    else {
      $lang = !empty($message->language) && isset($languages[$message->language]) ? $languages[$message->language] : language_default();
    }

    // The subject in an email can't be with HTML, so strip it.
    $output['message_notify_email_subject'] = strip_tags($output['message_notify_email_subject']);

    // Allow for overriding the 'from' of the message.
    $from = isset($options['from']) ? $options['from'] : NULL;

    $from_account = !empty($message->user->uid) ? user_load($message->user->uid) : $account;
    $mimemail_name = config_get('mimemail.settings', 'mimemail_name');
    if (empty($mimemail_name)) {
      $mimemail_name = t('Atrium');
    }
    $from = array(
      'name' => oa_core_realname($from_account) . ' (' . $mimemail_name . ')',
      'mail' => is_array($from) ? $from['mail'] : $from,
    );


    // Pass the message entity along to hook_mail().
    $output['message_entity'] = $message;
    if (!empty($message->email_attachments)) {
      $output['attachments'] = isset($output['attachments']) ? $output['attachments'] : array();
      $output['attachments'] = array_merge($message->email_attachments, $output['attachments']);
    }
    // Backdrop: backdrop_mail()'s sixth argument is the Reply-To address, not
    // From (D7 drupal_mail() took $from there). Pass From in the params;
    // oa_messages_mail_alter() puts it on the message.
    $output['oa_messages_from'] = $from;
    $result = backdrop_mail('message_notify', $message->type, $mail, $lang, $output);
    return $result['result'];
  }
}
