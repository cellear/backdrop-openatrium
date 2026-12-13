<?php
/**
 * @file
 *
 * Contains the entity and controller classes for the command button entity.
 *
 * Backdrop port: D7 used Entity API's EntityAPIControllerExportable and the
 * generic Entity class. On Backdrop the entity is a CommandButton object
 * (core EntityInterface) and the controller extends core's
 * EntityDatabaseStorageController, which already invokes the field and entity
 * hooks on save/delete. Defaults from hook_default_command_button() are
 * created by command_buttons_defaults_rebuild().
 */

/**
 * The command button entity.
 */
class CommandButton extends Entity {

  public $bid;
  public $bundle = 'button';
  public $name = '';
  public $module = 'command_buttons';
  public $title = '';
  public $created = 0;
  public $changed = 0;
  public $language = LANGUAGE_NONE;
  public $status = 1;

  /**
   * Implements EntityInterface::id().
   */
  public function id() {
    return isset($this->bid) ? $this->bid : NULL;
  }

  /**
   * Implements EntityInterface::entityType().
   */
  public function entityType() {
    return 'command_button';
  }

  /**
   * Implements EntityInterface::bundle().
   */
  public function bundle() {
    return $this->bundle;
  }

  /**
   * Implements EntityInterface::label().
   */
  public function label() {
    return $this->title;
  }

  /**
   * Implements EntityInterface::uri().
   */
  public function uri() {
    return array(
      'path' => 'admin/structure/command-buttons/view/' . $this->bid,
      'options' => array(),
    );
  }

  /**
   * Implements EntityInterface::access().
   */
  public function access($op, $account = NULL) {
    return command_buttons_access($op, $this, $account);
  }

  /**
   * Implements EntityInterface::createAccess().
   */
  public static function createAccess($bundle = NULL, $account = NULL) {
    return command_buttons_access('create', $bundle, $account);
  }

}

/**
 * Entity controller class.
 */
class ButtonController extends EntityDatabaseStorageController {

  public function access($op, $entity = NULL, $account = NULL) {
    if ($op !== 'create' && !$entity) {
      return FALSE;
    }

    // The administer permission is a blanket override.
    if (user_access('administer command buttons', $account)) {
      return TRUE;
    }

    switch ($op) {
      case 'create':
        $bundle = is_object($entity) ? $entity->bundle : $entity;
        return user_access('create button ' . $bundle, $account);

      case 'view':
        return TRUE;

      case 'update':
        return user_access('edit button ' . $entity->bundle, $account);

      case 'delete':
        return user_access('delete button ' . $entity->bundle, $account);

    }

    return FALSE;
  }

  /**
   * Overrides EntityDatabaseStorageController::preSave().
   */
  protected function preSave(EntityInterface $entity) {
    // Set the timestamp fields.
    if (empty($entity->created)) {
      $entity->created = REQUEST_TIME;
    }
    $entity->changed = REQUEST_TIME;
    if (empty($entity->language)) {
      $entity->language = LANGUAGE_NONE;
    }
  }

  /**
   * Overrides EntityDatabaseStorageController::save().
   *
   * D7 returned the saved entity (callers such as command_buttons_save() and
   * oa_buttons rely on it), or FALSE on failure.
   */
  public function save(EntityInterface $entity) {
    try {
      parent::save($entity);
      return $entity;
    }
    catch (Exception $e) {
      watchdog_exception('command_button', $e);
    }
    return FALSE;
  }

  /**
   * Overrides EntityDatabaseStorageController::create().
   */
  public function create(array $values = array()) {
    // Ensure basic fields are defined.
    $values += array(
      'bundle' => 'button',
      'title' => '',
      'name' => '',
      'module' => 'command_buttons',
      'status' => 1,
      'language' => LANGUAGE_NONE,
    );
    $entity = new CommandButton($values);
    $entity->is_new = TRUE;
    return $entity;
  }

  /**
   * Overrides EntityDatabaseStorageController::delete().
   *
   * Deleting a button that a module provides in code re-creates it, as with
   * D7 Entity API exportables.
   */
  public function delete($ids) {
    $entities = $ids ? $this->load($ids) : array();
    parent::delete($ids);
    foreach ($entities as $entity) {
      if (isset($entity->module) && $entity->module != 'command_buttons' && module_exists($entity->module)) {
        command_buttons_defaults_rebuild();
        break;
      }
    }
  }

  /**
   * Exports a button as JSON (D7 Entity API format, without timestamps).
   */
  public function export($entity, $prefix = '') {
    $vars = get_object_vars($entity);
    unset($vars['status'], $vars['module'], $vars['is_new'], $vars['bid'], $vars['created'], $vars['changed'], $vars['is_active_revision']);
    return backdrop_json_encode($vars);
  }

}
