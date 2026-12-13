<?php
/**
 * @file
 * A pane previewed with a 'preview image'.
 */

$plugin = array(
  'title' => t('Magic image pane'),
  'description' => t('An image-previewed pane for testing.'),
  'category' => t('Magic'),
  // Multiple-subtype form: ctools copies only a fixed set of keys into the
  // subtype of a 'single' plugin, and the preview keys aren't among them.
  'content types' => array(
    'magic_image' => array(
      'title' => t('Magic image pane'),
      'description' => t('An image-previewed pane for testing.'),
      'category' => t('Magic'),
      'preview image' => 'core/misc/feed.png',
      'preview image alt' => 'Magic preview alt',
    ),
  ),
  'render callback' => 'panopoly_magic_test_magic_image_render',
);

function panopoly_magic_test_magic_image_render($subtype, $conf, $args, $context) {
  $block = new stdClass();
  $block->content = 'Magic image pane content';
  return $block;
}
