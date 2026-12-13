<?php

/**
 * @file
 * A class used for message types category.
 */

class MessageTypeCategory extends Entity {

  /**
   * The machine name of the message type category.
   *
   * @var string
   */
  public $category;

  /**
   * The human-redable name of the message type category.
   *
   * @var string
   */
  public $description = '';

  public function __construct(array $values = array()) {
    parent::__construct($values);
  }

  /**
   * Implements EntityInterface::id().
   */
  public function id() {
    return isset($this->id) ? $this->id : NULL;
  }

  /**
   * Implements EntityInterface::entityType().
   */
  public function entityType() {
    return 'message_type_category';
  }

  /**
   * Implements EntityInterface::uri().
   */
  public function uri() {
    return NULL;
  }

  /**
   * Implements EntityInterface::access().
   */
  public function access($op, $account = NULL) {
    return message_type_category_access($op, $this, $account);
  }

  /**
   * D7 Entity API compatibility: the machine name.
   */
  public function identifier() {
    return $this->category;
  }

  /**
   * D7 Entity API compatibility: checks the exportable status.
   */
  public function hasStatus($status) {
    return entity_plus_has_status('message_type_category', $this, $status);
  }
}
