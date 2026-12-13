<?php
/**
 * @file
 * The wizard entity class.
 */

/**
 * A wizard: a node type plus the steps its add form is split into.
 *
 * Drupal 7 used Entity API's generic Entity class; Backdrop's core Entity
 * class needs these methods.
 */
class OaWizard extends Entity {

  /**
   * Numeric ID.
   *
   * @var int
   */
  public $wizard_id;

  /**
   * Bundle (always 'wizard').
   *
   * @var string
   */
  public $bundle = 'wizard';

  /**
   * Machine name.
   *
   * @var string
   */
  public $name = '';

  /**
   * Human-readable title.
   *
   * @var string
   */
  public $title = '';

  /**
   * Implements EntityInterface::id().
   */
  public function id() {
    return isset($this->wizard_id) ? $this->wizard_id : NULL;
  }

  /**
   * Implements EntityInterface::entityType().
   */
  public function entityType() {
    return 'oa_wizard';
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
    return isset($this->wizard_id) ? array(
      'path' => 'admin/structure/wizards/view/' . $this->wizard_id,
      'options' => array(),
    ) : NULL;
  }

  /**
   * D7 Entity API compatibility: the machine name.
   */
  public function identifier() {
    return $this->name;
  }

}
