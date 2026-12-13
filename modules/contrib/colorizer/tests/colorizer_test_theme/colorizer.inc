<?php
/**
 * @file
 * Colorizer definition for the test theme.
 */

$info = array(
  'fields' => array(
    'bg' => t('Main background'),
    'text' => t('Text color'),
    'link' => t('Link color'),
    'linkhover' => t('Link (hover)'),
  ),
  'schemes' => array(
    'default' => array(
      'title' => t('Default'),
      'colors' => array(
        'bg' => '#ffffff',
        'text' => '#3b3b3b',
        'link' => '#0071b3',
        'linkhover' => '#018fe2',
      ),
    ),
    'firehouse' => array(
      'title' => t('Firehouse'),
      'base' => '#d6121f',
      'colors' => array(
        'bg' => '#eeeeee',
        'text' => '#111111',
        'link' => '#d6121f',
      ),
    ),
  ),
);
