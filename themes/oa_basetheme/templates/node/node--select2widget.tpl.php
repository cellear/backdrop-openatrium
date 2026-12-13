<?php
/**
 * @file
 * Open Atrium Basetheme: node as rendered in a select2widget option (title only).
 */
?>
<article id="node-<?php print $node->nid; ?>" class="<?php print implode(' ', $classes); ?> clearfix"<?php print backdrop_attributes($attributes); ?> role="article">
  <?php print $title; ?>
</article>
