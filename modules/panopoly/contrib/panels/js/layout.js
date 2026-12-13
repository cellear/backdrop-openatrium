/**
 * @file layout.js
 *
 * Contains javascript to make layout modification a little nicer.
 */

(function ($) {
  Drupal.Panels.Layout = {};
  Drupal.Panels.Layout.autoAttach = function() {
    $('div.form-item div.layout-icon').click(function() {
      $widget = $('input', $(this).parent());
      // Toggle if a checkbox, turn on if a radio.
      $widget.prop('checked', !$widget.prop('checked') || $widget.is('input[type=radio]'));
    });
  };

  $(Drupal.Panels.Layout.autoAttach);
})(jQuery);
