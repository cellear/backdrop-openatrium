/**
 * @file
 * Media WYSIWYG plugin for Backdrop's core CKEditor 5.
 *
 * Backdrop port: replaces the D7 wysiwyg-module plugin (js/wysiwyg-media.js,
 * wysiwyg_plugins/media.inc). The toolbar button "Media browser" opens the
 * media browser, then the style selector, and inserts the chosen file as an
 * inline widget. Stored text keeps the D7 format: a JSON macro
 * [[{"type":"media","fid":...}]] that media_wysiwyg's "media_filter" filter
 * renders. In the editor the macro is a widget showing the file's preview.
 *
 * Data flow:
 * - Loading data: each macro in the HTML is swapped for
 *   <span data-media-macro="(URI-encoded macro)"></span> before CKEditor
 *   parses it; that span upcasts to the "mediaWysiwyg" model element.
 * - Getting data: the element downcasts to the same span, and the span is
 *   swapped back for the macro text (HTML-escaped, as D7's jQuery
 *   serialization stored it).
 * - Previews come from Backdrop.settings.tagmap (built on the server for
 *   existing content, see media_wysiwyg_pre_render_text_format()) or from the
 *   style selector's rendered format for new insertions.
 */
(function ($, Backdrop, CKEditor5) {

  "use strict";

  var MACRO_REGEX = /\[\[\{[\s\S]*?\}\]\]/g;
  var SPAN_REGEX = /<span data-media-macro="([^"]*)"><\/span>/g;

  /**
   * Preview markup for macros, keyed by the (decoded) macro text.
   */
  var previews = {};

  /**
   * Decodes HTML entities in a string of text.
   */
  function decodeEntities(text) {
    if (text.indexOf('&') === -1) {
      return text;
    }
    var textarea = document.createElement('textarea');
    textarea.innerHTML = text;
    return textarea.value;
  }

  /**
   * Escapes text for use in HTML text content.
   */
  function escapeText(text) {
    return text.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
  }

  /**
   * Encodes a macro for an attribute value: only [A-Za-z0-9%_.-] remain, so
   * the HTML writer has nothing to escape (it writes ' as &apos;).
   */
  function encodeMacro(macro) {
    return encodeURIComponent(macro).replace(/[!'()*~]/g, function (c) {
      return '%' + c.charCodeAt(0).toString(16).toUpperCase();
    });
  }

  /**
   * Decodes an attribute value written by encodeMacro().
   */
  function decodeMacro(encoded) {
    return decodeURIComponent(decodeEntities(encoded));
  }

  /**
   * Parses a macro into its file info object, or returns null.
   */
  function parseMacro(macro) {
    try {
      return JSON.parse(macro.slice(2, -2));
    }
    catch (e) {
      return null;
    }
  }

  /**
   * Replaces media macros in HTML with placeholder spans.
   */
  function macrosToPlaceholders(html) {
    if (typeof html !== 'string' || html.indexOf('[[') === -1) {
      return html;
    }
    var tagmap = Backdrop.settings.tagmap || {};
    return html.replace(MACRO_REGEX, function (raw) {
      if (raw.indexOf('"type":"media"') === -1) {
        return raw;
      }
      var macro = decodeEntities(raw);
      if (!parseMacro(macro)) {
        return raw;
      }
      if (!previews[macro]) {
        previews[macro] = tagmap[raw] || tagmap[macro] || tagmap[escapeText(macro)] || '';
      }
      return '<span data-media-macro="' + encodeMacro(macro) + '"></span>';
    });
  }

  /**
   * Replaces placeholder spans in HTML with media macros.
   */
  function placeholdersToMacros(html) {
    if (typeof html !== 'string' || html.indexOf('data-media-macro') === -1) {
      return html;
    }
    return html.replace(SPAN_REGEX, function (match, encoded) {
      return escapeText(decodeMacro(encoded));
    });
  }

  /**
   * Applies a function to editor data, which is a string or an object of
   * strings keyed by root name.
   */
  function mapData(data, callback) {
    if (typeof data === 'string') {
      return callback(data);
    }
    if (data && typeof data === 'object') {
      var mapped = {};
      Object.keys(data).forEach(function (root) {
        mapped[root] = callback(data[root]);
      });
      return mapped;
    }
    return data;
  }

  /**
   * Returns the preview markup for a macro.
   */
  function previewMarkup(macro) {
    if (previews[macro]) {
      return previews[macro];
    }
    var info = parseMacro(macro) || {};
    return '<span class="media-wysiwyg-missing">' + Backdrop.checkPlain(Backdrop.t('Media file @fid', {'@fid': info.fid || '?'})) + '</span>';
  }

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
   * The command that opens the media browser and inserts media.
   */
  class MediaWysiwygCommand extends CKEditor5.Command {
    refresh() {
      const model = this.editor.model;
      const selected = model.document.selection.getSelectedElement();
      this.value = (selected && selected.is('element', 'mediaWysiwyg')) ? selected.getAttribute('mediaMacro') : null;
      this.isEnabled = model.schema.findAllowedParent(model.document.selection.getFirstPosition(), 'mediaWysiwyg') !== null;
    }

    execute() {
      const editor = this.editor;
      const selection = editor.model.document.selection;
      const settings = Backdrop.settings.media || {};
      const command = this;
      const linkText = selection.isCollapsed ? '' : selectedText(selection);

      // Remember the selection: the dialogs move focus out of the editor.
      const ranges = Array.from(selection.getRanges()).map(function (range) {
        return editor.model.createRange(range.start, range.end);
      });

      if (!Backdrop.media || !Backdrop.media.popups || !settings.wysiwyg_allowed_attributes) {
        window.alert(Backdrop.t('The media browser is not available.'));
        return;
      }

      var mediaFile;

      // Change the display settings of a selected media element.
      if (this.value) {
        mediaFile = parseMacro(this.value);
        if (!mediaFile) {
          return;
        }
        command.selectStyle(mediaFile, linkText, ranges);
      }
      // Choose a file in the media browser, then its display settings.
      else {
        Backdrop.media.popups.mediaBrowser(function (mediaFiles) {
          command.selectStyle(mediaFiles[0], linkText, ranges);
        }, {id: 'media_wysiwyg'});
      }
    }

    /**
     * Opens the style selector for a file and inserts the result.
     *
     * Mirrors D7's InsertMedia.onSelect() and InsertMedia.insert().
     */
    selectStyle(mediaFile, linkText, ranges) {
      const editor = this.editor;
      Backdrop.media.popups.mediaStyleSelector(mediaFile, function (formattedMedia) {
        var element = Backdrop.media.filter.create_element(formattedMedia.html, {
          fid: mediaFile.fid,
          view_mode: formattedMedia.type,
          attributes: mediaFile.attributes,
          fields: formattedMedia.options,
          link_text: linkText
        });
        var markup = Backdrop.media.filter.outerHTML(element);
        var macro = Backdrop.media.filter.create_macro(element);
        if (!macro) {
          return;
        }
        Backdrop.media.filter.ensure_tagmap()[macro] = markup;
        previews[macro] = markup;

        var mediaElement;
        editor.model.change(function (writer) {
          if (ranges.length) {
            writer.setSelection(ranges);
          }
          mediaElement = writer.createElement('mediaWysiwyg', {mediaMacro: macro});
          editor.model.insertObject(mediaElement, null, null, {setSelection: 'after'});
        });
        // The dialog closes (and moves focus) after this callback returns.
        // Focusing the editor syncs the selection from the DOM, so put the
        // caret after the new media again afterwards.
        window.setTimeout(function () {
          editor.editing.view.focus();
          if (mediaElement.root && mediaElement.root.rootName) {
            editor.model.change(function (writer) {
              writer.setSelection(mediaElement, 'after');
            });
          }
        }, 0);
      }, {});
    }
  }

  /**
   * The CKEditor 5 plugin providing the "mediaWysiwyg" toolbar button.
   */
  class MediaWysiwyg extends CKEditor5.Plugin {
    static get requires() {
      return [CKEditor5.Widget];
    }

    static get pluginName() {
      return 'MediaWysiwyg';
    }

    init() {
      const editor = this.editor;
      const config = editor.config.get('mediaWysiwyg') || {};

      editor.model.schema.register('mediaWysiwyg', {
        inheritAllFrom: '$inlineObject',
        allowAttributes: ['mediaMacro']
      });

      // Swap macros for placeholders when data is loaded, and back when it is
      // read. "init" is used for the initial data, "set" for setData().
      const toPlaceholders = function (evt, args) {
        args[0] = mapData(args[0], macrosToPlaceholders);
      };
      editor.data.on('init', toPlaceholders, {priority: 'high'});
      editor.data.on('set', toPlaceholders, {priority: 'high'});
      editor.data.on('get', function (evt) {
        evt.return = placeholdersToMacros(evt.return);
      }, {priority: 'low'});

      const conversion = editor.conversion;
      conversion.for('upcast').elementToElement({
        view: {
          name: 'span',
          attributes: {'data-media-macro': true}
        },
        model: function (viewElement, conversionApi) {
          var macro = decodeMacro(viewElement.getAttribute('data-media-macro'));
          return conversionApi.writer.createElement('mediaWysiwyg', {mediaMacro: macro});
        },
        converterPriority: 'highest'
      });

      conversion.for('dataDowncast').elementToElement({
        model: 'mediaWysiwyg',
        view: function (modelElement, conversionApi) {
          return conversionApi.writer.createEmptyElement('span', {
            'data-media-macro': encodeMacro(modelElement.getAttribute('mediaMacro'))
          });
        }
      });

      conversion.for('editingDowncast').elementToElement({
        model: {
          name: 'mediaWysiwyg',
          attributes: ['mediaMacro']
        },
        view: function (modelElement, conversionApi) {
          const writer = conversionApi.writer;
          const macro = modelElement.getAttribute('mediaMacro');
          const container = writer.createContainerElement('span', {
            'class': 'media-wysiwyg-widget'
          });
          const preview = writer.createRawElement('span', {'class': 'media-wysiwyg-preview'}, function (domElement) {
            domElement.innerHTML = previewMarkup(macro);
            // Links in the preview must not navigate away from the editor.
            $(domElement).find('a').attr('tabindex', '-1').on('click', function (e) {
              e.preventDefault();
            });
          });
          writer.insert(writer.createPositionAt(container, 0), preview);
          return CKEditor5.toWidget(container, writer, {label: Backdrop.t('Media')});
        }
      });

      editor.editing.mapper.on('viewToModelPosition', CKEditor5.viewToModelPositionOutsideModelElement(editor.model, function (viewElement) {
        return viewElement.hasClass('media-wysiwyg-widget');
      }));

      editor.commands.add('mediaWysiwyg', new MediaWysiwygCommand(editor));

      editor.ui.componentFactory.add('mediaWysiwyg', function () {
        const button = new CKEditor5.ButtonView();
        button.set({
          label: config.buttonLabel || Backdrop.t('Media browser'),
          tooltip: true,
          icon: config.icon || '<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 20 20"><path d="M2 4.5A1.5 1.5 0 0 1 3.5 3h9A1.5 1.5 0 0 1 14 4.5V6h-1.5V4.5h-9v7.25l2.4-2.4a.75.75 0 0 1 1.06 0L8 10.4V12H3.5v-.25zM5.75 8a1.25 1.25 0 1 0 0-2.5 1.25 1.25 0 0 0 0 2.5zM7.5 8.5A1.5 1.5 0 0 1 9 7h8.5A1.5 1.5 0 0 1 19 8.5v8a1.5 1.5 0 0 1-1.5 1.5H9a1.5 1.5 0 0 1-1.5-1.5zM9 8.5v6.3l2.6-2.6a.75.75 0 0 1 1.05 0l1.35 1.3 2.1-2.6a.75.75 0 0 1 1.17 0l.23.3V8.5zm2 1.75a1 1 0 1 0 2 0 1 1 0 0 0-2 0z"/></svg>'
        });
        const command = editor.commands.get('mediaWysiwyg');
        button.bind('isEnabled').to(command, 'isEnabled');
        button.bind('isOn').to(command, 'value', function (value) {
          return !!value;
        });
        button.on('execute', function () {
          editor.execute('mediaWysiwyg');
        });
        return button;
      });
    }
  }

  // Expose the plugin to the CKEditor5 namespace.
  CKEditor5.mediaWysiwyg = {
    'MediaWysiwyg': MediaWysiwyg
  };

})(jQuery, Backdrop, CKEditor5);
