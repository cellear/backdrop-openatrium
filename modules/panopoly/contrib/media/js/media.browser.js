/**
 * @file
 * Provides default functions for the media browser
 */

(function ($) {
namespace('Backdrop.media.browser');

Backdrop.media.browser.selectedMedia = [];
Backdrop.media.browser.mediaAdded = function () {};
Backdrop.media.browser.selectionFinalized = function (selectedMedia) {
  // This is intended to be overridden if a callee wants to be triggered
  // when the media selection is finalized from inside the browser.
  // This is used for the file upload form for instance.
};

Backdrop.behaviors.MediaBrowser = {
  attach: function (context) {
    if (Backdrop.settings.media && Backdrop.settings.media.selectedMedia) {
      Backdrop.media.browser.selectMedia(Backdrop.settings.media.selectedMedia);
      // Fire a confirmation of some sort.
      Backdrop.media.browser.finalizeSelection();
    }

    // Instantiate the tabs.
    var showFunc = function(event, ui) {
      // Store index of the tab being activated.
      if (parent_iframe = Backdrop.media.browser.getParentIframe(window)) {
        // Backdrop port: the tab list is not a direct child of
        // #media-tabs-wrapper (menu_local_tasks wraps it in a <nav>), so ask
        // the tabs widget for the active index.
        $(parent_iframe).attr('current_tab', $('#media-browser-tabset').tabs('option', 'active'));
      }
    };

    var activeTab = Backdrop.media.browser.tabFromHash();

    $('#media-browser-tabset').once('MediaBrowser').tabs({
      selected: activeTab, // jquery < 1.9
      active: activeTab, // jquery >= 1.9
      show: showFunc, // jquery ui < 1.8
      activate: showFunc, // jquery ui >= 1.8
      // Backdrop port: also store the tab before the switch animation ends,
      // so a form submitted right after switching tabs reopens on that tab.
      beforeActivate: function (event, ui) {
        if (parent_iframe = Backdrop.media.browser.getParentIframe(window)) {
          $(parent_iframe).attr('current_tab', ui.newTab.index());
        }
      }
    });

    $('.media-browser-tab').each( Backdrop.media.browser.validateButtons );

    // Keep keyboard focus from going to the browser chrome.
    $('body', context).once(function () {
      $(window).bind('keydown', function (event) {
        if (event.keyCode === 9) {
          var tabbables = $(':tabbable'),
              first = tabbables.filter(':first'),
              last = tabbables.filter(':last'),
              new_event;
          if ((event.target === last[0] && !event.shiftKey) || (event.target === first[0] && event.shiftKey)) {
            // If we're at the end of the tab list, then send a keyboard event
            // to the parent iframe.
            if (parent_iframe = Backdrop.media.browser.getParentIframe(window)) {
              $('.ui-dialog-titlebar-close', $(parent_iframe).closest('.ui-dialog')).focus();
              event.preventDefault();
              return false;
            }
          }
        }
      });
    });
  }
  // Wait for additional params to be passed in.
};

Backdrop.media.browser.getParentIframe = function (window) {
  var arrFrames = parent.document.getElementsByTagName("IFRAME");

  for (var i = 0; i < arrFrames.length; i++) {
    if (arrFrames[i].contentWindow === window) {
      return arrFrames[i];
    }
  }
}

/**
 * Get index of the active tab from window.location.hash
 */
Backdrop.media.browser.tabFromHash = function () {
  if (parent_iframe = Backdrop.media.browser.getParentIframe(window)) {
    return parseInt($(parent_iframe).attr('current_tab'), 10) || 0;
  }

  return 0;
};

Backdrop.media.browser.launch = function () {

};

Backdrop.media.browser.validateButtons = function() {
  // The media browser runs in an IFRAME. The Backdrop.media.popups.mediaBrowser()
  // function sets up the IFRAME and an "OK" button that is outside of the
  // IFRAME, so that its click handlers can destroy the IFRAME while retaining
  // information about what media items were selected. However, Drupal UI
  // convention is to place all action buttons on the same "line" at the bottom
  // of the form, so if the form within the IFRAME contains a "Submit" button or
  // other action buttons, then the "OK" button will appear below the IFRAME
  // which breaks this convention and is confusing to the user. Therefore, we
  // add a "Submit" button inside the IFRAME, and have its click action trigger
  // the click action of the corresponding "OK" button that is outside the
  // IFRAME. media.css contains CSS rules that hide the outside buttons.

  // If a submit button is present, another round-trip to the server is needed
  // before the user's selection is finalized. For these cases, when the form's
  // real Submit button is clicked, the server either returns another form for
  // the user to fill out, or else a completion page that contains or sets the
  // Backdrop.media.browser.selectedMedia variable. If the latter, then
  // Backdrop.media.popups.mediaBrowser.mediaBrowserOnLoad() auto-triggers the
  // "OK" button action to finalize the selection and remove the IFRAME.

  // We need to check for the fake submit button that is used on non-form based
  // pane content. On these items we need to bind the clicks so that media can
  // be selected or the window can be closed. This is still a hacky approach,
  // but it is a step in the right direction.

  $('a.button.fake-submit', this).once().bind('click', Backdrop.media.browser.submit);
};

Backdrop.media.browser.submit = function () {
  // @see Backdrop.media.browser.validateButtons().
  var buttons = $(parent.window.document.body).find('#mediaBrowser').parent('.ui-dialog').find('.ui-dialog-buttonpane button');
  buttons[0].click();

  // Return false to prevent the fake link "click" from continuing.
  return false;
}

Backdrop.media.browser.selectMedia = function (selectedMedia) {
  Backdrop.media.browser.selectedMedia = selectedMedia;
};

Backdrop.media.browser.selectMediaAndSubmit = function (selectedMedia) {
  Backdrop.media.browser.selectedMedia = selectedMedia;
  Backdrop.media.browser.submit();
};

Backdrop.media.browser.finalizeSelection = function () {
  if (!Backdrop.media.browser.selectedMedia) {
    throw new exception(Backdrop.t('Cannot continue, nothing selected'));
  }
  else {
    Backdrop.media.browser.selectionFinalized(Backdrop.media.browser.selectedMedia);
  }
};

}(jQuery));
