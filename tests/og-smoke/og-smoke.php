<?php
/**
 * @file
 * OG behaviour smoke check, runnable on Drupal 7 and Backdrop.
 *
 * Builds a throwaway group type and group-content type, a public and a
 * private group, users with different memberships and roles, and prints an
 * access matrix as JSON. Running it on the D7 Open Atrium baseline and on a
 * Backdrop site with the openatrium profile and diffing the output shows
 * where OG on Backdrop behaves differently.
 *
 * D7:       drush scr og-smoke.php        (from the Drupal root)
 * Backdrop: php og-smoke-backdrop.php <backdrop root>
 *
 * Everything it creates is deleted at the end.
 */

$is_backdrop = defined('BACKDROP_ROOT');
$group_type = 'og_smoke_group';
$post_type = 'og_smoke_post';
$created = array('nodes' => array(), 'users' => array());

// 1. Content types.
foreach (array($group_type => 'OG smoke group', $post_type => 'OG smoke post') as $type => $name) {
  if (!node_type_load($type)) {
    $info = node_type_set_defaults(array(
      'type' => $type, 'name' => $name, 'base' => 'node_content', 'custom' => 1, 'modified' => 1, 'locked' => 0,
    ));
    node_type_save($info);
  }
}
og_create_field(OG_GROUP_FIELD, 'node', $group_type);
og_create_field(OG_ACCESS_FIELD, 'node', $group_type);
// A dedicated audience field: on Open Atrium og_group_ref already exists and
// only references OA's group bundles.
$audience = 'og_smoke_ref';
$og_field = og_fields_info(OG_AUDIENCE_FIELD);
$og_field['field']['settings']['target_type'] = 'node';
$og_field['field']['settings']['handler_settings']['target_bundles'] = array($group_type => $group_type);
og_create_field($audience, 'node', $post_type, $og_field);
og_create_field(OG_CONTENT_ACCESS_FIELD, 'node', $post_type);

// Group roles: members may create/update own posts; admins any.
$roles = og_roles('node', $group_type);
$member_rid = array_search(OG_AUTHENTICATED_ROLE, $roles);
$admin_rid = array_search(OG_ADMINISTRATOR_ROLE, $roles);
og_role_grant_permissions($member_rid, array("create $post_type content", "update own $post_type content"));
og_role_grant_permissions($admin_rid, array("create $post_type content", "update any $post_type content", "delete any $post_type content", 'add user', 'manage members'));

// 2. Users.
$names = array('manager', 'member', 'pending', 'outsider');
$accounts = array();
foreach ($names as $name) {
  $values = array('name' => 'ogsmoke_' . $name . '_' . mt_rand(), 'mail' => "ogsmoke_$name@example.com", 'status' => 1, 'pass' => user_password());
  if ($is_backdrop) {
    $account = entity_create('user', $values);
    $account->save();
  }
  else {
    $account = user_save(NULL, $values);
  }
  $accounts[$name] = $account;
  $created['users'][] = $account->uid;
}

// 3. Groups and posts.
function og_smoke_node($type, $title, $uid, $fields = array()) {
  $values = array('type' => $type, 'title' => $title, 'uid' => $uid, 'status' => 1, 'language' => LANGUAGE_NONE);
  $node = defined('BACKDROP_ROOT') ? entity_create('node', $values) : (object) $values;
  node_object_prepare($node);
  foreach ($fields as $field => $value) {
    $node->{$field}[LANGUAGE_NONE][0] = $value;
  }
  node_save($node);
  return $node;
}
$uid1 = 1;
$public = og_smoke_node($group_type, 'Public group', $uid1, array(OG_GROUP_FIELD => array('value' => 1), OG_ACCESS_FIELD => array('value' => 0)));
$private = og_smoke_node($group_type, 'Private group', $uid1, array(OG_GROUP_FIELD => array('value' => 1), OG_ACCESS_FIELD => array('value' => 1)));
$created['nodes'][] = $public->nid;
$created['nodes'][] = $private->nid;

foreach (array($public, $private) as $group) {
  og_group('node', $group->nid, array('entity' => $accounts['manager'], 'field_name' => og_get_best_group_audience_field('user', $accounts['manager'], 'node', $group_type)));
  og_role_grant('node', $group->nid, $accounts['manager']->uid, $admin_rid);
  og_group('node', $group->nid, array('entity' => $accounts['member']));
  og_group('node', $group->nid, array('entity' => $accounts['pending'], 'state' => OG_STATE_PENDING));
}

$posts = array(
  'public post' => og_smoke_node($post_type, 'Public post', $accounts['member']->uid, array($audience => array('target_id' => $public->nid))),
  'private post' => og_smoke_node($post_type, 'Private post', $accounts['member']->uid, array($audience => array('target_id' => $private->nid))),
  'manager post in private' => og_smoke_node($post_type, 'Manager post', $accounts['manager']->uid, array($audience => array('target_id' => $private->nid))),
);
foreach ($posts as $post) {
  $created['nodes'][] = $post->nid;
}

if (node_access_needs_rebuild()) {
  node_access_rebuild();
}
entity_get_controller('node')->resetCache();
drupal_static_reset();

// 4. The matrix.
$nodes = array('public group' => $public, 'private group' => $private) + $posts;
$result = array();
foreach ($accounts as $label => $account) {
  $account = user_load($account->uid, TRUE);
  foreach ($nodes as $node_label => $node) {
    $node = node_load($node->nid, NULL, TRUE);
    foreach (array('view', 'update', 'delete') as $op) {
      $result[$label][$node_label][$op] = node_access($op, $node, $account) ? 1 : 0;
    }
  }
  foreach (array('public' => $public, 'private' => $private) as $g_label => $group) {
    $result[$label]["$g_label membership"] = array(
      'active' => og_is_member('node', $group->nid, 'user', $account) ? 1 : 0,
      'any state' => og_is_member('node', $group->nid, 'user', $account, array(OG_STATE_ACTIVE, OG_STATE_PENDING, OG_STATE_BLOCKED)) ? 1 : 0,
      'roles' => array_values(og_get_user_roles('node', $group->nid, $account->uid, FALSE)),
      'create post' => og_user_access('node', $group->nid, "create $post_type content", $account) ? 1 : 0,
      'manage members' => og_user_access('node', $group->nid, 'manage members', $account) ? 1 : 0,
    );
  }
  $groups = og_get_groups_by_user($account, 'node');
  $mine = array();
  foreach (array('public' => $public, 'private' => $private) as $g_label => $group) {
    if (!empty($groups[$group->nid])) {
      $mine[] = $g_label;
    }
  }
  $result[$label]['groups by user'] = $mine;
}

echo json_encode($result, defined('JSON_PRETTY_PRINT') ? JSON_PRETTY_PRINT : 0), "\n";

// 5. Clean up.
foreach (array_reverse($created['nodes']) as $nid) {
  node_delete($nid);
}
user_delete_multiple($created['users']);
