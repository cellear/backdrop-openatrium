<?php
/**
 * @file
 * Router for PHP's built-in web server, for local/cloud testing only.
 *
 * Without a router, `php -S` mishandles some clean URLs (single-segment paths
 * such as /node), which makes SimpleTests fail for reasons unrelated to the
 * code under test.
 *
 * Usage, from the Backdrop root:
 *   php -S localhost:8080 -t . /path/to/profiles/openatrium/scripts/php-router.php
 */

$path = parse_url($_SERVER['REQUEST_URI'], PHP_URL_PATH);
$file = $_SERVER['DOCUMENT_ROOT'] . rawurldecode($path);

// Let the built-in server serve real files (CSS, JS, images) directly.
if ($path !== '/' && is_file($file)) {
  return FALSE;
}

// Decode like Apache's mod_rewrite does, so paths such as
// node%3Apage%3Adefault reach menu callbacks as node:page:default.
// Keep an explicit ?q= on the front controller (machine-name.js calls
// /?q=system/transliterate/...); Apache passes it through too.
if ($path !== '/' || !isset($_GET['q'])) {
  $_GET['q'] = rawurldecode(ltrim($path, '/'));
}
$_SERVER['SCRIPT_NAME'] = '/index.php';
$_SERVER['SCRIPT_FILENAME'] = $_SERVER['DOCUMENT_ROOT'] . '/index.php';
chdir($_SERVER['DOCUMENT_ROOT']);
require 'index.php';
