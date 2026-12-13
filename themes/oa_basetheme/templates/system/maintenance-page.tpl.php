<?php
/**
 * @file
 * Open Atrium Basetheme: maintenance and install pages.
 *
 * @see template_preprocess_maintenance_page()
 * @see oa_basetheme_preprocess_maintenance_page()
 */
?><!DOCTYPE html>
<html<?php print backdrop_attributes($html_attributes); ?>>
  <head>
    <?php print backdrop_get_html_head(); ?>
    <title><?php print $head_title; ?></title>
    <?php print backdrop_get_css(); ?>
    <?php print backdrop_get_js(); ?>
  </head>
  <body class="<?php print implode(' ', $classes); ?>">
    <?php if (!empty($site_name)): ?>
      <div class="jumbotron">
        <div class="container">
          <h1><?php print $site_name; ?></h1>
        </div>
      </div>
    <?php endif; ?>
    <main class="main container">
      <div class="row">
        <?php if (!empty($sidebar)): ?>
          <div class="col-md-3 sidebar hidden-sm hidden-xs">
            <?php print $sidebar; ?>
          </div>
        <?php endif ?>
        <div class="<?php print !empty($sidebar) ? 'col-md-9' : 'col-md-12'; ?>">
          <?php if (!empty($title)): ?>
            <div class="page-header clearfix">
              <h1 class="pull-left"><?php print $title; ?></h1>
              <?php if (isset($steps)): ?>
                <h4 class="pull-right"><?php print $steps; ?></h4>
              <?php endif; ?>
            </div>
          <?php endif; ?>
          <?php if (!empty($messages)): print $messages; endif; ?>
          <?php print $content; ?>
        </div>
      </div>
    </main>
    <?php if (!empty($footer)): ?>
      <footer role="contentinfo" class="container">
        <?php print $footer; ?>
      </footer>
    <?php endif; ?>
  </body>
</html>
