<?php

/**
 * @file
 * Backdrop port: node access filter that qualifies its grant columns.
 */

/**
 * Filter by node_access records, with table-qualified gid/realm columns.
 *
 * Backdrop 1.35's views_handler_filter_node_access::query() calls
 * node_add_node_grants_to_query() without the table alias, so the WHERE
 * clause uses bare `gid` and `realm`. Any view that also joins a table with a
 * `gid` column (og_membership, as Open Atrium's Recent Activity and content
 * views do) gets an "ambiguous column" SQL error, which Views swallows: the
 * view is silently empty for everyone without "bypass node access"/"administer
 * nodes". Drupal 7 Views qualified the columns.
 */
class oa_core_views_handler_filter_node_access extends views_handler_filter_node_access {

  function query() {
    if (!user_access('administer nodes') && module_implements('node_grants')) {
      $table = $this->ensure_my_table();
      $grants = node_add_node_grants_to_query(node_access_grants('view'), $table);

      $this->query->add_where('AND', $grants);
      $this->query->add_where('AND', $table . '.grant_view', 1, '>=');
    }
  }

}
