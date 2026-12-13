<?php

/**
 * @file
 * Facet API hook implementations.
 */

/**
 * Implements hook_facetapi_widgets().
 */
function date_facets_facetapi_widgets() {
  return array(
    'date_range' => array(
      'handler' => array(
        'label' => t('Date range'),
        'class' => 'Drupal_Apachesolr_Facetapi_Widget_DateRangeWidget',
        'query types' => array('date_range'),
      ),
    ),
    'date_range_checkboxes' => array(
      'handler' => array(
        'label' => t('Date range with checkboxes'),
        'class' => 'Drupal_Apachesolr_Facetapi_Widget_DateRangeCheckBoxesWidget',
        'query types' => array('date_range'),
      ),
    ),
  );
}

/**
 * Implements hook_facetapi_query_types().
 */
function date_facets_facetapi_query_types() {
  return array(
    'search_api_date_range' => array(
      'handler' => array(
        'class' => 'Drupal_SearchApi_Facetapi_QueryType_DateRangeQueryType',
        'adapter' => 'search_api',
      ),
    ),
  );
}
