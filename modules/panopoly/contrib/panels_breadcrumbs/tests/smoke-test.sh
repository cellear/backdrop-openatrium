#!/usr/bin/env bash
# Smoke test for the panels_breadcrumbs port.
#
# The D7 module ships no tests. This enables panels_breadcrumbs (with the
# CTools, Page Manager and Panels ports in modules/contrib), exercises every
# hook and callback except the Panelizer ones, then uninstalls it. Fails on
# any PHP notice, warning or error.
#
# Usage: smoke-test.sh [backdrop-root]   (default /opt/backdrop, built by
# scripts/dev-setup.sh with this profile linked in profiles/panopoly)
set -euo pipefail
SITE="${1:-/opt/backdrop}"
HERE="$(cd "$(dirname "$0")" && pwd)"
cd "$SITE"
php "$HERE/smoke.php" "$SITE"
