#!/usr/bin/env bash
# Pekka Kana 2 - PS Vita build (VitaSDK on Windows Git Bash or Linux/macOS).
#   ./build-vita.sh          -> bin/PekkaKana2-vita.vpk
#   ./build-vita.sh clean
set -u

VITASDK="${VITASDK:-/c/vitasdk}"
export VITASDK
BIN="$VITASDK/bin"
export PATH="$BIN:$PATH"

TITLEID="PK2V00001"
APPNAME="Pekka Kana 2"
VERSION="01.54"

SRC=src
BUILD=build-vita
OUT=bin
VITA=vita
ELF="$BUILD/pekka-kana-2.elf"
VELF="$BUILD/pekka-kana-2.velf"
EBOOT="$BUILD/eboot.bin"
SFO="$BUILD/param.sfo"
VPK="$OUT/PekkaKana2-vita.vpk"

if [ "${1:-}" = "clean" ]; then rm -rf "$BUILD" "$OUT"; exit 0; fi

mkdir -p "$BUILD" "$OUT"

echo "== Compiling $(find "$SRC" -name '*.cpp' | wc -l) files"
if ! find "$SRC" -name '*.cpp' -print0 | xargs -0 -n1 -P8 bash "$VITA/compile-one.sh" ; then
  echo "Compile failed"
  exit 1
fi

echo "== Linking"
"$BIN/arm-vita-eabi-g++" $(find "$BUILD" -name '*.o') \
  -L"$VITA/lib" -L"$VITASDK/arm-vita-eabi/lib" \
  -Wl,--start-group \
  -lSDL2_image -lSDL2_mixer -lwebp -lwebpdemux -lxmp-lite -lmodplug \
  -lFLAC -lvorbisfile -lvorbis -logg -lopusfile -lopus -lpng16 -ljpeg \
  -lzip -lz -lbz2 -llzma -lzstd -lssl -lcrypto -lSDL2 \
  -Wl,--end-group \
  -lSceGxm_stub -lSceDisplay_stub -lSceCtrl_stub -lSceAppMgr_stub \
  -lSceAppUtil_stub -lSceAudio_stub -lSceAudioIn_stub -lSceSysmodule_stub \
  -lSceIofilemgr_stub -lSceCommonDialog_stub -lSceTouch_stub -lSceHid_stub \
  -lSceMotion_stub -lScePower_stub -lSceProcessmgr_stub \
  -llua -lm -lpthread -Wl,-q -o "$ELF" || { echo "Link failed"; exit 1; }

echo "== Creating SELF"
"$BIN/vita-elf-create" "$ELF" "$VELF" || exit 1
"$BIN/vita-make-fself" "$VELF" "$EBOOT" || exit 1

echo "== Creating param.sfo"
"$BIN/vita-mksfoex" -s "TITLE_ID=$TITLEID" -d ATTRIBUTE2=12 "$APPNAME" "$SFO" || exit 1

echo "== Packing VPK"
"$BIN/vita-pack-vpk" -s "$SFO" -b "$EBOOT" \
  -a "$VITA/sce_sys/icon0.png=sce_sys/icon0.png" \
  -a "$VITA/sce_sys/livearea/contents/bg0.png=sce_sys/livearea/contents/bg0.png" \
  -a "$VITA/sce_sys/livearea/contents/startup.png=sce_sys/livearea/contents/startup.png" \
  -a "$VITA/sce_sys/livearea/contents/template.xml=sce_sys/livearea/contents/template.xml" \
  -a "res=res" \
  "$VPK" || exit 1

ls -la "$VPK" "$EBOOT"
echo "Done: $VPK"
