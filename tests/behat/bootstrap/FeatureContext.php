<?php

/**
 * @file
 * Open Atrium acceptance steps.
 *
 * Steps here use only the Drupal 7 / Backdrop APIs that both systems share
 * (node_load, og_group, og_role_grant, ...), so the same features can run on
 * the D7 baseline and on the Backdrop port. Anything system-specific belongs
 * in a small adapter, not in the .feature files.
 */

use Behat\Behat\Hook\Scope\BeforeScenarioScope;
use Behat\Gherkin\Node\TableNode;
use Drupal\DrupalExtension\Context\RawDrupalContext;

class FeatureContext extends RawDrupalContext {

  /** @var \Drupal\DrupalExtension\Context\DrupalContext */
  protected $drupal;

  /**
   * @BeforeScenario
   */
  public function gatherContexts(BeforeScenarioScope $scope) {
    $this->drupal = $scope->getEnvironment()->getContext('Drupal\DrupalExtension\Context\DrupalContext');
    $this->lastWatchdogId = db_table_exists('watchdog') ? (int) db_query('SELECT MAX(wid) FROM {watchdog}')->fetchField() : NULL;
  }

  /** @var int|null Highest watchdog id before the scenario started. */
  protected $lastWatchdogId;

  /**
   * Fails a scenario that logged PHP errors or warnings (needs dblog).
   *
   * Tag a scenario @allow_php_errors to skip this check.
   *
   * @AfterScenario ~@allow_php_errors
   */
  public function checkPhpErrors() {
    if ($this->lastWatchdogId === NULL) {
      return;
    }
    $rows = db_query("SELECT message, variables FROM {watchdog} WHERE wid > :wid AND type = 'php' AND severity <= :sev",
      array(':wid' => $this->lastWatchdogId, ':sev' => WATCHDOG_WARNING))->fetchAll();
    if ($rows) {
      $messages = array();
      foreach (array_slice($rows, 0, 5) as $row) {
        $vars = @unserialize($row->variables);
        $messages[] = strip_tags(is_array($vars) ? format_string($row->message, $vars) : $row->message);
      }
      throw new \Exception(count($rows) . " PHP error(s)/warning(s) logged:\n" . implode("\n", $messages));
    }
  }

  /**
   * Finds a node created in this scenario (or already on the site) by title.
   */
  protected function nodeByTitle($title, $type = NULL) {
    $query = db_select('node', 'n')->fields('n', array('nid'))
      ->condition('title', $title)->orderBy('nid', 'DESC')->range(0, 1);
    if ($type) {
      $query->condition('type', $type);
    }
    $nid = $query->execute()->fetchField();
    if (!$nid) {
      throw new \Exception("No node titled '$title'.");
    }
    return node_load($nid, NULL, TRUE);
  }

  protected function userByName($name) {
    $account = user_load_by_name($name);
    if (!$account) {
      throw new \Exception("No user '$name'.");
    }
    return $account;
  }

  /**
   * Creates spaces.
   *
   * | title | visibility (public/private) | author | parent (optional) |
   *
   * @Given spaces:
   */
  public function spaces(TableNode $table) {
    foreach ($table->getHash() as $row) {
      $node = (object) array(
        'type' => 'oa_space',
        'title' => $row['title'],
        'uid' => isset($row['author']) ? $this->userByName($row['author'])->uid : 1,
        'status' => 1,
        'language' => LANGUAGE_NONE,
      );
      node_object_prepare($node);
      $node->group_group[LANGUAGE_NONE][0]['value'] = 1;
      $private = isset($row['visibility']) && $row['visibility'] == 'private';
      $node->group_access[LANGUAGE_NONE][0]['value'] = $private ? 1 : 0;
      if (!empty($row['parent'])) {
        $node->oa_parent_space[LANGUAGE_NONE][0]['target_id'] = $this->nodeByTitle($row['parent'], 'oa_space')->nid;
      }
      node_save($node);
      $this->getDriver()->getCore()->clearStaticCaches();
      $this->nodes[] = $node;
    }
  }

  /**
   * Creates content inside a space (and optionally a section).
   *
   * | type | title | space | section (optional) | author (optional) | body (optional) |
   *
   * @Given content in spaces:
   */
  public function spaceContent(TableNode $table) {
    foreach ($table->getHash() as $row) {
      $space = $this->nodeByTitle($row['space'], 'oa_space');
      $node = (object) array(
        'type' => $row['type'],
        'title' => $row['title'],
        'uid' => !empty($row['author']) ? $this->userByName($row['author'])->uid : 1,
        'status' => 1,
        'language' => LANGUAGE_NONE,
      );
      node_object_prepare($node);
      $node->og_group_ref[LANGUAGE_NONE][0]['target_id'] = $space->nid;
      if (!empty($row['section'])) {
        $node->oa_section_ref[LANGUAGE_NONE][0]['target_id'] = $this->nodeByTitle($row['section'], 'oa_section')->nid;
      }
      if (!empty($row['body'])) {
        $node->body[LANGUAGE_NONE][0] = array('value' => $row['body'], 'format' => 'panopoly_wysiwyg_text');
      }
      node_save($node);
      $this->nodes[] = $node;
    }
  }

  /**
   * @Given :user is a member of the space :space
   */
  public function isMemberOfSpace($user, $space) {
    $space = $this->nodeByTitle($space, 'oa_space');
    og_group('node', $space->nid, array('entity' => $this->userByName($user), 'field_name' => 'og_user_node'));
    $this->getDriver()->getCore()->clearStaticCaches();
    drupal_static_reset();
  }

  /**
   * @Given :user is an administrator of the space :space
   */
  public function isAdminOfSpace($user, $space) {
    $this->isMemberOfSpace($user, $space);
    $space = $this->nodeByTitle($space, 'oa_space');
    $roles = og_roles('node', 'oa_space', $space->nid);
    $rid = array_search(OG_ADMINISTRATOR_ROLE, $roles);
    $uid = $this->userByName($user)->uid;
    og_role_grant('node', $space->nid, $uid, $rid);
    drupal_static_reset();
    if (!in_array(OG_ADMINISTRATOR_ROLE, og_get_user_roles('node', $space->nid, $uid, FALSE))) {
      throw new \Exception("Could not make $user an administrator of {$space->title}: " . print_r(og_get_user_roles('node', $space->nid, $uid, FALSE), TRUE) . print_r($roles, TRUE));
    }
  }

  /**
   * @Given the team :team in :space has the members :users
   */
  public function teamWithMembers($team, $space, $users) {
    $space_node = $this->nodeByTitle($space, 'oa_space');
    $node = (object) array('type' => 'oa_team', 'title' => $team, 'uid' => 1, 'status' => 1, 'language' => LANGUAGE_NONE);
    node_object_prepare($node);
    $node->og_group_ref[LANGUAGE_NONE][0]['target_id'] = $space_node->nid;
    foreach (array_map('trim', explode(',', $users)) as $i => $name) {
      $node->field_oa_team_users[LANGUAGE_NONE][$i]['target_id'] = $this->userByName($name)->uid;
    }
    node_save($node);
    $this->nodes[] = $node;
  }

  /**
   * @Given the section :section in :space is limited to the team :team
   */
  public function sectionForTeam($section, $space, $team) {
    $space_node = $this->nodeByTitle($space, 'oa_space');
    $node = (object) array('type' => 'oa_section', 'title' => $section, 'uid' => 1, 'status' => 1, 'language' => LANGUAGE_NONE);
    node_object_prepare($node);
    $node->og_group_ref[LANGUAGE_NONE][0]['target_id'] = $space_node->nid;
    $node->field_oa_team_ref[LANGUAGE_NONE][0]['target_id'] = $this->nodeByTitle($team, 'oa_team')->nid;
    node_save($node);
    $this->nodes[] = $node;
  }

  /**
   * @Given the :type section :section in :space
   *
   * :type is a Section Type term name (Discussion Section, Tasks Section, ...).
   */
  public function sectionOfType($type, $section, $space) {
    $space_node = $this->nodeByTitle($space, 'oa_space');
    $terms = taxonomy_get_term_by_name($type, 'section_type');
    if (!$terms) {
      throw new \Exception("No section type '$type'.");
    }
    $node = (object) array('type' => 'oa_section', 'title' => $section, 'uid' => 1, 'status' => 1, 'language' => LANGUAGE_NONE);
    node_object_prepare($node);
    $node->og_group_ref[LANGUAGE_NONE][0]['target_id'] = $space_node->nid;
    $term = reset($terms);
    $node->field_oa_section[LANGUAGE_NONE][0]['tid'] = $term->tid;
    // The section form applies the section type's layout; do the same.
    $layout = field_get_items('taxonomy_term', $term, 'field_oa_section_layout');
    if ($layout && module_exists('panelizer')) {
      ctools_include('export');
      if ($default = ctools_export_crud_load('panelizer_defaults', $layout[0]['value'])) {
        $node->panelizer['page_manager'] = clone $default;
      }
    }
    node_save($node);
    $this->nodes[] = $node;
  }

  /**
   * Attaches a file from tests/behat/files to a node's "Attach media" field.
   *
   * The upload widgets (media browser, plupload) need JavaScript; what these
   * features check is that the attachment is listed and access-controlled.
   *
   * @Given the file :filename is attached to :title
   */
  public function fileAttached($filename, $title) {
    $node = $this->nodeByTitle($title);
    $path = $this->getMinkParameter('files_path') . '/' . $filename;
    $scheme = variable_get('file_private_path', '') ? 'private' : 'public';
    $file = file_save_data(file_get_contents($path), "$scheme://$filename", FILE_EXISTS_RENAME);
    $file->uid = $node->uid;
    file_save($file);
    $node->field_oa_media[LANGUAGE_NONE][] = array('fid' => $file->fid, 'display' => 1);
    node_save($node);
  }

  /**
   * @When I visit the attachment :filename
   */
  public function visitAttachment($filename) {
    $uri = db_query("SELECT uri FROM {file_managed} WHERE filename = :f ORDER BY fid DESC", array(':f' => $filename))->fetchField();
    // The CLI bootstrap doesn't know the site's host: keep only the path.
    $this->visitPath(parse_url(file_create_url($uri), PHP_URL_PATH));
  }

  /**
   * Sets a space's default notification list to all its members.
   *
   * This is the "Add groups, teams, or members to notifications" setting on
   * the space form, whose widget needs JavaScript.
   *
   * @Given the space :space notifies its members
   */
  public function spaceNotifiesMembers($space) {
    $space = $this->nodeByTitle($space, 'oa_space');
    oa_notifications_add($space->nid, 'group', $space->nid);
  }

  /**
   * Indexes everything waiting in the search indexes (what cron does).
   *
   * @Given the search index is up to date
   */
  public function searchIndexUpToDate() {
    if (module_exists('search_api')) {
      foreach (search_api_index_load_multiple(FALSE, array('enabled' => 1)) as $index) {
        search_api_index_items($index, -1);
      }
    }
    elseif (module_exists('search')) {
      // Backdrop core search.
      module_invoke_all('update_index');
    }
  }

  /**
   * @When I visit the node :title
   */
  public function visitNode($title) {
    $this->visitPath('node/' . $this->nodeByTitle($title)->nid);
  }

  /**
   * @When I visit :suffix of the node :title
   */
  public function visitNodeSuffix($suffix, $title) {
    $this->visitPath('node/' . $this->nodeByTitle($title)->nid . '/' . ltrim($suffix, '/'));
  }

  /**
   * @When I visit :path for the space :space
   *
   * "%" in the path is replaced by the space's nid.
   */
  public function visitForSpace($path, $space) {
    $this->visitPath(str_replace('%', $this->nodeByTitle($space, 'oa_space')->nid, $path));
  }

  /**
   * @When I visit :path for the node :title
   *
   * "%" in the path is replaced by the node's nid.
   */
  public function visitForNode($path, $title) {
    $this->visitPath(str_replace('%', $this->nodeByTitle($title)->nid, $path));
  }

  /**
   * @Then the response status code should not be :code
   */
  public function statusNot($code) {
    $actual = $this->getSession()->getStatusCode();
    if ($actual == $code) {
      throw new \Exception("Status code is $code.");
    }
  }

  /**
   * @Then :user should be a member of the space :space
   */
  public function shouldBeMember($user, $space) {
    $this->getDriver()->getCore()->clearStaticCaches();
    drupal_static_reset();
    $space = $this->nodeByTitle($space, 'oa_space');
    if (!og_is_member('node', $space->nid, 'user', $this->userByName($user), array(OG_STATE_ACTIVE))) {
      throw new \Exception("$user is not an active member.");
    }
  }

  /**
   * @Then :user should have a pending membership in the space :space
   */
  public function shouldBePending($user, $space) {
    drupal_static_reset();
    $space = $this->nodeByTitle($space, 'oa_space');
    if (!og_is_member('node', $space->nid, 'user', $this->userByName($user), array(OG_STATE_PENDING))) {
      throw new \Exception("$user has no pending membership.");
    }
  }

  /**
   * @Then the node :title should have :count revisions
   */
  public function revisionCount($title, $count) {
    $node = $this->nodeByTitle($title);
    $n = db_query('SELECT COUNT(*) FROM {node_revision} WHERE nid = :nid', array(':nid' => $node->nid))->fetchField();
    if ($n != $count) {
      throw new \Exception("Node has $n revisions, not $count.");
    }
  }

  /** @var array|null Saved mail_system while a @mail scenario runs. */
  protected $savedMailSystem;

  /**
   * Collect outgoing mail instead of sending it.
   *
   * @BeforeScenario @mail
   */
  public function collectMail() {
    $this->savedMailSystem = variable_get('mail_system', NULL);
    variable_set('mail_system', array('default-system' => 'TestingMailSystem'));
    variable_set('drupal_test_email_collector', array());
  }

  /**
   * @AfterScenario @mail
   */
  public function restoreMail() {
    if ($this->savedMailSystem === NULL) {
      variable_del('mail_system');
    }
    else {
      variable_set('mail_system', $this->savedMailSystem);
    }
    variable_del('drupal_test_email_collector');
  }

  protected function collectedMail() {
    // Read straight from the database: mail may have been sent by the web
    // server process, so this process's variable cache is stale.
    $value = db_query("SELECT value FROM {variable} WHERE name = 'drupal_test_email_collector'")->fetchField();
    return $value ? unserialize($value) : array();
  }

  /**
   * @Then an email should have been sent to :user with :text in the subject
   */
  public function mailSentTo($user, $text) {
    $to = $this->userByName($user)->mail;
    $seen = array();
    foreach ($this->collectedMail() as $mail) {
      $seen[] = $mail['to'] . ': ' . $mail['subject'];
      if (strpos($mail['to'], $to) !== FALSE && stripos($mail['subject'], $text) !== FALSE) {
        return;
      }
    }
    throw new \Exception("No mail to $to with '$text' in the subject. Sent: " . implode('; ', $seen));
  }

  /**
   * @Then no email should have been sent to :user
   */
  public function noMailTo($user) {
    $to = $this->userByName($user)->mail;
    foreach ($this->collectedMail() as $mail) {
      if (strpos($mail['to'], $to) !== FALSE) {
        throw new \Exception("Mail was sent to $to: " . $mail['subject']);
      }
    }
  }
}
