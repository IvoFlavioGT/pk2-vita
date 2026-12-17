#!/usr/bin/env bash
# Compiles one Pekka Kana 2 source file for the PS Vita (called by build-vita.sh).
set -u
VITASDK="${VITASDK:-/c/vitasdk}"
BIN="$VITASDK/bin"
SRC=src
BUILD=build-vita
VITA=vita

src="$1"
obj="$BUILD/${src#$SRC/}"
obj="${obj%.cpp}.o"
[ -f "$obj" ] && [ "$obj" -nt "$src" ] && [ "$obj" -nt "$VITA/compile-one.sh" ] && exit 0
mkdir -p "$(dirname "$obj")"

"$BIN/arm-vita-eabi-g++" \
  -std=gnu++17 -O2 -mcpu=cortex-a9 -fno-strict-aliasing -w -Wno-psabi -include climits \
  -DPK2_USE_ZIP -DPK2_USE_LUA \
  '-DPK2_VERSION="1.5.4-vita"' '-DCOMMIT_HASH="vita"' \
  -I"$SRC" -I"$VITA/include" \
  -I"$VITASDK/arm-vita-eabi/include/SDL2" \
  -I"$VITASDK/arm-vita-eabi/include" \
  -c "$src" -o "$obj" || { echo "FAILED: $src"; exit 1; }
