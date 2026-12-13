<?php

/**
 * @file
 * Entity class for fieldable panels panes.
 */

/**
 * A fieldable panels pane entity.
 *
 * Backdrop requires an entity class; on Drupal 7 FPP entities were stdClass
 * objects. Properties mirror the {fieldable_panels_panes} and
 * {fieldable_panels_panes_revision} columns.
 */
class FieldablePanelsPane extends Entity {

  public $fpid;
  public $vid;
  public $current_vid;
  public $bundle;
  public $title = '';
  public $link = 0;
  public $path = '';
  public $reusable = 0;
  public $admin_title = '';
  public $admin_description = '';
  public $category = '';
  public $view_access = array();
  public $edit_access = array();
  public $created;
  public $changed;
  public $uuid = '';
  public $language = LANGUAGE_NONE;

  /**
   * {@inheritdoc}
   */
  public function id() {
    return isset($this->fpid) ? $this->fpid : NULL;
  }

  /**
   * {@inheritdoc}
   */
  public function entityType() {
    return 'fieldable_panels_pane';
  }

  /**
   * {@inheritdoc}
   */
  public function bundle() {
    return $this->bundle;
  }

  /**
   * {@inheritdoc}
   */
  public function label() {
    return fieldable_panels_panes_entity_label_callback($this, 'fieldable_panels_pane');
  }

  /**
   * {@inheritdoc}
   */
  public function uri() {
    return fieldable_panels_panes_entity_uri_callback($this);
  }

  /**
   * {@inheritdoc}
   */
  public function getRevisionId() {
    return isset($this->vid) ? $this->vid : NULL;
  }

  /**
   * {@inheritdoc}
   */
  public function access($op, $account = NULL) {
    return fieldable_panels_panes_access($op, $this, $account);
  }

  /**
   * {@inheritdoc}
   */
  public static function createAccess($bundle = NULL, $account = NULL) {
    return fieldable_panels_panes_access('create', $bundle, $account);
  }

  /**
   * {@inheritdoc}
   */
  public function save() {
    return fieldable_panels_panes_save($this);
  }

  /**
   * {@inheritdoc}
   */
  public function delete() {
    fieldable_panels_panes_delete($this->fpid);
  }

}
