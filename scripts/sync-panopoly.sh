#!/usr/bin/env bash
# Copy the Panopoly modules from cellear/backdrop-panopoly into modules/panopoly/
# at a pinned commit (PANOPOLY_COMMIT). Backdrop has no profile inheritance,
# so the openatrium profile carries its own copy of Panopoly's modules.
#
# Usage: scripts/sync-panopoly.sh [commit]   (default: the commit in PANOPOLY_COMMIT)
# Then commit modules/panopoly/ and PANOPOLY_COMMIT together.
#
# Fix Panopoly bugs in backdrop-panopoly first and re-sync; don't edit
# modules/panopoly/ here.
set -euo pipefail
REPO="$(cd "$(dirname "$0")/.." && pwd)"
COMMIT="${1:-$(cat "$REPO/PANOPOLY_COMMIT")}"
SRC="$(mktemp -d)"
trap 'rm -rf "$SRC"' EXIT
git clone -q https://github.com/cellear/backdrop-panopoly.git "$SRC"
git -C "$SRC" checkout -q "$COMMIT"
rm -rf "$REPO/modules/panopoly"
mkdir -p "$REPO/modules/panopoly"
cp -a "$SRC/modules/." "$REPO/modules/panopoly/"
git -C "$SRC" rev-parse HEAD > "$REPO/PANOPOLY_COMMIT"
echo "modules/panopoly/ now at backdrop-panopoly $(cat "$REPO/PANOPOLY_COMMIT")"
