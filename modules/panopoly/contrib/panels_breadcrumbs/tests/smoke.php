<?php
// Usage: php smoke.php <backdrop-root>
define('BACKDROP_ROOT', $argv[1]);
chdir(BACKDROP_ROOT);
$_SERVER['HTTP_HOST'] = 'localhost:8080';
$_SERVER['REMOTE_ADDR'] = '127.0.0.1';
$_SERVER['SCRIPT_NAME'] = '/index.php';
$_SERVER['REQUEST_METHOD'] = 'GET';
require_once BACKDROP_ROOT . '/core/includes/bootstrap.inc';
backdrop_bootstrap(BACKDROP_BOOTSTRAP_FULL);
error_reporting(E_ALL);
$errors = array();
set_error_handler(function ($no, $str, $file, $line) use (&$errors) {
  $errors[] = "$str at $file:$line";
  return TRUE;
});
$fail = 0;
function check($label, $ok) {
  global $fail;
  echo ($ok ? 'PASS ' : 'FAIL ') . $label . "\n";
  if (!$ok) { $fail++; }
}

// Enable.
$ok = module_enable(array('panels_breadcrumbs'));
check('module_enable(panels_breadcrumbs) with dependencies', $ok && module_exists('panels_breadcrumbs') && module_exists('panels'));
$info = system_get_info('module', 'panels_breadcrumbs');
check('.info parsed (backdrop = 1.x, package Panels)', $info['backdrop'] === '1.x' && $info['package'] === 'Panels');

// Contexts as CTools would provide them.
ctools_include('context');
$node = entity_create('node', array('type' => 'page', 'title' => 'My & Page', 'uid' => 1, 'status' => 1));
$node->save();
$ctx = ctools_context_create('entity:node', $node);
$ctx->keyword = 'node';
$ctx->identifier = 'Node being viewed';
$contexts = array('argument_entity_id:node_1' => $ctx);
$GLOBALS['_pb_test_contexts'] = $contexts;

// 1. Build breadcrumb with Home, a linked crumb, a <none> crumb, and a
// keyword-substituted title.
$conf = array(
  'panels_breadcrumbs_state' => 1,
  'panels_breadcrumbs_titles' => "Section\n\n%node:title",
  'panels_breadcrumbs_paths' => "about\n<none>",
  'panels_breadcrumbs_home' => 1,
);
$crumbs = panels_breadcrumbs_build_breadcrumb($conf, $contexts, TRUE);
print_r($crumbs);
check('3 crumbs built (Home, Section, title)', count($crumbs) === 3);
check('Home links to front', strpos($crumbs[0], 'href="/"') !== FALSE && strpos($crumbs[0], '>Home<') !== FALSE);
check('Section links to /about', strpos($crumbs[1], 'href="/about"') !== FALSE);
check('Keyword substituted, <none> rendered as span', strpos($crumbs[2], '<span') === 0 && strpos($crumbs[2], 'My &amp; Page') !== FALSE);
check('Global breadcrumb overridden', backdrop_get_breadcrumb() === $crumbs);
$html = theme('breadcrumb', array('breadcrumb' => $crumbs));
check('theme(breadcrumb) renders', strpos($html, 'breadcrumb') !== FALSE && strpos($html, 'About') === FALSE && strpos($html, 'Section') !== FALSE);

// 2. Static cache: first active configuration wins.
$again = panels_breadcrumbs_build_breadcrumb(array('panels_breadcrumbs_titles' => 'Other', 'panels_breadcrumbs_paths' => ''), $contexts);
check('First configuration wins (static)', $again === $crumbs);
backdrop_static_reset('panels_breadcrumbs_build_breadcrumb');
$nohome = panels_breadcrumbs_build_breadcrumb(array('panels_breadcrumbs_titles' => 'Only', 'panels_breadcrumbs_paths' => '', 'panels_breadcrumbs_home' => 0), $contexts);
check('Home omitted when disabled; empty path → <none>', count($nohome) === 1 && strpos($nohome[0], '<span') === 0);
backdrop_static_reset('panels_breadcrumbs_build_breadcrumb');

// 3. Variant operations alter inserts Breadcrumb after Context.
$ops = array('children' => array('summary' => array(), 'context' => array(), 'content' => array()));
panels_breadcrumbs_page_manager_variant_operations_alter($ops, NULL);
check('Breadcrumb operation inserted after context', array_keys($ops['children']) === array('summary', 'context', 'breadcrumb', 'content'));

// 4. Variant form builds and renders.
$form_state = array('handler' => (object) array('conf' => $conf), 'task' => array(), 'subtask' => array());
function pb_real_variant_form($form, &$form_state) { return $form + panels_breadcrumbs_partial_configuration_form($form_state['handler']->conf, $GLOBALS['_pb_test_contexts']); }
$built_state = $form_state + array('build_info' => array('args' => array()), 'no_redirect' => TRUE);
$form = backdrop_build_form('pb_real_variant_form', $built_state);
$rendered = backdrop_render($form);
check('Variant form renders with substitutions table', strpos($rendered, '%node:title') !== FALSE && strpos($rendered, 'Breadcrumb titles') !== FALSE);
$form_state['values'] = array('panels_breadcrumbs_state' => 1, 'panels_breadcrumbs_titles' => 'A', 'panels_breadcrumbs_paths' => 'b', 'panels_breadcrumbs_home' => 0);
panels_breadcrumbs_variant_breadcrumb_form_submit($form, $form_state);
check('Variant form submit stores conf on handler', $form_state['handler']->conf['panels_breadcrumbs_titles'] === 'A' && $form_state['handler']->conf['panels_breadcrumbs_home'] === 0);

// 5. hook_ctools_render_alter sets the breadcrumb for a Page Manager page.
ctools_include('context-task-handler');
backdrop_static_reset('panels_breadcrumbs_build_breadcrumb');
panels_breadcrumbs_ctools_render_alter(array(), NULL, array('handler' => (object) array('conf' => $conf, 'name' => 'test_handler'), 'contexts' => $contexts));
check('ctools_render_alter sets breadcrumb', count(backdrop_get_breadcrumb()) === 3);

// 6. page_breadcrumb content type override.
$plugin = array('name' => 'page_breadcrumb');
panels_breadcrumbs_ctools_plugin_pre_alter($plugin, array());
check('page_breadcrumb plugin overridden', $plugin['render callback'] === 'panels_breadcrumbs_page_breadcrumb_content_type_render' && !empty($plugin['all contexts']));
backdrop_static_reset('panels_breadcrumbs_build_breadcrumb');
page_manager_get_current_page(array('handler' => (object) array('conf' => $conf)));
$block = panels_breadcrumbs_page_breadcrumb_content_type_render('', array(), array(), $contexts);
check('Pane falls back to variant conf', strpos($block->content, 'Section') !== FALSE);
backdrop_static_reset('panels_breadcrumbs_build_breadcrumb');
$paneconf = array('panels_breadcrumbs_state' => 1, 'panels_breadcrumbs_titles' => 'Pane crumb', 'panels_breadcrumbs_paths' => 'x', 'panels_breadcrumbs_home' => 0);
$block = panels_breadcrumbs_page_breadcrumb_content_type_render('', $paneconf, array(), $contexts);
check('Pane-level conf overrides variant', strpos($block->content, 'Pane crumb') !== FALSE && strpos($block->content, 'Section') === FALSE);
$fs = array('conf' => $paneconf, 'contexts' => $contexts, 'plugin' => $plugin);
$f = panels_breadcrumbs_page_breadcrumb_content_type_edit_form(array(), $fs);
check('Pane edit form has admin title field', isset($f['settings']['panels_breadcrumbs_admin_title']));
$fs_built = $fs + array('build_info' => array('args' => array()), 'no_redirect' => TRUE);
$built = backdrop_build_form('panels_breadcrumbs_page_breadcrumb_content_type_edit_form', $fs_built);
check('Pane edit form renders', strpos(backdrop_render($built), 'Administrative title') !== FALSE);
$fs['values'] = $paneconf + array('panels_breadcrumbs_admin_title' => 'Mine');
panels_breadcrumbs_page_breadcrumb_content_type_edit_form_submit($f, $fs);
check('Pane edit form submit copies defaults', $fs['conf']['panels_breadcrumbs_admin_title'] === 'Mine');
check('Admin title', panels_breadcrumbs_page_breadcrumb_content_type_admin_title('', $fs['conf']) == 'Breadcrumb - <em>Mine</em>');
check('Admin info', panels_breadcrumbs_page_breadcrumb_content_type_admin_info('', $paneconf)->title == 'Overrides variant level configuration.');

// 6b. Real CTools plugin system picks up the override.
ctools_include('content');
$real = ctools_get_content_type('page_breadcrumb');
check('ctools_get_content_type(page_breadcrumb) uses our render callback', !empty($real) && $real['render callback'] === 'panels_breadcrumbs_page_breadcrumb_content_type_render');
backdrop_static_reset('panels_breadcrumbs_build_breadcrumb');
$out = ctools_content_render('page_breadcrumb', 'page_breadcrumb', $paneconf, array(), array(), $contexts);
check('ctools_content_render(page_breadcrumb) renders pane crumb', is_object($out) && strpos($out->content, 'Pane crumb') !== FALSE);

// 7. Disable/uninstall.
module_disable(array('panels_breadcrumbs'));
backdrop_uninstall_modules(array('panels_breadcrumbs'));
check('Disable + uninstall', !module_exists('panels_breadcrumbs'));

check('No PHP notices/warnings/errors', empty($errors));
foreach ($errors as $e) { echo "  $e\n"; }
echo $fail ? "$fail FAILED\n" : "ALL PASSED\n";
exit($fail ? 1 : 0);
