# Panopoly notes

Vendored from backdrop-contrib/simple_gmap tag `1.x-1.2.1`. Panopoly D7 pins
1.5; the Backdrop port is based on an older D7 line (no `apikey` or
`static_scale` settings, which Panopoly's map widget sets but doesn't need).

Panopoly patch applied by hand: drupal.org #2902178,
`simple_gmap-iframe-title-2902178-19.patch` (formatter setting `iframe_title`,
default "Google Map of [address]", printed as the iframe's `title`). The D7
patch doesn't apply as-is: the Backdrop template lives in `templates/` and
uses a different iframe URL.
