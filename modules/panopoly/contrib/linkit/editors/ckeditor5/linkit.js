/**
 * @file
 * Linkit plugin for Backdrop's core CKEditor 5.
 *
 * Backdrop port: replaces the D7 CKEditor 4 plugin (editors/ckeditor) and the
 * wysiwyg/TinyMCE integration. The toolbar button "Link to content" opens the
 * Linkit dashboard (js/linkit.js) for the profile assigned to the text format;
 * the "ckeditor5" dialog helper below writes the link back into the editor.
 * Link attributes (title, target, class, id, rel) are stored through core's
 * BackdropLink plugin, which this plugin depends on.
 */
(function ($, Backdrop, CKEditor5) {

  "use strict";

  /**
   * Returns the text of a non-collapsed model selection.
   */
  function selectedText(selection) {
    var text = '';
    for (const range of selection.getRanges()) {
      for (const item of range.getItems()) {
        if (item.is('$textProxy') || item.is('$text')) {
          text += item.data;
        }
      }
    }
    return text;
  }

  /**
   * Maps a Linkit link object onto the editor (model) and inserts it.
   */
  function insertLink(editor, link) {
    var path = $.trim(link.path || '');
    if (!path) {
      return;
    }
    var attributes = {};
    $.each(link.attributes || {}, function (name, value) {
      if (value) {
        attributes[name] = value;
      }
    });

    var model = editor.model;
    var selection = model.document.selection;
    var linkCommand = editor.commands.get('link');

    // A collapsed selection outside a link: insert new linked text, using the
    // title of the chosen search result (D7 "linkContent") or the path.
    if (selection.isCollapsed && !linkCommand.value) {
      var content = Backdrop.settings.linkit.currentInstance.linkContent || path;
      var extraAttributes = editor.config.get('backdropLink.extraAttributes') || {};
      model.change(function (writer) {
        var modelAttributes = Object.fromEntries(selection.getAttributes());
        modelAttributes.linkHref = path;
        $.each(extraAttributes, function (modelName, attributeName) {
          if (attributes[attributeName]) {
            modelAttributes[modelName] = attributes[attributeName];
          }
        });
        var position = selection.getFirstPosition();
        writer.insertText(content, modelAttributes, position);
        var end = position.getShiftedBy(content.length);
        writer.setSelection(end);
        Object.keys(modelAttributes).forEach(function (key) {
          if (key === 'linkHref' || extraAttributes.hasOwnProperty(key)) {
            writer.removeSelectionAttribute(key);
          }
        });
      });
    }
    // A selected text range, or the caret inside an existing link: let the
    // link command (extended by BackdropLink to take attributes) update it.
    else {
      editor.execute('link', path, {}, null, attributes);
    }
    editor.editing.view.focus();
  }

  /**
   * Dialog helper used by the Linkit dashboard (see js/linkit.dashboard.js).
   */
  Backdrop.linkit.registerDialogHelper('ckeditor5', {
    init: function () {},

    /**
     * Populates the dashboard with the link under the caret, if any.
     */
    afterInit: function () {
      var editor = Backdrop.settings.linkit.currentInstance.editor;
      if (!editor) {
        return;
      }
      var linkCommand = editor.commands.get('link');
      if (linkCommand.value) {
        var extraAttributes = editor.config.get('backdropLink.extraAttributes') || {};
        var link = {path: linkCommand.value, attributes: {}};
        $.each(extraAttributes, function (modelName, attributeName) {
          if (linkCommand[modelName]) {
            link.attributes[attributeName] = linkCommand[modelName];
          }
        });
        Backdrop.linkit.populateFields(link);
      }
    },

    insertLink: function (link) {
      insertLink(Backdrop.settings.linkit.currentInstance.editor, link);
    }
  });

  /**
   * The CKEditor 5 plugin providing the "linkit" toolbar button.
   */
  class Linkit extends CKEditor5.Plugin {
    init() {
      const editor = this.editor;
      const config = editor.config.get('linkit') || {};

      editor.ui.componentFactory.add('linkit', function () {
        const button = new CKEditor5.ButtonView();
        button.set({
          label: config.buttonLabel || Backdrop.t('Link to content'),
          tooltip: true,
          // Keyboard and Behat access by label.
          withText: false,
          icon: '<svg width="20" height="20" viewBox="0 0 20 20" xmlns="http://www.w3.org/2000/svg"><path d="m11.1 6.3 1.6-1.6c1.3-1.3 3.3-1.3 4.6 0s1.3 3.3 0 4.6l-2.6 2.6c-1.3 1.3-3.3 1.3-4.6 0l-.5-.5 1.1-1.1.5.5c.7.7 1.7.7 2.4 0l2.6-2.6c.7-.7.7-1.7 0-2.4s-1.7-.7-2.4 0l-1.6 1.6zm-2.2 7.4-1.6 1.6c-1.3 1.3-3.3 1.3-4.6 0s-1.3-3.3 0-4.6l2.6-2.6c1.3-1.3 3.3-1.3 4.6 0l.5.5-1.1 1.1-.5-.5c-.7-.7-1.7-.7-2.4 0l-2.6 2.6c-.7.7-.7 1.7 0 2.4s1.7.7 2.4 0l1.6-1.6z"/><circle cx="15.5" cy="15.5" r="3.5"/><path d="m14 15.5 1 1 2-2" stroke="#fff" stroke-width="1.2" fill="none"/></svg>'
        });
        const linkCommand = editor.commands.get('link');
        button.bind('isEnabled').to(linkCommand, 'isEnabled');
        button.bind('isOn').to(linkCommand, 'value', function (value) {
          return !!value;
        });
        button.on('execute', function () {
          if (!config.profile || typeof Backdrop.settings.linkit === 'undefined') {
            window.alert(Backdrop.t('Could not find the Linkit profile.'));
            return;
          }
          const selection = editor.model.document.selection;
          Backdrop.settings.linkit.currentInstance = {
            editor: editor,
            profile: config.profile,
            enabled_profiles: config.enabledProfiles || {},
            source: editor.sourceElement ? editor.sourceElement.id : '',
            helper: 'ckeditor5',
            linkContent: selection.isCollapsed ? '' : selectedText(selection)
          };
          Backdrop.linkit.createModal();
        });
        return button;
      });
    }
  }

  // Expose the plugin to the CKEditor5 namespace.
  CKEditor5.linkit = {
    'Linkit': Linkit
  };

})(jQuery, Backdrop, CKEditor5);
