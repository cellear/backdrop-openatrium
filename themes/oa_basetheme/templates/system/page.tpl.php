<?php
/**
 * @file
 * Open Atrium Basetheme: the HTML document (D7 html.tpl.php).
 *
 * On Backdrop page.tpl.php wraps the rendered layout ($page). The D7
 * page.tpl.php chrome (navbar, toolbar, banner, space menu) is in
 * header.tpl.php; content regions come from the layout.
 *
 * @see template_preprocess_page()
 * @see oa_basetheme_preprocess_page()
 */
?><!DOCTYPE html>
<html<?php print backdrop_attributes($html_attributes); ?>>
  <head>
    <?php print backdrop_get_html_head(); ?>
    <title><?php print $head_title; ?></title>
    <?php print backdrop_get_css(); ?>
    <?php print backdrop_get_js(); ?>
  </head>
  <body class="<?php print implode(' ', $classes); ?>"<?php print backdrop_attributes($body_attributes); ?>>
    <?php print $page; ?>
    <?php print $page_bottom; ?>
    <?php print backdrop_get_js('footer'); ?>
  </body>
</html>
