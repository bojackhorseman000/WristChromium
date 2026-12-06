#!/usr/bin/env bash
set -euo pipefail
if [[ $# -lt 1 || $# -gt 2 ]]; then echo "Usage: $0 /path/to/chromium/src [arm64|arm]" >&2; exit 2; fi
SRC=$(cd "$1" && pwd)
ARCH=${2:-arm64}
[[ "$ARCH" == arm64 || "$ARCH" == arm ]] || { echo 'Use arm64 or arm' >&2; exit 2; }
DIR=$(cd "$(dirname "$0")" && pwd)
for tool in gn autoninja python3; do command -v "$tool" >/dev/null || { echo "Missing $tool (install depot_tools first)" >&2; exit 1; }; done
[[ -f "$SRC/BUILD.gn" ]] || { echo 'Invalid Chromium src directory' >&2; exit 1; }
python3 "$DIR/patch.py" "$SRC"
cd "$SRC"
OUT="out/Wrist-${ARCH}"
gn gen "$OUT" --args="target_os=\"android\" target_cpu=\"${ARCH}\" is_debug=false is_component_build=false symbol_level=0"
autoninja -C "$OUT" chrome_public_apk
find "$OUT/apks" -maxdepth 1 -type f -name '*.apk' -print
