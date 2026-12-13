<?php
// Panels smoke check: renders an entity_field and node_title pane for a new
// "page" node and checks the FAPE "Edit field" links are in the output.
// Run from a Backdrop root that has a "page" type: php <path>/smoke.php
define('BACKDROP_ROOT', getcwd());
$_SERVER['REMOTE_ADDR'] = '127.0.0.1'; $_SERVER['HTTP_HOST']='localhost:8081'; $_SERVER['SCRIPT_NAME']='/index.php';
require_once BACKDROP_ROOT . '/core/includes/bootstrap.inc';
backdrop_bootstrap(BACKDROP_BOOTSTRAP_FULL);
module_enable(array('ctools', 'panels', 'contextual', 'fape'));
$GLOBALS['user'] = user_load(1);
$node = entity_create('node', array('type' => 'page', 'title' => 'FAPE smoke', 'uid' => 1, 'status' => 1,
  'body' => array(LANGUAGE_NONE => array(array('value' => 'Smoke body', 'format' => 'filtered_html')))));
$node->save();
ctools_include('context'); ctools_include('plugins', 'panels');
$display = panels_new_display();
$display->layout = 'onecol';
$display->context = array('panelizer' => ctools_context_create('entity:node', $node));
foreach (array(array('entity_field', 'node:body'), array('node_title', 'node_title')) as $t) {
  $pane = panels_new_pane($t[0], $t[1], TRUE);
  $pane->configuration['context'] = 'panelizer';
  $pane->configuration['formatter'] = 'text_default';
  $pane->configuration['label'] = 'hidden';
  $display->add_pane($pane, 'middle');
  unset($pane);
}
$out = panels_render_display($display);
foreach (array('Smoke body', 'FAPE smoke', "admin/field/edit/node/{$node->nid}/body", "admin/field/edit/node/{$node->nid}/title") as $needle) {
  echo (strpos($out, $needle) !== FALSE ? 'OK   ' : 'MISS ') . $needle . "\n";
}
echo "nid={$node->nid}\n";
