#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
FQBN="${FQBN:-rp2040:rp2040:rpipico2w}"
mkdir -p "$ROOT/releases"
for v in 8led-green:8:CRGB::Green 16led-purple:16:CRGB::Purple 32led-blue:32:CRGB::Blue 32led-red:32:CRGB::Red 64led-amber:64:CRGB::Orange; do
  IFS=: read -r slug n col <<< "$v"
  TMP="$(mktemp -d)"
  arduino-cli compile --fqbn "$FQBN" --build-property "compiler.cpp.extra_flags=-DPIEBOX_NUM_LEDS=$n -DPIEBOX_DATA_PIN=2 -DPIEBOX_IDLE_COLOR=$col" --output-dir "$TMP" "$ROOT/fastled_adalight"
  cp "$TMP/fastled_adalight.ino.uf2" "$ROOT/releases/rp2350-adalight-gpio2-${slug}.uf2"
  rm -rf "$TMP"
done
(cd "$ROOT/releases" && sha256sum *.uf2 > SHA256SUMS.txt)
