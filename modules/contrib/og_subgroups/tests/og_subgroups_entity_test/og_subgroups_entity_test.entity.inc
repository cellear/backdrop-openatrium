<?php
/**
 * @file
 * Entity class for the og_subgroups test entity.
 */

/**
 * The "entity_test" test entity.
 */
class OgSubgroupsTestEntity extends Entity {
  public $pid;
  public $name;
  public $uid;

  public function id() {
    return isset($this->pid) ? $this->pid : NULL;
  }

  public function entityType() {
    return 'entity_test';
  }

  public function bundle() {
    return $this->name;
  }

  public function label() {
    return 'Test entity ' . $this->pid;
  }

  public function uri() {
    return array('path' => 'og-subgroups-entity-test/' . $this->pid);
  }

  public function save() {
    return entity_get_controller($this->entityType())->save($this);
  }

  public function delete() {
    entity_get_controller($this->entityType())->delete(array($this->id()));
  }
}
