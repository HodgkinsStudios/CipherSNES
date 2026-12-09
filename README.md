<div align="center">

<img src="assets/CipherSNES_icon.png" width="320" alt="CipherSNES: HodgkinsStudios Super Nintendo emulator logo">

# CipherSNES

**Super Nintendo / Super Famicom emulator**  
**HodgkinsStudios · C++17 · Ubuntu Linux · v0.2 prerelease**

[![Linux CI](https://github.com/HodgkinsStudios/CipherSNES/actions/workflows/linux-ci.yml/badge.svg)](https://github.com/HodgkinsStudios/CipherSNES/actions/workflows/linux-ci.yml)
[![Latest release](https://img.shields.io/github/v/release/HodgkinsStudios/CipherSNES?include_prereleases&label=release)](https://github.com/HodgkinsStudios/CipherSNES/releases)
![C++17](https://img.shields.io/badge/C%2B%2B-17-informational)
[![MIT License](https://img.shields.io/badge/license-MIT-green)](LICENSE)

[Build instructions](docs/PLATFORMS.md) · [Diagnostic accuracy (current)](docs/ACCURACY_CURRENT.md) · [Game compatibility (current)](docs/COMPATIBILITY_CURRENT.md) · [Changelog](CHANGELOG.md)

</div>


## About

CipherSNES is a C++17 Super Nintendo / Super Famicom emulator with a reusable emulation core and desktop frontends. The default Linux desktop frontend follows CipherSMS’s SDL2 interface, adapted for SNES hardware. The previous Linux X11 and GTK3/SDL2 frontends remain optional fallbacks.

The emulator is under active development; current code must not be interpreted as complete cycle-accurate SNES hardware emulation.

## Capabilities

- CPU: 65C816 execution, interrupt handling, DMA/HDMA and cartridge bus
- Video: SNES PPU rendering and presentation
- Audio: SPC700/S-DSP emulation and SDL2 audio output
- Cartridges: ROM file loading and supported ROMs in ZIP archives
- Input: configurable keyboard controls and supported SDL2 gamepads
- Persistence: user-local save data and emulator settings
- Additional hardware: selected enhancement-chip functionality under development

Features have differing degrees of completeness; see [the current accuracy report](docs/ACCURACY_CURRENT.md) for evidence and limitations.

## Platform support

Native Ubuntu Linux is the development target. The CipherSMS-style SDL2 desktop is the default frontend; legacy X11 and GTK3/SDL2 launchers remain optional. Native desktop metadata and the approved PNG/PPM branding are retained.

## Build from source

You will need CMake 3.20 or newer and a C++17 compiler. Linux defaults to the new SDL2 desktop frontend:

```bash
sudo apt update
sudo apt install build-essential cmake pkg-config libarchive-dev libsdl2-2.0-0 libgtk-3-0t64
# Run the following from the extracted source directory.
cmake -S . -B build-cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build-cmake --parallel 2
ctest --test-dir build-cmake --output-on-failure
./build-cmake/CipherSNES
```

The Code::Blocks project and `make launcher` are also supported on Linux. The optional GTK/SDL frontend can be built as follows:

```bash
sudo apt install libgtk-3-dev libsdl2-dev
cmake -S . -B build-gtk -DCMAKE_BUILD_TYPE=Release -DCIPHERSNES_BUILD_GTK=ON
cmake --build build-gtk --parallel 2
./build-gtk/CipherSNES-GTK
```

See [native Ubuntu build instructions](docs/PLATFORMS.md).

## Controls

**Desktop:** File → Load ROM; Configure → Controller; Configure → display and speed; System → save states and pause; Record → PNG/AVI; Audio → eight DSP voices; TAS → input movies; Cheats → SNES Game Genie/PAR; Help → About. Defaults: `Ctrl+O` open, `Ctrl+Q` quit, `F2` reset, `P` pause, `F5` save, `F8` load, `F6` next slot, `F9` screenshot, `F10` record, `F12` stop recording, `F11` fullscreen, `R` rewind (enable first), `T` fast forward. Controller/hotkey remaps are persistent. See [desktop feature guide](docs/UI_UPGRADE_CP010.md) for limitations and tests.

## Status and verification — v0.2 prerelease

| Suite | PASS | FAIL | UNVERIFIED | Total |
|---|---:|---:|---:|---:|
| [Diagnostic accuracy](docs/ACCURACY_CURRENT.md) | 122 | 31 | 66 | 219 |
| [Game compatibility](docs/COMPATIBILITY_CURRENT.md) | 778 | 2 | 206 | 986 |

Game PASS means a recognizable title screen, menu or equivalent, not full playability. The current reports carry forward earlier verdicts and incorporate targeted retests through CP014; they are not a fresh full sweep on v0.2. Six synthetic CTest regressions cover loading, desktop helpers, CPU timing, CX4, controller polling and the experimental uPD96050. F1 ROC II still requires ST010 firmware/integration; NFL Quarterback Club (Beta) still displays a device error. Cycle accuracy, some graphics and audio behavior, and real-device desktop verification remain incomplete.

Frozen [diagnostic](docs/ACCURACY_STATUS.md) and [game](docs/COMPATIBILITY_STATUS.md) baselines remain historical comparators. No ROMs or firmware are included.

## Documentation

- [Platform builds and packaging](docs/PLATFORMS.md)
- [Developer guide](docs/DEVELOPER_GUIDE.md) · [Desktop UI upgrade](docs/UI_UPGRADE_CP010.md)
- [Diagnostic accuracy (current)](docs/ACCURACY_CURRENT.md) · [Game compatibility (current)](docs/COMPATIBILITY_CURRENT.md)
- [Frozen diagnostic baseline](docs/ACCURACY_STATUS.md) · [Frozen game baseline](docs/COMPATIBILITY_STATUS.md)
- [Changelog](CHANGELOG.md) · [Release notes](docs/RELEASE_NOTES_v0.2.md) · [Evidence policy](docs/RELEASE_EVIDENCE.md)
- [Contributing](CONTRIBUTING.md)

## License and legal notice

CipherSNES is an independent, open-source project and is not affiliated with or endorsed by Nintendo. Code is released under the [MIT License](LICENSE); third-party components have their own licenses. **No ROMs or Nintendo firmware are distributed with the project.**

<div align="center"><sub>HodgkinsStudios · CipherSNES</sub></div>

Release maintainers: use the [native Linux checklist](docs/RELEASE_CHECKLIST.md) before publishing new binaries.
