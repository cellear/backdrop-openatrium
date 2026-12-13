<?php
// Smoke test: run from the Backdrop root with `php <path>/smoke.php`.
define("BACKDROP_ROOT", getcwd()); $_SERVER["REMOTE_ADDR"]="127.0.0.1"; $_SERVER["HTTP_HOST"]="localhost";
require_once BACKDROP_ROOT."/core/includes/bootstrap.inc"; backdrop_bootstrap(BACKDROP_BOOTSTRAP_FULL);
// Same logic as panopoly_test's moduleHasDependencyAtKey() step.
function step($module, $dependency, $key) {
  if (!module_exists($module)) throw new Exception("$module is not enabled.");
  if (!module_exists($dependency)) throw new Exception("$dependency is not enabled.");
  $info = drupal_parse_info_file(drupal_get_path('module', $module) . '/' . $module . '.info');
  if ($info['dependencies'][$key] != $dependency) throw new Exception("$module did not have $dependency dependency at $key position");
}
step('panopoly_core', 'taxonomy', '0'); echo "SCENARIO panopoly_core_dependencies: PASS\n";
echo "vocab: "; var_dump((bool) taxonomy_vocabulary_load('panopoly_categories'));
echo "field: ", field_info_field('field_featured_image')['type'], "\n";
echo "instance: ", field_info_instance('taxonomy_term','field_featured_image','panopoly_categories')['label'], "\n";
echo "table: "; var_dump(db_table_exists('field_data_field_featured_image'));
echo "roles: ", implode(',', array_keys(user_roles())), "\n";
echo "formats: ", config_get('system.date','formats.panopoly_day.pattern'), ' | ', config_get('system.date','formats.medium.pattern'), "\n";
echo "path: ", config_get('path.settings','taxonomy_term_panopoly_categories_pattern'), "\n";
$v = views_get_view('panopoly_taxonomy'); echo "view valid: "; var_dump($v->validate());
$t = entity_create('taxonomy_term', array('vocabulary'=>'panopoly_categories','name'=>'News')); taxonomy_term_save($t);
echo "term alias: ", backdrop_get_path_alias('taxonomy/term/'.$t->tid), "\n";
echo "menu login: ", db_query("select count(*) from {menu_links} where link_path='user/login' and menu_name='user-menu'")->fetchField(), "\n";
echo "watchdog errors: ", db_query("select count(*) from {watchdog} where severity <= 3")->fetchField(), "\n";
