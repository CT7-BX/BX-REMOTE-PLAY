#!/usr/bin/env bash
set -euo pipefail
# Publish only the PS4-native public dashboard. Legacy mobile, simulator,
# WHEP and external-client assets remain outside the deployed site.
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
dest="${1:-$root/_site}"
if [[ "$dest" != /* ]]; then dest="$root/$dest"; fi
case "$dest" in "$root"|"$root/"|"/") echo "Refusing unsafe deployment output directory" >&2; exit 2;; esac
if [[ -d "$dest" && -n "$(ls -A "$dest")" ]]; then echo "Refusing nonempty output directory: $dest" >&2; exit 3; fi
mkdir -p "$dest/remote"
cp "$root/index.html" "$dest/index.html"
assets=(index.html pair-core.js pair-client.js native-updates.js health-center.js diagnostics.js site-ui.js site-v2.css manifest.webmanifest icon.svg)
for item in "${assets[@]}"; do
  test -s "$root/remote/$item" || { echo "Missing public asset $item" >&2; exit 1; }
  cp "$root/remote/$item" "$dest/remote/$item"
done
touch "$dest/.nojekyll"
echo "BX Native PS4 dashboard staged: ${#assets[@]} assets"
