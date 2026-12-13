<?php

/**
 * @file
 * The OG vocab entity class, and the helpers of its form element.
 */

/**
 * An OG vocab: the settings of a vocabulary's sub-widget on a bundle.
 *
 * Backdrop port: $vid holds the vocabulary machine name.
 */
class OgVocab extends Entity {

  /**
   * The OG vocab ID.
   *
   * @var int
   */
  public $id;

  /**
   * The vocabulary machine name.
   *
   * @var string
   */
  public $vid;

  /**
   * The entity type.
   *
   * @var string
   */
  public $entity_type;

  /**
   * The bundle.
   *
   * @var string
   */
  public $bundle;

  /**
   * The OG-vocab field name.
   *
   * @var string
   */
  public $field_name;

  /**
   * The OG-vocab settings.
   *
   * @var array
   */
  public $settings = array();

  /**
   * Constructor.
   */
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
    return 'og_vocab';
  }

  /**
   * Implements EntityInterface::bundle().
   */
  public function bundle() {
    return 'og_vocab';
  }

  /**
   * Implements EntityInterface::label().
   */
  public function label() {
    return og_vocab_label($this);
  }

  /**
   * Implements EntityInterface::uri().
   */
  public function uri() {
    return og_vocab_uri($this);
  }

  /**
   * Return form element.
   */
  public function getFormElement($entity_type, $entity, &$form, &$form_state) {
    $vid = $this->vid;
    $field_name = $this->field_name;
    $field = field_info_field($field_name);

    // Create a dummy entity that only holds the legal values for the
    // selected vocabulary. This is needed for autocomplete fields.
    $dummy_entity = clone $entity;
    if ($field['cardinality'] != 1 && !empty($dummy_entity->{$field_name}[LANGUAGE_NONE])) {
      $items = $dummy_entity->{$field_name}[LANGUAGE_NONE];
      $tids = array();
      foreach ($items as $item) {
        if (!empty($item['target_id']) && is_numeric($item['target_id'])) {
          $tids[] = $item['target_id'];
        }
      }
      $terms = $tids ? taxonomy_term_load_multiple($tids) : array();
      $filtered = array();
      foreach ($items as $item) {
        if (empty($item['target_id']) || !is_numeric($item['target_id']) || empty($terms[$item['target_id']])) {
          // The term was deleted, but the reference still remains in the
          // field.
          continue;
        }
        if ($terms[$item['target_id']]->vocabulary == $vid) {
          $filtered[] = $item;
        }
      }
      $dummy_entity->{$field_name}[LANGUAGE_NONE] = $filtered;
    }

    $mocked_field = $this->getMockedField();
    $field_instance = $mocked_field['instance'];

    $dummy_form_state = $form_state;
    if (empty($form_state['rebuild'])) {
      // Form is "fresh" (i.e. not call from field_add_more_submit()), so
      // re-set the items-count, to show the correct amount for the mocked
      // instance.
      $dummy_form_state['field'][$field_name][LANGUAGE_NONE]['items_count'] = !empty($dummy_entity->{$field_name}[LANGUAGE_NONE]) ? count($dummy_entity->{$field_name}[LANGUAGE_NONE]) : 0;
    }

    // Backdrop port: D7 used a patched ctools_field_invoke_field() that
    // accepted a mocked field; call field_default_form() directly instead.
    $items = !empty($dummy_entity->{$field_name}[LANGUAGE_NONE]) ? $dummy_entity->{$field_name}[LANGUAGE_NONE] : array();
    $new_element = field_default_form($entity_type, $dummy_entity, $mocked_field['field'], $field_instance, LANGUAGE_NONE, $items, $form, $dummy_form_state);
    $element = $new_element[$field_name][LANGUAGE_NONE];

    if ($this->settings['widget_type'] == 'entityreference_autocomplete') {
      $element['#vid'] = $vid;

      if (!empty($element['add_more'])) {
        // Change the "Add more" button name so it adds only the needed
        // element.
        $element['add_more']['#name'] .= '__' . $vid;
      }

      foreach (array_keys($element) as $delta) {
        if (!is_numeric($delta)) {
          continue;
        }

        $sub_element = &$element[$delta]['target_id'];
        $this->prepareAutoComplete($sub_element);
      }
    }
    elseif ($this->settings['widget_type'] == 'entityreference_autocomplete_tags') {
      $element['#vid'] = $vid;
      $this->prepareAutoComplete($element);
      // Add own validate handler, that will be able to add "autocreate"
      // values.
      $element['#element_validate'] = array('_og_vocab_autocomplete_tags_validate');
    }
    elseif ($this->settings['widget_type'] == 'select2widgetajax') {
      $element['#vid'] = $vid;
      $element['#autocomplete_path'] .= '?vid=' . $vid;
    }

    $element['#element_validate'][] = 'og_vocab_sub_widget_cardinality_validate';
    $element['#og_vocab'] = $this;

    form_load_include($form_state, 'inc', 'og_vocab', 'includes/og_vocab.og_vocab');
    $form['#after_build']['og_vocab'] = 'og_vocab_element_after_build';
    $form['#validate']['og_vocab'] = 'og_vocab_element_validate';

    return $element;
  }

  /**
   * Helper function to return the field and instance settings mocked.
   *
   * Mocking the fields is done be getting the original field values, and
   * overidding them based on the "settings" key of the OG-vocab entity.
   *
   * @return array
   *   Array with the field and instance arrays.
   */
  public function getMockedField() {
    $vocabulary = taxonomy_vocabulary_load($this->vid);
    $field = field_info_field($this->field_name);
    $instance = field_info_instance($this->entity_type, $this->field_name, $this->bundle);

    $mocked_field = $mocked_instance = array();

    $widget_type = $this->settings['widget_type'];
    $mocked_instance['widget']['type'] = $widget_type;

    // Set the widget's module.
    $widget_info = field_info_widget_types($widget_type);
    $mocked_instance['widget']['module'] = $widget_info['module'];
    $this->settings['widget']['settings'] = empty($this->settings['widget']['settings']) ? array() : $this->settings['widget']['settings'];
    $mocked_instance['widget']['settings'] = backdrop_array_merge_deep($widget_info['settings'], $instance['widget']['settings'], $this->settings['widget']['settings']);

    // Set required.
    $mocked_instance['required'] = $this->settings['required'];
    $instance['label'] = check_plain($vocabulary->name);

    // Set cardinality.
    $mocked_field['cardinality'] = $this->settings['cardinality'];

    // Restrict the mocked field to the target bundle.
    $field['settings']['handler_settings']['target_bundles'] = array($vocabulary->machine_name => $vocabulary->machine_name);

    $field = backdrop_array_merge_deep($field, $mocked_field);
    $instance = backdrop_array_merge_deep($instance, $mocked_instance);
    // backdrop_array_merge_deep() merges numerically keyed arrays, so set
    // the scalar overrides again.
    $instance['widget']['type'] = $widget_type;
    $field['cardinality'] = $this->settings['cardinality'];

    return array('field' => $field, 'instance' => $instance);
  }

  /**
   * Helper function; Re-create the autocomplete path.
   *
   * The entityreference path is
   * entityreference/autocomplete/TYPE/FIELD/ENTITY_TYPE/BUNDLE/ENTITY_ID[/TEXT].
   *
   * @param array $sub_element
   *   The element that should be changed, passed by reference.
   */
  public function prepareAutoComplete(&$sub_element) {
    // Rebuild the autocomplete path.
    $path = explode('/', $sub_element['#autocomplete_path']);
    $sub_element['#autocomplete_path'] = 'og-vocab/autocomplete';

    // Add autocomplete type.
    $sub_element['#autocomplete_path'] .= "/$path[2]";

    // Add the OG-vocab entity ID.
    $sub_element['#autocomplete_path'] .= "/$this->id";

    // Add the entity ID.
    $sub_element['#autocomplete_path'] .= "/$path[6]";
    if (!empty($path[7])) {
      // Add the text.
      $sub_element['#autocomplete_path'] .= "/$path[7]";
    }
  }

  /**
   * Overrides Entity::save().
   */
  public function save() {
    // Add the OG-vocabulary field in the group-content, in case it
    // doesn't already exist.
    if (empty($this->field_name)) {
      $og_vocab_fields = og_vocab_get_og_vocab_fields($this->entity_type, $this->bundle);
      $this->field_name = !empty($og_vocab_fields) ? key($og_vocab_fields) : OG_VOCAB_FIELD;
    }

    if (!field_info_instance($this->entity_type, $this->field_name, $this->bundle)) {
      // Add the new field.
      $og_info = og_fields_info(OG_VOCAB_FIELD);
      og_create_field($this->field_name, $this->entity_type, $this->bundle, $og_info);
      // The static cache of OG-vocab fields per bundle is now stale.
      backdrop_static_reset('og_vocab_get_og_vocab_fields');
    }

    return parent::save();
  }

  /**
   * Overrides Entity::delete().
   */
  public function delete() {
    if (config_get('og.settings', 'og_use_queue')) {
      // Queue the removal of this vocabulary's terms from the group content
      // of each group the vocabulary belongs to.
      foreach (og_vocab_relation_get($this->vid) as $relation) {
        $data = array(
          'vid' => $this->vid,
          'entity_type' => $this->entity_type,
          'bundle' => $this->bundle,
          'field_name' => $this->field_name,
          'group_type' => $relation->group_type,
          'gid' => $relation->gid,
          // The last processed OG-membership ID.
          'last_id' => 0,
        );

        $queue = BackdropQueue::get('og_vocab');
        $queue->createItem($data);
      }
    }

    // After defining the item data, if we used queue, delete the entity.
    parent::delete();
  }

}

/**
 * After build; Remove the "Add more" button.
 */
function og_vocab_element_after_build($form, &$form_state) {
  foreach (array_keys(og_vocab_get_og_vocab_fields($form['#entity_type'], $form['#bundle'])) as $field_name) {
    if (empty($form[$field_name][LANGUAGE_NONE][0])) {
      // Field has no reference, so we can hide it.
      continue;
    }
    $form[$field_name][LANGUAGE_NONE]['#theme'] = '';
    unset($form[$field_name][LANGUAGE_NONE]['add_more']);
    unset($form[$field_name][LANGUAGE_NONE][0]['_weight']);

    $form[$field_name][LANGUAGE_NONE]['#theme_wrappers'] = array('fieldset');
    $form[$field_name][LANGUAGE_NONE]['#title'] = '';
  }

  return $form;
}

/**
 * Element validate; Check cardinality of sub-widget.
 */
function og_vocab_sub_widget_cardinality_validate($element, &$form_state) {
  $og_vocab = $element['#og_vocab'];
  $cardinality = $og_vocab->settings['cardinality'];
  $field_name = $og_vocab->field_name;

  if ($cardinality == FIELD_CARDINALITY_UNLIMITED) {
    return;
  }

  if (empty($form_state['values'][$field_name][LANGUAGE_NONE][0])) {
    return;
  }

  $vid = $og_vocab->vid;
  if (empty($form_state['values'][$field_name][LANGUAGE_NONE][0][$vid]) || !is_array($form_state['values'][$field_name][LANGUAGE_NONE][0][$vid])) {
    return;
  }

  $count = 0;

  foreach ($form_state['values'][$field_name][LANGUAGE_NONE][0][$vid] as $value) {
    if (!empty($value['target_id'])) {
      ++$count;
      if ($count > $cardinality) {
        $vocabulary = taxonomy_vocabulary_load($vid);
        $params = array(
          '@name' => $vocabulary->name,
          '@cardinality' => $cardinality,
        );
        form_error($element, t('@name: this field cannot hold more than @cardinality values', $params));
        return;
      }
    }
  }
}

/**
 * Validate handler; Re-build the submited values.
 *
 * TODO: Deal with non-accessible by the user values -- re add them.
 */
function og_vocab_element_validate($form, &$form_state) {
  $entity_type = $form['#entity_type'];
  $bundle = $form['#bundle'];
  foreach (array_keys(og_vocab_get_og_vocab_fields($entity_type, $bundle)) as $field_name) {
    if (empty($form_state['values'][$field_name][LANGUAGE_NONE][0])) {
      continue;
    }

    $ids = array();

    // Backdrop port: sub-widgets are keyed by vocabulary machine name, not
    // a numeric vocabulary ID.
    foreach ($form_state['values'][$field_name][LANGUAGE_NONE][0] as $vid => $values) {
      if (!is_array($values) || in_array($vid, array('_weight', 'add_more'), TRUE)) {
        continue;
      }
      foreach ($values as $key => $value) {
        if (!is_numeric($key)) {
          // "_weight" field.
          continue;
        }

        if (isset($value['target_id']) && empty($value['target_id'])) {
          // Empty field.
          continue;
        }
        $ids[] = $value;
      }
    }
    form_set_value($form[$field_name][LANGUAGE_NONE], $ids, $form_state);
  }
}
