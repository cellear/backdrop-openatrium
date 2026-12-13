<?php
/**
 * Panopoly smoke test setup: enables the module, adds 4 pages and a view
 * (vaf_test, path vaf-test) with an autocomplete-enabled exposed title filter.
 * Run: php setup-test-view.php  (expects Backdrop at /opt/backdrop)
 */
define('BACKDROP_ROOT', '/opt/backdrop');
chdir(BACKDROP_ROOT);
$_SERVER['REMOTE_ADDR']='127.0.0.1'; $_SERVER['HTTP_HOST']='localhost:8080'; $_SERVER['SCRIPT_NAME']='/index.php';
require_once BACKDROP_ROOT . '/core/includes/bootstrap.inc';
backdrop_bootstrap(BACKDROP_BOOTSTRAP_FULL);
module_enable(array('views_autocomplete_filters'));
$old = views_get_view('vaf_test');
if ($old) {
  $old->delete();
}
// Create some nodes.
if (!db_query("SELECT 1 FROM {node} WHERE title = 'Apple pie'")->fetchField()) foreach (array('Apple pie', 'Apricot jam', 'Banana bread', 'Applesauce') as $t) {
  $n = entity_create('node', array('type' => 'page', 'title' => $t, 'uid' => 1, 'status' => 1));
  $n->save();
}
// Build a view with exposed title filter with autocomplete.
$view = new view();
$view->name = 'vaf_test';
$view->base_table = 'node';
$view->human_name = 'VAF test';
$view->new_display('default', 'Master', 'default'); $h = $view->display['default'];
$h->display_options['access']['type'] = 'perm';
$h->display_options['access']['perm'] = 'access content';
$h->display_options['exposed_form']['type'] = 'basic';
$h->display_options['style_plugin'] = 'default';
$h->display_options['row_plugin'] = 'fields';
$h->display_options['fields']['title']['id'] = 'title';
$h->display_options['fields']['title']['table'] = 'node';
$h->display_options['fields']['title']['field'] = 'title';
$f = array('id'=>'title','table'=>'node','field'=>'title','operator'=>'contains','exposed'=>TRUE,
  'expose'=>array('operator_id'=>'title_op','label'=>'Title','operator'=>'title_op','identifier'=>'title',
    'autocomplete_filter'=>1,'autocomplete_items'=>10,'autocomplete_min_chars'=>0,'autocomplete_field'=>'title',
    'autocomplete_raw_suggestion'=>1,'autocomplete_raw_dropdown'=>1,'autocomplete_dependent'=>0));
$h->display_options['filters']['title'] = $f;
$view->new_display('page', 'Page', 'page'); $p = $view->display['page'];
$p->display_options['path'] = 'vaf-test';
$view->save();
menu_rebuild();
echo "ok\n";
