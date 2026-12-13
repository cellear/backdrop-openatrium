<?php
/**
 * @file
 * Open Atrium Basetheme: field (adds a styleable colon after the label).
 *
 * @see template_preprocess_field()
 */
?>
<div class="<?php print implode(' ', $classes); ?>"<?php print backdrop_attributes($attributes); ?>>
  <?php if (!$label_hidden): ?>
    <div class="field-label"><?php print $label ?><span class="field-colon">:&nbsp;</span></div>
  <?php endif; ?>
  <div class="field-items"<?php print backdrop_attributes($content_attributes); ?>>
    <?php foreach ($items as $delta => $item): ?>
      <div class="field-item <?php print $delta % 2 ? 'odd' : 'even'; ?>"<?php print backdrop_attributes($item_attributes[$delta]); ?>><?php print render($item); ?></div>
    <?php endforeach; ?>
  </div>
</div>
