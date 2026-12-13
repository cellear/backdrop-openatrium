(function ($) {
// The cbox_complete listener is bound once per page (D7 re-bound it on every
// behavior attach, so AJAX loads stacked duplicate handlers).
var mediaColorboxCompleteBound = false;
var enableAudioPlaylist = false;
/**
 * Media Colorbox behavior.
 */
Backdrop.behaviors.initMediaColorbox = {
  attach: function (context, settings) {
    if (typeof $.colorbox !== 'function') {
      console.log('You must install the Colorbox library.');
      return;
    }
    $('a.media-colorbox', context).once('init-media-colorbox', function() {

      // Merge Colorbox settings with Media Colorbox settings from data attributes.
      var options = jQuery.extend({}, settings.colorbox);
      var mediaColorboxSettings = {};
      if($(this).attr('data-mediaColorboxFixedWidth') > 0) {
        mediaColorboxSettings = {width: $(this).attr('data-mediaColorboxFixedWidth')};
        jQuery.extend(options, mediaColorboxSettings);
      }
      if($(this).attr('data-mediaColorboxFixedHeight') > 0){
        mediaColorboxSettings = {height: $(this).attr('data-mediaColorboxFixedHeight')};
        jQuery.extend(options, mediaColorboxSettings);
      }

      // Set up the callback and listener to go to to next slide
      $(this).colorbox(options);
      if($(this).attr('data-mediaColorboxAudioPlaylist') > 0){
        enableAudioPlaylist = true;
      }
    });

    // Set up the callback and listener to go to to next slide
    if (mediaColorboxCompleteBound) {
      return;
    }
    mediaColorboxCompleteBound = true;
    $(document).on('cbox_complete', function() {
      if(enableAudioPlaylist) {
        $("audio").on("ended", function(event) {
          setTimeout($.colorbox.next, 100);
        });
      }
      $("#cboxLoadedContent img").on("click", function (event) {
        setTimeout($.colorbox.next, 0);
      });
      $("#cboxLoadedContent img").css('cursor', 'pointer');
    });
  }
};
})(jQuery);
