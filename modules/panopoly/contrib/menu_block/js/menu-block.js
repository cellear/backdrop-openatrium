(function ($) {

Backdrop.behaviors.menu_block = {
  attach: function (context, settings) {
    // This behavior attaches by ID, so is only valid once on a page.
    if ($('#menu-block-settings.menu-block-processed').length) {
      return;
    }
    $('#menu-block-settings', context).addClass('menu-block-processed');

    // Show the "display options" if javascript is on.
    $('.form-item-display-options.form-type-radios>label, [class*="form-item-"][class*="display-options"].form-type-radios>label', context).addClass('element-invisible');
    $('.form-item-display-options.form-type-radios, [class*="form-item-"][class*="display-options"].form-type-radios', context).show();
    // Make the radio set into a jQuery UI buttonset.
    var $displayOptions = $('#menu-block-settings', context).find('[id$="display-options"]').first();
    if ($displayOptions.length && $.fn.buttonset) {
      $displayOptions.buttonset();
    }

    // Override the default show/hide animation for Form API states.
    $('#menu-block-settings', context).on('state:visible', function(e) {
      if (e.trigger) {
        e.stopPropagation(); /* Stop the handler further up the tree. */
        $(e.target).closest('.form-item, .form-wrapper')[e.value ? 'slideDown' : 'slideUp']('fast');
      }
    });

    // Synchronize the display of menu and parent item selects.
    $('.menu-block-parent-mlid', context).on('change', function() {
      var menuItem = $(this).val().split(':');
      $('.menu-block-menu-name').val(menuItem[0]);
    });
    $('.menu-block-menu-name', context).on('change', function() {
      $('.menu-block-parent-mlid').val($(this).val() + ':0');
    });
  }
};

})(jQuery);
