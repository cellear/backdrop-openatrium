<?php
/**
 * @file
 * Open Atrium Basetheme: comment, as a Bootstrap media object.
 *
 * @see template_preprocess_comment()
 * @see oa_basetheme_preprocess_comment()
 */
?>
<div class="<?php print implode(' ', $classes); ?> clearfix"<?php print backdrop_attributes($attributes); ?>>
  <div class="media">
    <?php print $user_picture; ?>

    <div class="media-body">
      <?php if ($title_display): ?>
        <?php print render($title_prefix); ?>
        <h4 class="<?php print implode(' ', $title_classes); ?>"><?php print $title; ?></h4>
        <?php print render($title_suffix); ?>
      <?php endif; ?>

      <div class="submitted">
        <?php print $permalink; ?>
        <?php if ($new): ?>
          <span class="new pull-right"><?php print $new; ?></span>
        <?php endif; ?>
        <?php print $submitted; ?>
      </div>

      <div class="content"<?php print backdrop_attributes($content_attributes); ?>>
        <?php
          // We hide the links now so that we can render them later.
          hide($content['links']);
          print render($content);
        ?>
        <?php if ($signature): ?>
        <div class="user-signature clearfix">
          <?php print $signature; ?>
        </div>
        <?php endif; ?>
      </div>

      <?php print render($content['links']); ?>
    </div> <!-- ./media-body -->

  </div> <!-- ./media -->
</div>
