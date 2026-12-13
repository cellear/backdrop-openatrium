# Page manager existing pages

Lets Page manager (CTools) take over existing menu router paths, such as
`user/login` or `node`, so they can be given Panels variants. The original
page callback stays available as the "Existing page" content pane.

This is a Backdrop CMS port of the Drupal 7 module
[pm_existing_pages](https://www.drupal.org/project/pm_existing_pages),
version 7.x-1.4, made for the Backdrop Panopoly port.

## Requirements

- Page manager, from the Backdrop port of CTools.
- Panels is recommended, to build the overriding layouts.

## Installation

Install the module as usual, see
https://docs.backdropcms.org/documentation/extend-with-modules

## Usage

On Administer > Structure > Pages, click "Add existing page". Give the page a
label, choose an optional entity context and list the paths to override, one
per line. The "Search paths" box finds existing router paths as you type.
Then go back to Administer > Structure > Pages and enable the page you just
created.

Whether each existing page is enabled is stored in the
`pm_existing_pages.settings` config file (`disabled` map), instead of the
`pm_existing_pages_disabled_*` variables used in Drupal 7. An update hook
converts the old variables.

## Differences from Drupal 7

- Enabled/disabled state lives in config, not variables.
- The path search callback requires Backdrop's autocomplete token
  (`backdrop_valid_autocomplete_token()`, Backdrop 1.35.2 or later).
- The autocomplete overrides only apply to the "Search paths" field instead of
  replacing every autocomplete on the page.

## License

GPL v2 or later, see LICENSE.txt.

## Credits

- Drupal 7 module by swentel (https://www.drupal.org/u/swentel) and
  contributors.
- Backdrop port for the Backdrop Panopoly project.
