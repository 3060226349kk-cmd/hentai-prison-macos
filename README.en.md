# Hentai Prison · Native macOS Port

[简体中文](README.md) | [日本語](README.ja.md) | **English**

A native Apple Silicon macOS port of Qruppo's *Hentai Prison* (*ヘンタイ・プリズン*, Artemis Engine): native `arm64` code, OpenGL ES rendered on Metal via Google ANGLE, and CoreAudio AudioUnit output — without Wine, CrossOver, or Rosetta.

The runtime core builds on [SIRENA-Core/artemis-compat](https://github.com/SIRENA-Core/artemis-compat). This repository adds full 10-volume `pf6` archive chain support, PC/DX11/mobile shader translation (82 shaders verified), RFT3 gaiji bitmap + TTF mixed text rendering, Theora `.ogv` + `_m.ogv` alpha-mask playback, WMV3/WMAPro video decoding, native PC (`BOWX`/`BOWG`/`BOWS`) and `ARCV v2` (with BGM/SE continuity) save support, whitelist-only Full-CG unlock (including v1.0.2 gallery supplement with pre-import backup), and a config-driven native Objective-C++/AppKit macOS shell.

This repository **contains no game files or extracted icons**. Please purchase a legitimate copy of the game. Building and running only read your own game folder in place without modifying it or copying archives into the `.app`.

> Unofficial port, not affiliated with or endorsed by Qruppo.

## How it works

- `artemis_core`, Lua 5.1.5, and a minimal FFmpeg 7.1.1 build (WMV3 / WMAv2 / WMAPro / Ogg Theora / Vorbis / Opus) are statically built as `arm64` from verified upstream sources and linked into a single Mach-O binary with zero `/opt/homebrew` or `/usr/local` dylib dependencies.
- OpenGL ES uses ANGLE's Metal backend (`libEGL.dylib` and `libGLESv2.dylib`, BSD license), extracted from an installed Chrome, Edge, or Electron app and codesigned inside the bundle.
- The 10-volume `HENPRI.pfs` chain is mounted read-only in place. Saves, settings, backups, and logs live under `~/Library/Application Support/Hentai Prison/`.

## Tested environment

| Component | Version |
|---|---|
| Mac | Apple M1 Pro (MacBook Pro 16-inch) |
| OS | macOS 27.2.1 (26B131) |
| Xcode | 27.2 (27B52), Apple clang 21.0.0 |
| Homebrew (build tools only) | cmake 4.5.1, ninja 1.13.2 |

**Requirements**: Apple Silicon Mac with Xcode (or Command Line Tools). `LSMinimumSystemVersion` is macOS 14.0; verified in the environment above.

## Tested game edition

*Hentai Prison* v1.0.2 (`1600×900` stage, 10 `pf6` volumes, 9 ASF/WMV movies, 31 `.ogv` animations).

| File | SHA-256 |
|---|---|
| `HENPRI.pfs` | `51fa802b3c33a61a428c3edd941c6de2483e73ea52ae60028bc1c27d3e27d18f` |

Different hashes only mean that edition has not been tested yet.

## Dependencies

- Xcode (or Xcode Command Line Tools: `clang++`, `python3`, `iconutil`, `codesign`)
- Homebrew: `brew install cmake ninja`
- Any ANGLE-embedding app in `/Applications` (Google Chrome, Microsoft Edge, or an Electron app such as VS Code), or set `ANGLE_LIB_DIR` (`ANGLE_RESTAGE=1` forces re-extraction).
- Network access on the first build to download `ffmpeg-7.1.1.tar.xz` (SHA-256 verified) and Khronos GLES/EGL headers.

## Building

```sh
GAME_DIR="/path/to/HentaiPrison/game" ./scripts/pipeline.sh
```

- Runs the 6-stage checkpointed pipeline (environment check → static FFmpeg → 39 engine regression suites + offscreen real-asset Metal audit → atomic build & strict codesign of `~/Applications/Hentai Prison.app` → static/freshness checks), moving any existing bundle to `~/.Trash` for rollback. Override the output directory with `APP_OUT_DIR`.
- Options: `./scripts/pipeline.sh --force` (rerun stages while keeping `stage/ffmpeg` & `stage/angle`), `./scripts/pipeline.sh --from 4` (resume from app bundling).
- Optionally place a custom icon at `resources/AppIcon.icns`; otherwise a clean fallback icon is generated at build time.

## Running

- On first launch, if `~/Projects/Gal/HentaiPrison/game` is absent, a dialog prompts for the folder containing `HENPRI.pfs` and remembers your choice.
- Saves, settings, automatic ZIP backups, and logs: `~/Library/Application Support/Hentai Prison/` (`savedata/`, `Backups/`, `Logs/engine.log`). Set `HENPRI_HOME` to isolate test runs.
- Locked to a steady 60 fps by default on 120 Hz ProMotion panels; automatic tiered Retina 2× supersampling (`1600×900 → 3200×1800` internal FBO + 200% HiDPI font rasterization, preserving typewriter progress across scale transitions without extra menu toggles); notch-safe fullscreen (`⌃⌘F`) syncs bidirectionally with the in-game config menu and `iarsys64` resolution switching; lossless PNG screenshots (`⌘S` → `~/Pictures/Hentai Prison/`).
- Full-CG unlock merges only `g.script` from `_saves/全CG存档/saveg.dat` (with v1.0.2 gallery supplement) after flushing live settings and creating a ZIP backup — never touching progress slots or language preferences.
- In-game keys match Qruppo's `advkey.def`: distinct `Esc` (Config/Exit) and `Backspace` (Cancel), Return/`Z`, `Space` (hide text), `A` (auto), `S` (skip), `R`/`PageUp` (backlog), `V` (voice replay), `W` (menu), `Ctrl` (force skip), `F1`/`F2` (quick save/load), and `F3`–`F12`.

## Differences from upstream

Built on [SIRENA-Core/artemis-compat](https://github.com/SIRENA-Core/artemis-compat) (`f5b0c73` base):

- Added `host/`: `port_config.h` and offscreen ANGLE Metal asset auditor `audit_henpri_assets.cpp`
- Added `scripts/`: ANGLE staging, SHA-256 verified static FFmpeg 7.1.1 build, engine source-tree SHA freshness checks, and checkpointed build/verification pipeline
- Extended `engine/`: shared config-driven AppKit + ANGLE Metal host (`src/host/port_app.mm`) with automatic tiered Retina 2× FBO & 200% HiDPI font supersampling (20-page `GlyphAtlas`), RFT3 gaiji bitmap font + mixed TTF rendering, 0-byte Theora repeat-frame & `_m.ogv` alpha-mask compositing, `GlyphAtlas` shadows & CJK kerning, 8×8 alpha transparency sampling + `clickablethreshold` & opaque-backdrop click blocking, `FilterTag` gating on compiled `[jump]/[call]`, `[wait time=0]` / `[wait video=...]` / `[video loop=...]` & `[tweenset]` checkpoint/thumbnail hardening, orphan native `autosave.dat` indexing, `full_cg_unlock.zip` whitelist verification, v1.0.2 Full-CG supplement, and `ARCV v2` BGM/SE save-load continuity.

## Notes for AI agents

1. Ask the player for their legitimate game folder path first. Never copy or commit game files, saves, or extracted icons into the repository.
2. Verify hashes against the table above and notify the player if their edition is untested.
3. Run `GAME_DIR=… ./scripts/pipeline.sh` (confirm before replacing an existing `Hentai Prison.app`).
4. Check `state/pipeline.log` and `~/Library/Application Support/Hentai Prison/Logs/engine.log` when troubleshooting.

## Credits

- [SIRENA-Core/artemis-compat](https://github.com/SIRENA-Core/artemis-compat)
- ANGLE (Google), FFmpeg, Lua 5.1 (PUC-Rio), stb (Sean Barrett), bc7enc/bc7decomp (Richard Geldreich, Jr.)

## License

[GPL-3.0-or-later](LICENSE), matching upstream. Third-party notices are listed in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md). The license does not cover the game itself or its assets.
