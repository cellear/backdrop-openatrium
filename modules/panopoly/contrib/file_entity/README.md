# File Entity (Backdrop compatibility layer)

Drupal 7 File Entity API on top of Backdrop core file entities. Backdrop core
already contains file_entity's features; this module adds the D7 function
names, paths, form IDs, weighted file display chains fed by
`hook_file_default_displays()`, and a few Views fields and tokens, so D7
modules such as Media and Panopoly can run with few changes.

See [PORTING.md](PORTING.md).
