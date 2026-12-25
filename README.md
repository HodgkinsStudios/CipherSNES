<p align="center">
  <img src="assets/CipherSNES_icon_256.png" width="144" alt="CipherSNES logo" />
</p>
<h1 align="center">CipherSNES</h1>
<p align="center"><strong>Super Nintendo and Super Famicom emulation for Linux</strong><br />C++17 / SDL2</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/CipherSNES/releases"><img alt="v0.3.2 source version" src="https://img.shields.io/badge/source-v0.3.2-2563eb?style=flat-square" /></a>
  <img alt="Linux x86-64" src="https://img.shields.io/badge/platform-Linux%20x86--64-475569?style=flat-square" />
  <img alt="C++17" src="https://img.shields.io/badge/language-C%2B%2B17-00599C?style=flat-square" />
  <a href="docs/COMPATIBILITY_CURRENT.md"><img alt="965 of 986 game entries PASS" src="https://img.shields.io/badge/startup-965%2F986-16803c?style=flat-square" /></a>
  <a href="LICENSE"><img alt="MIT license" src="https://img.shields.io/badge/license-MIT-64748b?style=flat-square" /></a>
</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/CipherSNES/releases"><strong>Download</strong></a> ·
  <a href="docs/USER_GUIDE.md">User guide</a> ·
  <a href="docs/PLATFORMS.md">Build from source</a> ·
  <a href="docs/README.md">Documentation</a> ·
  <a href="docs/RELEASE_NOTES_v0.3.2.md">Release notes</a> ·
  <a href="#compatibility">Compatibility</a>
</p>

## Overview

CipherSNES is a Super Nintendo and Super Famicom emulator for Linux written in C++17 with an SDL2 frontend. Its reusable core models the CPU, graphics, audio, memory bus, DMA and cartridge hardware.

| Diagnostic ROM entries | Startup compatibility | ROM-free regressions |
| :---: | :---: | :---: |
| **130 / 219** | **965 / 986 (97.87%)** | **22 / 22** |

**Source version:** v0.3.2 (prerelease candidate).

**Platform support:** Linux (available), Windows and macOS (coming soon).

## Desktop experience

The SDL2 frontend supports Light, Dark and System themes, configurable controllers, fullscreen modes, save states, rewind, recording and cheat tools. See the [user guide](docs/USER_GUIDE.md) for configuration and controls.

## Getting started

Download the native Ubuntu 24.04 amd64 package and checksum manifest from [GitHub Releases](https://github.com/HodgkinsStudios/CipherSNES/releases). When the v0.3.2 prerelease is available, install it using:

```bash
sha256sum -c SHA256SUMS.txt
sudo apt install ./CipherSNES-0.3.2-ubuntu24.04-amd64.deb
CipherSNES
```

Download the files listed in the checksum manifest to verify them together. If v0.3.2 is not listed yet, build this source or use a previous published package. Build from source on older Ubuntu versions or other Linux distributions. Open a legally obtained cartridge through **File → Open ROM**, or drag a supported ROM or ZIP onto the window. No games or firmware are bundled.

### Build from source on Ubuntu

```bash
sudo apt update
sudo apt install -y build-essential cmake pkg-config libarchive-dev libsdl2-2.0-0 libgtk-3-0t64
git clone https://github.com/HodgkinsStudios/CipherSNES.git
cd CipherSNES
cmake -S . -B build-cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build-cmake --parallel 2
ctest --test-dir build-cmake --output-on-failure
./build-cmake/CipherSNES
```

If building from an extracted source archive, omit the clone step and run CMake from its root. Older distributions may use `libgtk-3-0` instead of `libgtk-3-0t64`. See the [platform guide](docs/PLATFORMS.md) for native installation, Code::Blocks, GNU Make, optional X11/GTK3 launchers and shared-core builds.


## Features

| Hardware emulation | Desktop and tools |
| :--- | :--- |
| 65C816 CPU, PPU, DMA/HDMA and cartridge bus | Configurable two-port keyboard/gamepad controls, hotkeys and pause |
| SPC700 and eight-voice S-DSP audio | Mute, per-voice audio controls, stereo PCM capture |
| NTSC/PAL cartridge timing paths, scoped enhancement-chip support | Windowed, aspect-preserving or stretched fullscreen; speed and fast-forward controls |
| Raw SNES cartridge images, supported ZIP members, battery SRAM | Five save-state slots, compressed, bounded opt-in rewind and TAS input movies |
| Standard controllers, mouse, Super Scope and single Justifier input paths | PNG screenshots, AVI recording and SNES Game Genie / scoped WRAM PAR cheats |
| Experimental PowerFest four-chip board, ST010 firmware-driven processor and disconnected XBAND interface | Native file chooser, typed-path fallback, drag-and-drop, persistent user-local settings |

Chip coverage and peripheral behavior are incomplete; see [hardware limitations](#known-limitations). ST010 requires an authorized firmware sidecar. The experimental PowerFest board requires four raw chip dumps. XBAND does not connect to a network service. No firmware is distributed.

## Compatibility

| Status | ROM entries | Share |
|---|---:|---:|
| Pass | 965 | 97.87% |
| Fail | 3 | 0.30% |
| Unverified | 18 | 1.83% |
| **Total** | **986** | **100.00%** |

Compatibility testing covers 986 ROM entries representing 981 unique raw SHA-256 hashes. Of those unique images, 960 are recorded as passing. The collection is not exhaustive; additional games, revisions, regional releases, translations and homebrew may remain untested. Percentages in the table refer to the tested collection only.

A pass indicates that a ROM reaches its title screen, menu or equivalent startup milestone. It does not establish full-game playability or accurate graphics and audio throughout the game. Results are cumulative. Two PowerFest entries require the assembled four-chip configuration, and some passing entries have documented later rendering defects.

[Complete compatibility register](docs/COMPATIBILITY_CURRENT.md) · [CSV results](docs/cp046_verification/COMPATIBILITY_CURRENT.csv) · [Unresolved ROMs](docs/PROBLEM_ROMS.md) · [Verification history](docs/VERIFICATION_HISTORY.md)

## Release highlights — v0.3.2

- Improved SPC700 memory access, branch, stack and control timing.
- Corrected selected 65C816 memory-access phases and interrupt handling.
- Improved S-DSP echo arithmetic, envelope transitions and register timing.
- Corrected SA-1 host open-bus behavior and HDMA sequencing.

Eight diagnostic entries advanced to PASS since v0.3.1. Commercial compatibility verdicts are unchanged. See the [release notes](docs/RELEASE_NOTES_v0.3.2.md) and [changelog](CHANGELOG.md) for details.

## Hardware accuracy

| Diagnostic outcome | Entries | Share |
|---|---:|---:|
| Pass | 130 | 59.36% |
| Fail | 24 | 10.96% |
| Unverified | 65 | 29.68% |
| **Total** | **219** | **100.00%** |

The table covers 219 diagnostic file entries (190 unique SHA-256 hashes), not individual hardware tests or a percentage of hardware accurately emulated. Results are cumulative. The recorded ROM-free regression suite passed all 22 checks.

The [accuracy documentation](docs/ACCURACY_CURRENT.md) lists the test ROMs used, their SHA-256 hashes, individual results and supporting evidence. An unverified result indicates insufficient evidence to establish a verdict.

[Diagnostic ROM register](docs/ACCURACY_CURRENT.md) · [CSV results](docs/cp046_verification/ACCURACY_CURRENT.csv) · [Hardware completeness](docs/HARDWARE_COMPLETENESS.md)

## Controls

| Action | Default |
| :--- | :--- |
| Open ROM / quit | Ctrl+O / Ctrl+Q |
| Reset / reload / pause | F2 / Shift+F2 / P |
| Keyboard menu navigation | Ctrl+F1, arrow keys, Enter |
| Display mode cycle / fullscreen | Esc / F11 |
| Save / load / next slot | F5 / F8 / F6 |
| Screenshot | F9 |
| Start / stop AVI | F10 / F12 |
| Rewind / fast-forward | Hold R (enable first) / T |
| Configure keyboard or controller | Settings → Controller configuration |

See the [user guide](docs/USER_GUIDE.md) for configuration, save file locations, firmware, recordings and cheats.

## Known limitations

- The horizontal presentation filter is not a hardware composite decoder; reload is a cartridge reload rather than an electrical hard reset. System appearance is sampled at startup, and duplicate controller GUID assignments can depend on device order.

- Full SNES hardware cycle accuracy, analog audio/video fidelity, physical controller/desktop validation and complete validation of the current core remain outstanding.
- Enhancement-chip accuracy is partial; Super Game Boy requires a real GB subsystem and ICD bridge. A visible SGB border alone is not a working Game Boy session.
- F1 ROC II needs authorized ST010 firmware; PowerFest full tournament and XBAND modem/passthrough are incomplete. See the board guides in the documentation index.
- Back up saves and states before upgrading. Ordinary v24 and assembled PowerFest v25 states are distinct; ST010 and XBAND state save/load are intentionally unsupported. Physical PowerFest rewind/TAS UI verification remains outstanding.
- Some title-screen passes have later graphics or gameplay defects. Remaining unresolved entries are documented without assuming they are bad dumps.

## Documentation

| Getting started | Technical reference |
| :--- | :--- |
| [User guide](docs/USER_GUIDE.md) | [Core and developer guide](docs/DEVELOPER_GUIDE.md) |
| [Build and installation](docs/PLATFORMS.md) | [Accuracy and diagnostics](docs/ACCURACY_CURRENT.md) |
| [Release notes](docs/RELEASE_NOTES_v0.3.2.md) | [Compatibility register](docs/COMPATIBILITY_CURRENT.md) |
| [Contributing](CONTRIBUTING.md) | [Verification history](docs/VERIFICATION_HISTORY.md) |
| [Hardware completeness](docs/HARDWARE_COMPLETENESS.md) | [PowerFest board](docs/POWERFEST_BOARD.md) · [ST010](docs/ST010_BOARD.md) · [XBAND](docs/XBAND_BOARD.md) |

See the [documentation index](docs/README.md) for historical baselines, test methodology and release readiness. Hardware is separated into `src/backend/core/` and `include/snes/`, the native API into `src/core/` and `include/CipherSNES/`, the SDL2 desktop into `src/desktop/`, and regression harnesses into `tests/`.

## Reporting issues

Please include the CipherSNES version or commit, Linux distribution, cartridge region, ROM SHA-256, expected and observed behavior and steps to reproduce. Search [existing issues](https://github.com/HodgkinsStudios/CipherSNES/issues) first. Do not attach copyrighted ROMs or firmware.

## Acknowledgements

CipherSNES benefits from independent test suites, reference implementations and SNES hardware documentation. See [third-party notices](THIRD_PARTY_NOTICES.md) for UI component licensing and the [accuracy register](docs/ACCURACY_CURRENT.md) for diagnostic identities. Thanks to the SNES emulation and preservation community for documenting hardware behavior.

## License

CipherSNES is distributed under the [MIT License](LICENSE). Copyright © 2026 Hodgkins Studios. See [third-party notices](THIRD_PARTY_NOTICES.md). No commercial game ROMs, external test-ROM binaries, firmware, private saves or precompiled executables are included in the source distribution.

Nintendo, Super Nintendo and Super Famicom are trademarks of their respective owners. CipherSNES is an independent project and is not affiliated with or endorsed by Nintendo.
