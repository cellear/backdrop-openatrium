<?php
/**
 * @file
 * Drupal 7 style one-time login pages for Panopoly Users.
 *
 * Backdrop's one-time login link opens a "set new password" form. Drupal 7
 * (and so Panopoly's login.feature) shows a "Reset password" page with a
 * "Log in" button; the button logs the user in and opens the account form,
 * where no current password is needed. This file restores that workflow
 * while keeping Backdrop's checks of the link.
 */

/**
 * Menu callback for user/reset/%/%/%, replacing user_pass_reset().
 *
 * @param int $uid
 *   User ID for the user who would like their password reset.
 * @param int $timestamp
 *   Timestamp when the one-time password reset link was generated.
 * @param string $hashed_pass
 *   Login link hash.
 * @param string $action
 *   'login' when the "Log in" button was pressed.
 */
function panopoly_users_pass_reset($uid, $timestamp, $hashed_pass, $action = NULL) {
  global $user;

  // A logged-in user, an unknown user, an expired or invalid link: Backdrop
  // handles all of these the same way Drupal 7 did.
  $account = $user->uid ? NULL : _panopoly_users_pass_reset_account($uid, $timestamp, $hashed_pass);
  if (!$account) {
    module_load_include('inc', 'user', 'user.pages');
    return user_pass_reset($uid, $timestamp, $hashed_pass);
  }

  if ($action == 'login') {
    // Drupal 7 user_pass_reset(): log in, then send the user to the account
    // form with a token that lets them set a password without the current
    // one (Backdrop's user_account_form() honours the same token).
    $user = $account;
    user_login_finalize();
    flood_clear_event('pass_reset_user', $account->uid);
    flood_clear_event('failed_pass_validation_user', $account->uid);
    watchdog('user', 'User %name used one-time login link at time %timestamp.', array('%name' => $account->name, '%timestamp' => $timestamp));
    backdrop_set_message(t('You have just used your one-time login link. It is no longer necessary to use this link to log in. Please change your password.'));
    $token = backdrop_random_key();
    $_SESSION['pass_reset_' . $user->uid] = $token;
    backdrop_goto('user/' . $user->uid . '/edit', array('query' => array('pass-reset-token' => $token)));
  }

  return backdrop_get_form('panopoly_users_pass_reset_form', $account, $timestamp, $hashed_pass);
}

/**
 * Returns the account for a valid, unexpired one-time login link.
 *
 * The same checks as Backdrop's user_pass_reset(). Flood events for failed
 * logins are cleared when the link is valid, as core does.
 *
 * @return User|FALSE
 *   The account, or FALSE when core should handle the request.
 */
function _panopoly_users_pass_reset_account($uid, $timestamp, $hashed_pass) {
  $timeout = config_get('system.core', 'user_password_reset_timeout');
  $current = REQUEST_TIME;
  $users = user_load_multiple(array($uid), array('status' => '1'));
  $account = reset($users);
  if (!$account || $timestamp > $current) {
    return FALSE;
  }
  // No time out for first time login.
  if ($account->login && $current - $timestamp > $timeout) {
    return FALSE;
  }
  if (!$account->uid || $timestamp < $account->login || !hash_equals($hashed_pass, user_pass_rehash($account->pass, $timestamp, $account->login, $account->uid, $account->mail))) {
    return FALSE;
  }
  $identifier = config_get('user.flood', 'flood_uid_only') ? $account->uid : $account->uid . '-' . ip_address();
  flood_clear_event('failed_login_attempt_user', $identifier);
  return $account;
}

/**
 * Form builder: Drupal 7's one-time login confirmation.
 */
function panopoly_users_pass_reset_form($form, &$form_state, $account, $timestamp, $hashed_pass) {
  backdrop_set_title(t('Reset password'));
  if (!$account->login) {
    // First-time login.
    $form['message'] = array('#markup' => t('<p>This is a one-time login for %user_name.</p><p>Click on this button to log in to the site and change your password.</p>', array('%user_name' => $account->name)));
  }
  else {
    $timeout = config_get('system.core', 'user_password_reset_timeout');
    $form['message'] = array('#markup' => t('<p>This is a one-time login for %user_name and will expire on %expiration_date.</p><p>Click on this button to log in to the site and change your password.</p>', array('%user_name' => $account->name, '%expiration_date' => format_date($timestamp + $timeout))));
  }
  $form['help'] = array('#markup' => '<p>' . t('This login can be used only once.') . '</p>');
  $form['actions'] = array('#type' => 'actions');
  $form['actions']['submit'] = array('#type' => 'submit', '#value' => t('Log in'));
  $form['#action'] = url("user/reset/$account->uid/$timestamp/$hashed_pass/login");
  return $form;
}
