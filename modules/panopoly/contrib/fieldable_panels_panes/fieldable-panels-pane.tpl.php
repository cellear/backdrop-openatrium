<?php

/**
 * @file
 * Default template for a Fieldable Panels Panes entity.
 */

/**
 * Available variables.
 *
 * $classes - Array of classes defined for this object.
 * $attributes - Array of additional HTML attributes; flatten with
 *   backdrop_attributes().
 * $title_suffix - Render array.
 * $content - Render array containing all field data to be output.
 */
?>
<div class="<?php print implode(' ', $classes); ?>"<?php print backdrop_attributes($attributes); ?>>
  <?php print render($title_suffix); ?>
  <?php print render($content); ?>
</div>
