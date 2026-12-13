# Panopoly notes

Vendored from backdrop-contrib/manualcrop tag `1.x-1.7.7` (Panopoly D7 pins 1.7).

Panopoly patch applied: drupal.org #3177209, `manualcrop-csp-3177209-5.patch`
(inline `onmousedown`/`onchange` handlers replaced by data attributes and
jQuery handlers). The patch's `manualcrop.js` hunks were applied to
`js/manualcrop.js` (the Backdrop port moved the file).

Needs `imagesloaded` and `imgareaselect` (backdrop-contrib, vendored next to
this module; they bundle their JS libraries, so no `libraries/` download).
