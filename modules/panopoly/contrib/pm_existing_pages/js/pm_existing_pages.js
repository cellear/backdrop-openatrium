/**
 * @file
 * Page manager existing pages - autocomplete overrides for the path search.
 *
 * Backdrop port: the overrides only act on the "Search paths" field; every
 * other autocomplete keeps core behavior.
 */

(function ($) {

  'use strict';

  var CLOSE = 'close_pm_existing_pages_suggestions';
  var originalSelect = Backdrop.jsAC.prototype.select;
  var originalHidePopup = Backdrop.jsAC.prototype.hidePopup;
  var originalSearch = Backdrop.ACDB.prototype.search;

  function isPathHelper(ac) {
    return ac && ac.input && ac.input.id === 'edit-path-helper';
  }

  function isPathHelperDb(db) {
    return db && db.uri && db.uri.indexOf('admin/structure/existing-pages/find') !== -1;
  }

  /**
   * Clicking a suggestion toggles it in the "Paths" textarea.
   */
  Backdrop.jsAC.prototype.select = function (node) {
    if (!isPathHelper(this)) {
      return originalSelect.apply(this, arguments);
    }
    var value = $(node).data('autocompleteValue');
    if (value === CLOSE) {
      this.hidePopup(CLOSE);
      return;
    }
    var current = $('#edit-paths').val();
    var paths = current.length > 0 ? current.split("\n") : [];
    if ($.inArray(value, paths) === -1) {
      paths.push(value);
    }
    else {
      paths = $.grep(paths, function (path) { return path !== value; });
    }
    $('#edit-paths').val(paths.join("\n"));
  };

  /**
   * The popup stays open (to pick several paths) until "Close popup".
   */
  Backdrop.jsAC.prototype.hidePopup = function (keycode) {
    if (!isPathHelper(this)) {
      return originalHidePopup.apply(this, arguments);
    }
    if (keycode === CLOSE) {
      var popup = this.popup;
      this.popup = null;
      $(popup).fadeOut('fast', function () { $(popup).remove(); });
      $(this.ariaLive).empty();
      this.selected = false;
    }
  };

  /**
   * Performs a cached and delayed search, encoding "/" as %1B so that web
   * servers that refuse encoded slashes still pass the request.
   */
  Backdrop.ACDB.prototype.search = function (searchString) {
    if (!isPathHelperDb(this)) {
      return originalSearch.apply(this, arguments);
    }
    var db = this;
    this.searchString = searchString;

    searchString = searchString.replace(/^\s+|\.{2,}\/|\s+$/g, '');
    if (searchString.length <= 0 ||
      searchString.charAt(searchString.length - 1) === ',') {
      return;
    }

    if (this.cache[searchString]) {
      return this.owner.found(this.cache[searchString]);
    }

    if (this.timer) {
      clearTimeout(this.timer);
    }
    this.timer = setTimeout(function () {
      db.owner.setStatus('begin');
      $.ajax({
        type: 'GET',
        url: Backdrop.sanitizeAjaxUrl(db.uri + '/' + encodeURIComponent(searchString).replace(/%2F/g, '%1B')),
        data: db.token ? { token: db.token } : null,
        dataType: 'json',
        jsonp: false,
        success: function (matches) {
          if (typeof matches.status === 'undefined' || matches.status !== 0) {
            db.cache[searchString] = matches;
            if (db.searchString === searchString) {
              db.owner.found(matches);
            }
            db.owner.setStatus('found');
          }
        },
        error: function (xmlhttp) {
          Backdrop.displayAjaxError(Backdrop.ajaxError(xmlhttp, db.uri));
        }
      });
    }, this.delay);
  };

})(jQuery);
