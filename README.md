<div align="center">

# 🖥️ OBS Professional Multiview

<div align="center">

[![English](https://img.shields.io/badge/English-EN-2980b9?style=for-the-badge)](README.md)
[![Español](https://img.shields.io/badge/Espa%C3%B1ol-ES-c0392b?style=for-the-badge)](README.es.md)
[![Português](https://img.shields.io/badge/Portugu%C3%AAs-PT-27ae60?style=for-the-badge)](README.pt.md)

</div>

**A broadcast-style multiview for OBS Studio: every scene live, audio meters, and ON AIR / REC / clock / mixer tiles in the same grid.**
**A broadcast-style multiview for OBS Studio: every scene live, audio meters, and ON AIR / REC / clock / mixer tiles in the same grid.**

[![Build](https://github.com/WieserchGT/OBS-Professional-Multiview/actions/workflows/build.yml/badge.svg)](https://github.com/WieserchGT/OBS-Professional-Multiview/actions/workflows/build.yml)
[![Latest release](https://img.shields.io/github/v/release/WieserchGT/OBS-Professional-Multiview?sort=date)](https://github.com/WieserchGT/OBS-Professional-Multiview/releases/latest)
[![Downloads](https://img.shields.io/github/downloads/WieserchGT/OBS-Professional-Multiview/total)](https://github.com/WieserchGT/OBS-Professional-Multiview/releases)
[![License: GPL v2+](https://img.shields.io/badge/license-GPL--2.0--or--later-blue.svg)](LICENSE)

![OBS Studio](https://img.shields.io/badge/OBS%20Studio-32.1%2B-302E31?logo=obsstudio&logoColor=white)
![Platforms](https://img.shields.io/badge/platforms-Windows%20%C2%B7%20macOS%20%C2%B7%20Linux-lightgrey)
![Tested](https://img.shields.io/badge/runtime%20tested-Windows%2011-informational)

[English](#english)

<img src="docs/images/02-status8.png" alt="Multiview Pro with ON AIR, REC, clock and mixer tiles" width="860">

<img src="docs/images/01-scenes8.png" alt="Scenes-only layout, native look" width="420">
<img src="docs/images/03-scenes24.png" alt="24-scene layout" width="420">

<img src="docs/images/05-settings.png" alt="Settings" width="330">
<img src="docs/images/07-updates.png" alt="Updates and change log" width="330">

<sub>Demo content and demo status values. Top: 8 tiles + status. Middle: scenes only (native look) and 24 scenes. Bottom: settings and updates.</sub>

</div>

---

## English

**Contents:** [Features](#features) · [Presets](#presets) · [Install](#install) · [Use](#use) · [Settings and updates](#settings-and-updates) · [Limits](#limits) · [Build](#build-from-source) · [License](#license)

### Features

- **Native look**: same tiles, outlines, safe areas and scene names as the built-in multiview; every scene drawn each frame.
- **Audio**: stereo meters with dB scale on program and preview; thin L/R meters on every scene tile (the loudest audio source of the scene); a mixer tile with the audio sources of the program scene (and of the preview scene in studio mode) and the global audio devices.
- **Status tiles**: ON AIR (time, bitrate, dropped frames, connection, service), REC (time, file, size), clock.
- **Editing in place**: click, double-click, drag to swap, right-click menu, click a tile name to pick its scene.
- **Remembers** preset, options and tile assignments per window and per scene collection.
- **Light**: nothing allocated per frame in the draw path; meters off means no audio work.
- **Languages**: Spanish (the default, with an embedded fallback) and English, following the OBS language.

### Presets

| Family | Scenes | Tiles |
| --- | --- | --- |
| Scenes only | 4 · 8 · 16 · 24 · 32 | program, preview, scenes (8 and 24 identical to native) |
| With status | 4 · 12 · 20 · 28 | program, preview, scenes, ON AIR, REC, clock, mixer |

<p align="center"><img src="docs/images/04-presets.png" alt="Preset picker" width="620"></p>

### Install

Download the zip for your system from [Releases](https://github.com/WieserchGT/OBS-Professional-Multiview/releases/tag/v1.2.1) and unzip it into the plugins folder. Close OBS first. Needs OBS Studio 32.1 or newer (tested on 32.2 and 33.0.0).

| OS | Zip | Unzip into |
| --- | --- | --- |
| Windows, OBS 33 or newer | `obs-multiview-pro-1.2.1-windows-x64-obs33.zip` | `C:\ProgramData\obs-studio\plugins\` |
| Windows, OBS 32.1 or 32.2 | `obs-multiview-pro-1.2.1-windows-x64-obs32.zip` | `C:\ProgramData\obs-studio\plugins\` |
| macOS | `obs-multiview-pro-1.2.1-macos-universal.zip` | `~/Library/Application Support/obs-studio/plugins/` |
| Linux, Ubuntu 26.04, OBS 33 or newer | `obs-multiview-pro-1.2.1-ubuntu-26.04-x86_64-obs33.zip` | `~/.local/share/obs-studio/plugins/` |
| Linux, Ubuntu 24.04, OBS 32.1 or 32.2 | `obs-multiview-pro-1.2.1-ubuntu-24.04-x86_64.zip` | `~/.config/obs-studio/plugins/` |

The archives include the locale files. Keep them in the plugin's data folder: `obs-multiview-pro/data/locale/` on Windows and Linux, or `obs-multiview-pro.plugin/Contents/Resources/locale/` on macOS. Both `en-US.ini` and `es-ES.ini` must remain there.

`SHA256SUMS.txt` lists the checksums. The binaries are not signed: on macOS allow the plugin in *System Settings → Privacy & Security*, or run `xattr -dr com.apple.quarantine obs-multiview-pro.plugin`. The Linux zips are for Ubuntu with the OBS Studio PPA (not Flatpak or Snap); OBS 33 supports Ubuntu 26.04 and newer only.

The two Windows zips hold the same plugin and differ only in folder layout: OBS 33 reads `obs-multiview-pro\obs-multiview-pro.dll` and marks the old `bin\64bit` layout as *Legacy*, OBS 32 reads only `bin\64bit`. Install one of them; when you move from OBS 32 to 33, delete the old `obs-multiview-pro` folder first and unzip the OBS 33 zip. The Ubuntu 26.04 zip is built against OBS 33 (the PPA offers only OBS 33 there) and OBS 32 refuses it: on Linux OBS 32 users take the Ubuntu 24.04 zip. The Linux folder of the new layout comes from the OBS 33 source code, not from OBS documentation yet.

### Use

Open **Tools → Multiview** (several windows are allowed), then right-click the window.

| Action | Result |
| --- | --- |
| Click a scene tile | Studio mode: set preview. Otherwise: set program |
| Double-click (studio mode) | Preview, then transition to program |
| Drag a tile onto another | Swap the two scenes |
| Right-click | Layout, assign/remove scene, meters, meters on scene tiles, safe areas, always on top, settings |
| Click a tile name | Choose the scene for that tile |

Scenes with *Show in Multiview* off are skipped, like the native multiview.

### Settings and updates

**Tools → Multiview Settings...** (or right-click → *Settings...*):

- **Appearance**: border colour (the frame under the tiles), label opacity (default 50 %, 0 hides labels and the click-on-name menu), meter opacity (default 100 %), audio meters on the scene tiles (default on, shown where the window's meters are on), multiview windows always on top (default off; the settings dialog stays above them). Changes show live in every window.
- **Updates**: *Check for updates* now, or automatically once a day (on by default, never while streaming or recording). A newer version shows its change log and *Open download page*; *Skip this version* stops the reminder. An automatic check never opens a window: it adds a log line and an *Update available* menu entry.
- **Privacy**: a check is one HTTPS request to `api.github.com`, sending only the plugin version in the User-Agent (GitHub sees your IP, as for any connection). Nothing is downloaded or installed. To turn it off clear *Check for updates automatically*. Details in [SECURITY.md](SECURITY.md).

### Limits

- Runtime-tested on **Windows 11 with OBS 32.2 and 33.0.0** only (Direct3D 11). macOS and Linux builds compile and pass the unit tests on CI but have never been run: reports are welcome.
- Linux under Wayland: the Ubuntu 24.04 zip leaves the window empty (it needs Qt 6.9, that build uses 6.4); start OBS with `QT_QPA_PLATFORM=xcb`. The Ubuntu 26.04 zip is built with Qt 6.10 and include the Wayland path, which has not been run yet.
- Meters: program follows the program mix (track 1); preview and scene tiles show the loudest audio source of their scene (post-fader; the audio sources the OBS mixer lists for a scene, plus those of nested scenes and groups). A scene has no audio of its own: sources that only play on air (media set to *Restart when activated*) stay silent off air. At most 128 metered sources per window (mixer, preview, then tiles in order); the rest are noted in the OBS log.
- Mixer tile: at most 7 sources beside PGM (global devices first, then the program scene, then the preview scene); the rest are left out and noted in the OBS log.
- *CACHE* shows the output congestion (OBS has no cache indicator). No NDI state tile.
- Each open multiview window meters its sources on its own (one volmeter per source per window); a hidden or minimised window does no audio work.
- With *always on top*, OBS's own dialogs (properties, settings) can open behind the multiview, as with OBS's projectors kept on top.

### Build from source

```
cmake --preset windows-x64        # or macos | ubuntu-x86_64
cmake --build --preset windows-x64
ctest --test-dir build_x64 -C RelWithDebInfo
```

CMake downloads OBS, its dependencies and Qt on Windows and macOS. On Ubuntu install `libobs-dev`, `qt6-base-dev`, `qt6-base-private-dev` and `libcurl4-openssl-dev` first. More in [docs/ci-notes.md](docs/ci-notes.md) and [docs/dev-environment-notes.md](docs/dev-environment-notes.md). To add a language see [CONTRIBUTING.md](CONTRIBUTING.md).

### License

GPL-2.0-or-later, see [LICENSE](LICENSE).

[Issues](https://github.com/WieserchGT/OBS-Professional-Multiview/issues) · [Security](SECURITY.md) · [Changelog](CHANGELOG.md) · [Contributing](CONTRIBUTING.md)
