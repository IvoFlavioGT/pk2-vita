# Pekka Kana 2 for PS Vita

A native PS Vita port of the current **Pekka Kana 2 1.5.x** (the official
`pk2_greta` repository). It compiles the game's own C++ code for the Vita's
ARM CPU and uses SDL2 for video, sound and game files. It does not wrap the
Android version and does not need any plugins, ROMs or original data files:
the game assets are in the VPK.

## Install

1. Copy `bin/PekkaKana2-vita.vpk` to your Vita (USB or FTP).
2. Install it with VitaShell. The title ID is `PK2V00001`.
3. Start "Pekka Kana 2" from the LiveArea.

Game files are in `app0:/res` (inside the VPK). Saves, settings and the log
are written to `ux0:data/pekka-kana-2/`.

## Controls

| Vita | Action |
| --- | --- |
| D-pad | Move / menu navigation |
| Cross | Attack / confirm |
| Square | Second attack |
| Triangle | Open gift / confirm |
| Circle, Start | Back / pause |
| L | Walk slowly |
| R | Cycle gifts |
| Select | Toggle HUD |
| Left analog stick | Move the mouse pointer (menus) |
| Front touchscreen | Tap = left click, drag = move pointer |

The menus (main menu, episode select, options) use the mouse pointer: move it
with the left analog stick or a finger, then tap/press Cross to click.

## Build from source

Requirements:

- VitaSDK (tested with 2026.08, GCC 15.2.0) in `C:/vitasdk` or `/usr/local/vitasdk`
  (or set `VITASDK`)
- VitaSDK packages: `vdpm install sdl2 sdl2_image sdl2_mixer libzip`
- Lua 5.4 static library for ARMvita: `vita/lib/liblua.a` and headers in
  `vita/include/` are already in this tree (Lua 5.4.7, built without
  `LUA_USE_POSIX`).
- Git Bash on Windows (or bash on Linux/macOS)

```sh
bash build-vita.sh          # builds bin/PekkaKana2-vita.vpk
bash build-vita.sh clean
```

`Makefile.vita` is a small wrapper around the same script if you have `make`.

Build files added for the Vita port:

- `src/engine/vita_input.{hpp,cpp}` - SceCtrl + SceTouch to SDL key/mouse bridge
- `src/engine/PInput.cpp` - virtual key/mouse state and pointer position on Vita
- `src/engine/Piste.cpp` - calls the input bridge each frame, no haptics/joystick init
- `src/engine/PRender.cpp`, `src/engine/render/PSdl.cpp` - fullscreen window, software fallback
- `src/engine/PFilesystem.cpp` - `app0:/res` assets, `ux0:data/pekka-kana-2` data
- `vita/` - LiveArea assets, param.sfo helper script, per-file compile script
- `build-vita.sh`, `Makefile.vita` - build and VPK packaging

## Notes

- The port has been compiled and packaged, but has not yet been run on Vita
  hardware or in an emulator.
- Original game: Janne Kivilahti / Piste Gamez. SDL2 port and maintenance:
  Samuli Tuomola, Danilo Lemos, SaturninTheAlien and contributors.
