<?php
/**
 * @file
 * Theme and preprocess functions for forms
 */

/**
 * Implements theme_form().
 */
function oa_basetheme_form($variables) {
  $element = $variables['element'];
  if (isset($element['#action'])) {
    $element['#attributes']['action'] = backdrop_strip_dangerous_protocols($element['#action']);
  }
  element_set_attributes($element, array('method', 'id'));
  if (empty($element['#attributes']['accept-charset'])) {
    $element['#attributes']['accept-charset'] = "UTF-8";
  }

  // Add the role attribute.
  $element['#attributes']['role'] = "form";

  // Anonymous DIV to satisfy XHTML compliance.
  return '<form' . backdrop_attributes($element['#attributes']) . '><div>' . $element['#children'] . '</div></form>';
}

/**
 * Implements theme_container().
 */
function oa_basetheme_container($variables) {
  $element = $variables['element'];
  $element += array('#attributes' => array());

  // Special handling for form elements.
  if (isset($element['#array_parents'])) {
    // Assign an html ID.
    if (!array_key_exists('id', $element['#attributes'])) {
      $element['#attributes']['id'] = $element['#id'];
    }

    // Remove any set form-control class at this point.
    // Not needed for form-wrappers.
    if (!empty($element['#attributes']['class'])) {
      if (($key = array_search('form-control', $element['#attributes']['class'])) !== FALSE) {
        unset($element['#attributes']['class'][$key]);
      }
    }

    // Add the 'form-wrapper' class, but only for 'container' elements: #states
    // breaks for 'checkboxes' and 'radios' when it is added (Backdrop core).
    if (isset($element['#type']) && $element['#type'] == 'container') {
      $element['#attributes'] += array('class' => array());
      if (!in_array('form-wrapper', $element['#attributes']['class'])) {
        $element['#attributes']['class'][] = 'form-wrapper';
      }
    }
  }
  if (isset($element['#indentation'])) {
    $element['#attributes'] += array('class' => array());
    $element['#attributes']['class'][] = 'form-item-indentation';
    $element['#attributes']['class'][] = 'form-item-indentation-' . $element['#indentation'];
    $element['#attributes']['data-indentation-depth'] = $element['#indentation'];
  }

  return '<div' . backdrop_attributes($element['#attributes']) . '>' . $element['#children'] . '</div>';
}

/**
 * Implements hook_element_info_alter().
 */
function oa_basetheme_element_info_alter(&$elements) {
  foreach ($elements as &$element) {
    // Process all elements.
    $element['#process'][] = '_oa_basetheme_process_element';
    // Process input elements.
    if (!empty($element['#input'])) {
      $element['#process'][] = '_oa_basetheme_process_input';
    }
  }
}

/**
 * Process all elements.
 */
function _oa_basetheme_process_element(&$element, &$form_state) {
  // Add form-inline or form-group classes.
  if (!empty($element['#attributes']['class']) && is_array($element['#attributes']['class'])) {
    if (in_array('container-inline', $element['#attributes']['class'])) {
      $element['#attributes']['class'][] = 'form-inline';
    }
    if (in_array('form-wrapper', $element['#attributes']['class'])) {
      $element['#attributes']['class'][] = 'form-group';
    }
  }
  return $element;
}

/**
 * Process input elements.
 */
function _oa_basetheme_process_input(&$element, &$form_state) {
  // Add form-control class.
  $types = array(
    'textfield',
    'textarea',
    'password',
    'password_confirm',
    'select',
    'machine_name',
    'emailfield',
    'numberfield',
    'rangefield',
    'searchfield',
    'telfield',
    'urlfield',
    'email',
    'webform_email',
    'webform_number',
    'number',
    // Backdrop core HTML5 element types.
    'search',
    'tel',
    'url',
    'color',
    'range',
  );

  // Skip elements with these #theme key.
  $skip_themes = array(
    'select_as_checkboxes',
  );

  if (!empty($element['#type']) && in_array($element['#type'], $types) && (empty($element['#theme']) || !in_array($element['#theme'], $skip_themes))) {
    $element['#attributes']['class'][] = 'form-control';
  }

  return $element;
}

/**
 * Implements theme_form_element().
 *
 * Backdrop's theme_form_element() with Bootstrap 3 markup: form-group,
 * checkbox and radio wrappers, has-error, and checkboxes/radios rendered
 * inside their label.
 */
function oa_basetheme_form_element($variables) {
  $element = &$variables['element'];
  $is_checkbox = FALSE;
  $is_radio = FALSE;

  // This function is invoked as theme wrapper, but the rendered form element
  // may not necessarily have been processed by form_builder().
  $element += array(
    '#title_display' => 'before',
    '#description_display' => 'after',
    '#wrapper_attributes' => array(),
  );
  $attributes = $element['#wrapper_attributes'];

  // Add element #id for #type 'item'.
  if (isset($element['#markup']) && !empty($element['#id'])) {
    $attributes['id'] = $element['#id'];
  }
  // Add element's #type and #name as class to aid with JS/CSS selectors.
  $attributes['class'][] = 'form-item';
  if (!empty($element['#type'])) {
    $attributes['class'][] = 'form-type-' . strtr($element['#type'], '_', '-');
  }
  if (!empty($element['#name'])) {
    $attributes['class'][] = 'form-item-' . strtr($element['#name'], array(
      ' ' => '-',
      '_' => '-',
      '[' => '-',
      ']' => '',
    ));
  }

  // Add error classes.
  if (isset($element['#parents']) && form_get_error($element) !== NULL && !empty($element['#validated'])) {
    $attributes['class'][] = 'form-error';
    $attributes['class'][] = 'has-error';
  }

  // Add radios, checkboxes and form-group classes.
  if (isset($element['#type'])) {
    if ($element['#type'] == 'radio') {
      $attributes['class'][] = 'radio';
      $is_radio = TRUE;
    }
    elseif ($element['#type'] == 'checkbox') {
      $attributes['class'][] = 'checkbox';
      $is_checkbox = TRUE;
    }
    else {
      $attributes['class'][] = 'form-group';
    }
  }

  // Add a class for disabled elements to facilitate cross-browser styling.
  if (!empty($element['#attributes']['disabled'])) {
    $attributes['class'][] = 'form-disabled';
  }
  // Add indentation.
  if (isset($element['#indentation'])) {
    $attributes['class'][] = 'form-item-indentation';
    $attributes['class'][] = 'form-item-indentation-' . $element['#indentation'];
    $attributes['data-indentation-depth'] = $element['#indentation'];
  }
  $output = '<div' . backdrop_attributes($attributes) . '>' . "\n";

  // If #title is not set, we don't display any label or required marker.
  if (!isset($element['#title'])) {
    $element['#title_display'] = 'none';
  }

  $description_before = '';
  $description_after = '';
  if (!empty($element['#description'])) {
    $description = theme('form_element_description', $variables);
    if ($element['#description_display'] == 'before') {
      $description_before = $description;
    }
    else {
      $description_after = $description;
    }
  }

  $prefix = isset($element['#field_prefix']) ? '<span class="field-prefix">' . $element['#field_prefix'] . '</span> ' : '';
  $suffix = isset($element['#field_suffix']) ? ' <span class="field-suffix">' . $element['#field_suffix'] . '</span>' : '';
  $main_element = $description_before . $prefix . $element['#children'] . $suffix;

  switch ($element['#title_display']) {
    case 'invisible':
      if ($is_radio || $is_checkbox) {
        // Render the normal invisible label for screen readers, but still
        // wrap the checkbox in an empty label.
        $output .= ' ' . theme('form_element_label', $variables);
        $element['#title_display'] = 'before';
        $element['#title'] = '';
        $output .= ' ' . $description_before . $prefix . theme('form_element_label', $variables) . $suffix . "\n";
      }
      else {
        $output .= ' ' . theme('form_element_label', $variables) . ' ' . $main_element . "\n";
      }
      break;

    case 'before':
      if ($is_radio || $is_checkbox) {
        $output .= ' ' . $description_before . $prefix . theme('form_element_label', $variables) . $suffix . "\n";
      }
      else {
        $output .= ' ' . theme('form_element_label', $variables) . ' ' . $main_element . "\n";
      }
      break;

    case 'after':
      if ($is_radio || $is_checkbox) {
        $output .= ' ' . $description_before . $prefix . theme('form_element_label', $variables) . $suffix . "\n";
      }
      else {
        $output .= ' ' . $main_element . ' ' . theme('form_element_label', $variables) . "\n";
      }
      break;

    case 'none':
    case 'attribute':
      if ($is_radio || $is_checkbox) {
        // Ensure checkboxes are still wrapped in a label.
        $element['#title_display'] = 'before';
        $output .= ' ' . $description_before . $prefix . theme('form_element_label', $variables) . $suffix;
      }
      else {
        // Output no label and no required marker, only the children.
        $output .= ' ' . $main_element . "\n";
      }
      break;
  }

  $output .= $description_after . "</div>\n";

  return $output;
}

/**
 * Implements theme_form_element_description().
 *
 * Bootstrap's help-block class next to Backdrop's description class.
 */
function oa_basetheme_form_element_description($variables) {
  $element = $variables['element'];
  if (!isset($element['#description'])) {
    return '';
  }
  $attributes = array('class' => array('description', 'help-block'));
  if (isset($element['#description_display']) && $element['#description_display'] === 'invisible') {
    $attributes['class'][] = 'element-invisible';
  }
  return '<div' . backdrop_attributes($attributes) . '>' . $element['#description'] . "</div>\n";
}

/**
 * Implements theme_form_element_label().
 */
function oa_basetheme_form_element_label($variables) {
  $element = $variables['element'];
  // This is also used in the installer, pre-database setup.
  $t = get_t();

  // Radios and checkboxes are rendered differently.
  $is_radio_or_checkbox = (isset($element['#type']) && ('checkbox' === $element['#type'] || 'radio' === $element['#type']));

  // If title and required marker are both empty, output no label.
  if ((!isset($element['#title']) || $element['#title'] === '') && empty($element['#required']) && !$is_radio_or_checkbox) {
    return '';
  }

  // If the element is required, a required marker is appended to the label.
  $required = !empty($element['#required']) ? theme('form_required_marker', array('element' => $element)) : '';

  $title = !empty($element['#title']) ? filter_xss_admin($element['#title']) : '';

  $attributes = array();
  // Style the label as class option to display inline with the element.
  if ($element['#title_display'] == 'after' && !$is_radio_or_checkbox) {
    $attributes['class'] = 'option';
  }
  // Show label only to screen readers to avoid disruption in visual flows.
  elseif ($element['#title_display'] == 'invisible') {
    $attributes['class'] = 'element-invisible';
  }

  if (!empty($element['#label_for'])) {
    $attributes['for'] = $element['#label_for'];
  }
  elseif (!empty($element['#id'])) {
    $attributes['for'] = $element['#id'];
  }

  // Radio and checkboxes go inside the label.
  $output = '';
  if ($is_radio_or_checkbox && isset($element['#children']) && ($element['#title_display'] != 'invisible')) {
    $output .= $element['#children'];
  }

  // Append label.
  $output .= $t('!title !required', array('!title' => $title, '!required' => $required));

  // The leading whitespace helps visually separate fields from inline labels.
  return ' <label' . backdrop_attributes($attributes) . '>' . $output . "</label>\n";
}

/**
 * Implements theme_button().
 */
function oa_basetheme_button($variables) {
  $element = $variables['element'];
  $element['#attributes']['type'] = 'submit';
  element_set_attributes($element, array('id', 'name', 'value'));

  $element['#attributes']['class'][] = 'form-' . $element['#button_type'];
  $element['#attributes']['class'][] = 'btn';
  $element['#attributes']['class'][] = 'btn-default';
  if (!empty($element['#attributes']['disabled'])) {
    $element['#attributes']['class'][] = 'form-button-disabled';
  }

  // Add a btn-primary class if submit button.
  if (isset($element['#parents']) && ($element['#parents'][0] == 'submit')) {
    $element['#attributes']['class'][] = 'btn-primary';
  }

  if (!empty($element['#button_icon'])) {
    $value  = theme('oa_basetheme_icon', array('icon' => $element['#button_icon']));
    $value .= ' ';
    $value .= '<span class="button-text">' . check_plain($element['#value']) . '</span>';

    return '<button' . backdrop_attributes($element['#attributes']) . '>' . $value . '</button>';
  }

  return '<input' . backdrop_attributes($element['#attributes']) . ' />';
}

/**
 * Implements theme_date().
 */
function oa_basetheme_date($variables) {
  $element = $variables['element'];

  $attributes = array();
  if (isset($element['#id'])) {
    $attributes['id'] = $element['#id'];
  }
  if (!empty($element['#attributes']['class'])) {
    $attributes['class'] = (array) $element['#attributes']['class'];
  }
  $attributes['class'][] = 'form-inline';

  return '<div' . backdrop_attributes($attributes) . '>' . backdrop_render_children($element) . '</div>';
}

/**
 * Implements theme_fieldset().
 *
 * Fieldsets as Bootstrap panels.
 */
function oa_basetheme_fieldset($variables) {
  $element = $variables['element'];
  $element += array('#description_display' => 'after');
  element_set_attributes($element, array('id'));
  _form_set_class($element, array('form-wrapper', 'panel', 'panel-default'));

  $output = '<fieldset' . backdrop_attributes($element['#attributes']) . '>';
  if (!empty($element['#title'])) {
    // Always wrap fieldset legends in a SPAN for CSS positioning.
    $output .= '<legend class="panel-heading"><span class="panel-title fieldset-legend">' . $element['#title'] . '</span></legend>';
  }
  $output .= '<div class="panel-body fieldset-wrapper">';
  $description = !empty($element['#description']) ? theme('form_element_description', array('element' => $element)) : '';
  if ($element['#description_display'] == 'before') {
    $output .= $description;
  }
  $output .= $element['#children'];
  if (isset($element['#value'])) {
    $output .= $element['#value'];
  }
  if ($element['#description_display'] != 'before') {
    $output .= $description;
  }
  $output .= '</div>';
  $output .= "</fieldset>\n";
  return $output;
}

/**
 * Implements hook_form_FORM_ID_alter() for search_block_form.
 *
 * Replaces D7's search-block-form.tpl.php wrapper (Backdrop has no such
 * template): an inline Bootstrap form.
 */
function oa_basetheme_form_search_block_form_alter(&$form, &$form_state) {
  $form['#attributes']['class'][] = 'container-inline';
  $form['#attributes']['class'][] = 'form-inline';
}
