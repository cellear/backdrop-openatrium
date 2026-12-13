<?php
/**
 * @file
 * Open Atrium Basetheme: node.
 *
 * Backdrop's node.tpl.php variables; comments are in $comments (Backdrop),
 * not $content['comments'] (D7).
 *
 * @see template_preprocess_node()
 */
?>
<article id="node-<?php print $node->nid; ?>" class="<?php print implode(' ', $classes); ?> clearfix"<?php print backdrop_attributes($attributes); ?> role="article">

  <?php print render($title_prefix); ?>
  <?php if (!$page && !empty($title)): ?>
    <h2<?php print !empty($title_attributes) ? backdrop_attributes($title_attributes) : ""; ?>>
      <?php if (!empty($node_url)): ?>
        <a href="<?php print $node_url; ?>" rel="bookmark"><?php print $title; ?></a>
      <?php else: ?>
        <?php print $title; ?>
      <?php endif; ?>
    </h2>
  <?php endif; ?>
  <?php print render($title_suffix); ?>

  <?php if ($display_submitted): ?>
    <footer class="meta submitted">
      <?php print $user_picture; ?>
      <?php print $submitted; ?>
    </footer>
  <?php endif; ?>

  <div class="content clearfix"<?php print backdrop_attributes($content_attributes); ?>>
    <?php
      // We hide the links now so that we can render them later.
      hide($content['links']);
      print render($content);
    ?>
  </div>

  <?php
    // Remove the "Add new comment" link on the teaser page or if the comment
    // form is being displayed on the same page.
    if ($teaser || !empty($comments['comment_form'])) {
      unset($content['links']['comment']['#links']['comment-add']);
    }
    // Only display the wrapper div if there are links.
    $links = render($content['links']);
    if ($links):
  ?>
    <div class="link-wrapper">
      <?php print $links; ?>
    </div>
  <?php endif; ?>

  <?php if (!empty($comments)): ?>
    <section class="comments" id="comments">
      <?php if (!empty($comments['comments'])): ?>
        <?php print render($comments['comments']); ?>
      <?php endif; ?>
      <?php if (!empty($comments['comment_form'])): ?>
        <?php print render($comments['comment_form']); ?>
      <?php endif; ?>
    </section>
  <?php endif; ?>

</article>
