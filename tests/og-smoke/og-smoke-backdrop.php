<?php
/**
 * @file
 * Runs og-smoke.php on a Backdrop site: php og-smoke-backdrop.php <root>
 */
$root = isset($argv[1]) ? $argv[1] : '/opt/backdrop';
chdir($root);
define('BACKDROP_ROOT', getcwd());
$_SERVER['HTTP_HOST'] = 'localhost';
$_SERVER['REMOTE_ADDR'] = '127.0.0.1';
$_SERVER['REQUEST_METHOD'] = 'GET';
$_SERVER['SCRIPT_NAME'] = '/index.php';
require_once 'core/includes/bootstrap.inc';
backdrop_bootstrap(BACKDROP_BOOTSTRAP_FULL);
require __DIR__ . '/og-smoke.php';
