<?php
/**
 * @file
 * Open Atrium Basetheme: site header (the "Header block").
 *
 * The site chrome of D7 oa_basetheme's page.tpl.php. When the OA toolbar mini
 * panel exists (oa_toolbar/oa_layouts) it replaces the navbar, as in D7.
 *
 * Variables (besides Backdrop's header.tpl.php ones: $logo, $site_name,
 * $site_slogan, $menu, $front_page):
 * - $oa_toolbar_panel: Rendered OA toolbar mini panel, if any.
 * - $mobile_buttons: OA toolbar mobile buttons, if any.
 * - $user_badge: OA toolbar user badge, if any.
 * - $oa_banner: Space banner, if any.
 * - $oa_space_menu: Space menu, if any.
 * - $main_menu: The main menu as a Bootstrap navbar dropdown.
 *
 * @see oa_basetheme_preprocess_header()
 */
?>
<?php if (!empty($oa_toolbar_panel)): ?>
  <div class="responsive-panels-region responsive-panels-region-top">
    <div class="oa-navbar navbar <?php print !empty($oa_toolbar_class) ? $oa_toolbar_class : ''; ?> <?php print !empty($oa_toolbar_sticky) ? $oa_toolbar_sticky : ''; ?>">
      <div class="navbar-inner">
        <?php if (!empty($mobile_buttons)): ?>
          <?php print $mobile_buttons; ?>
        <?php endif; ?>
        <?php print $oa_toolbar_panel; ?>
      </div>
    </div>
    <?php if (!empty($oa_banner)): ?>
      <?php print $oa_banner; ?>
    <?php endif; ?>
    <?php if (!empty($oa_space_menu)): ?>
      <?php print $oa_space_menu; ?>
    <?php endif; ?>
  </div>
<?php else: ?>
  <div id="navigation" class="oa-header-navbar navbar">
    <div class="navbar-inner clearfix">
      <?php if ($logo || $site_name): ?>
        <a href="<?php print $front_page; ?>" title="<?php print t('Home'); ?>" rel="home" id="logo" class="pull-left brand">
          <?php if ($logo): ?>
            <img src="<?php print $logo; ?>" alt="<?php print t('Home'); ?>" />
          <?php endif; ?>
          <?php if ($site_name): ?>
            <div id="site-name"><?php print $site_name; ?></div>
          <?php endif; ?>
        </a>
      <?php endif; ?>

      <?php if ($main_menu): ?>
        <nav id="main-menu" class="main-menu pull-left" role="navigation" aria-label="<?php print t('Main menu'); ?>">
          <?php print $main_menu; ?>
        </nav>
      <?php endif; ?>

      <?php if (!empty($user_badge)): ?>
        <?php print $user_badge; ?>
      <?php elseif ($menu): ?>
        <nav class="header-menu pull-right" aria-label="<?php print t('User menu'); ?>">
          <?php print $menu; ?>
        </nav>
      <?php endif; ?>
    </div>
  </div>
  <?php if ($site_slogan): ?>
    <div class="header-site-slogan"><?php print $site_slogan; ?></div>
  <?php endif; ?>
  <?php if (!empty($oa_banner)): ?>
    <?php print $oa_banner; ?>
  <?php endif; ?>
  <?php if (!empty($oa_space_menu)): ?>
    <?php print $oa_space_menu; ?>
  <?php endif; ?>
<?php endif; ?>
