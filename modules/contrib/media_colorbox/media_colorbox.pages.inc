<?php
/**
 * @file
 * Media Colorbox pages callbacks.
 */

/**
 * Menu callback; Displays a given file inside a colorbox.
 */
function media_colorbox_callback($file, $view_mode, $langcode) {
  // access already handled in file_access
  $fview = file_view($file, $view_mode, $langcode);
  print backdrop_render($fview);
  // D7 printed and returned NULL, which ends the request without page
  // chrome; Backdrop would also print a "page not found" page for NULL.
  backdrop_exit();
}
