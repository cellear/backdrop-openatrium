(function ($) {

  Backdrop.behaviors.PanelsAccordionStyle = {
    attach: function (context, settings) {
      for (region_id in Backdrop.settings.accordion) {
        var accordion = Backdrop.settings.accordion[region_id];
        if (jQuery('#'+region_id).hasClass("ui-accordion")) {
          jQuery('#'+region_id).accordion("refresh");
        } else {
          jQuery('#'+region_id).accordion(accordion.options);
        }
      }
    }
  };

})(jQuery);
