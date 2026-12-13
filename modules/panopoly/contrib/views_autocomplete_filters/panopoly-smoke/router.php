<?php
$p = parse_url($_SERVER['REQUEST_URI'], PHP_URL_PATH);
if ($p !== '/' && file_exists('/opt/backdrop' . $p) && !is_dir('/opt/backdrop' . $p)) return false;
$_GET['q'] = ltrim(urldecode($p), '/');
$_SERVER['SCRIPT_NAME'] = '/index.php';
chdir('/opt/backdrop');
require '/opt/backdrop/index.php';
