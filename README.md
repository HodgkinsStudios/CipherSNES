<p align="center">
  <img src="assets/CipherSNES_icon_256.png" width="152" alt="CipherSNES logo" />
</p>

<h1 align="center">CipherSNES</h1>

<p align="center">
  <strong>Super Nintendo and Super Famicom emulation for Linux</strong><br />
  Independent C++17 core · Native SDL2 desktop · Reproducible hardware testing
</p>

<p align="center">
  <a href="docs/RELEASE_NOTES_v0.3.md"><img alt="Source version v0.3.0" src="https://img.shields.io/badge/source-v0.3.0-2563eb?style=flat-square" /></a>
  <a href="https://github.com/HodgkinsStudios/CipherSNES/releases"><img alt="Published downloads" src="https://img.shields.io/badge/releases-prerelease-64748b?style=flat-square" /></a>
  <img alt="Linux x86-64" src="https://img.shields.io/badge/platform-Linux%20x86--64-475569?style=flat-square" />
  <img alt="C++17" src="https://img.shields.io/badge/C%2B%2B-17-00599c?style=flat-square" />
  <a href="LICENSE"><img alt="MIT License" src="https://img.shields.io/badge/license-MIT-64748b?style=flat-square" /></a>
</p>

<p align="center">
  <a href="https://github.com/HodgkinsStudios/CipherSNES/releases"><strong>Downloads</strong></a> ·
  <a href="#build-from-source">Build</a> ·
  <a href="#compatibility">Compatibility</a> ·
  <a href="docs/USER_GUIDE.md">User guide</a> ·
  <a href="docs/README.md">Documentation</a>
</p>

---

## Overview

CipherSNES is an independent Super Nintendo Entertainment System emulator developed by Hodgkins Studios. Its native Linux desktop combines straightforward game loading and configurable controls with a C++17 hardware core focused on reproducible testing, cartridge-board behavior and progressive accuracy improvements.

| Startup compatibility | Diagnostic ROMs | ROM-free regression suite |
| :---: | :---: | :---: |
| **97.87%** | **122 / 219** | **11 / 11** |
| 965 of 986 game entries | Recorded diagnostic passes | CP035 verification |

**Development version:** v0.3.0 · **Published downloads:** [GitHub Releases](https://github.com/HodgkinsStudios/CipherSNES/releases) · **Release notes:** [v0.3](docs/RELEASE_NOTES_v0.3.md)

The v0.3 source is available on main. Binary availability is shown on the Releases page; the most recent published package at the time of this update is v0.2. Both versions are experimental. Compatibility measures startup milestones, not full gameplay or cycle accuracy.

## Install and play

Download a native Linux package from [GitHub Releases](https://github.com/HodgkinsStudios/CipherSNES/releases), along with its checksum manifest. For the currently published v0.2 Ubuntu 24.04 amd64 package:

```bash
sha256sum -c SHA256SUMS.txt
sudo apt install ./CipherSNES-0.2.0-ubuntu24.04-amd64.deb
CipherSNES
```

Download all files listed in the checksum manifest to verify them together. Once the v0.3 prerelease is published, its package will be named `CipherSNES-0.3.0-ubuntu24.04-amd64.deb`. On other Linux distributions or older Ubuntu versions, build from source.

Open a legally obtained cartridge image through **File → Load Rom**, or drag a supported ROM or ZIP archive onto the window. No ROMs or firmware are included.

### Build from source

Ubuntu 24.04 is the target for native packages. To build the current v0.3 source:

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

Older Ubuntu versions may use `libgtk-3-0` instead of `libgtk-3-0t64`. The primary SDL2 desktop loads SDL2 at runtime; GTK3 provides an optional native chooser. See the [build and installation guide](docs/PLATFORMS.md) for Code::Blocks, GNU Make, optional X11/GTK3 frontends and shared-core builds.

## Emulator features

| Hardware emulation | Desktop and tools |
| :--- | :--- |
| 65C816 CPU, PPU, DMA/HDMA and cartridge bus | Configurable keyboard and gamepad input across two ports |
| SPC700 and eight-voice S-DSP audio | Per-voice audio controls, mute and stereo PCM capture |
| NTSC/PAL timing paths and scoped enhancement-chip support | Windowed, aspect-preserving and stretched fullscreen modes |
| Raw SNES cartridge images, supported ZIP members and battery-backed SRAM | Five save-state slots, opt-in rewind, fast-forward and TAS input movies |
| Standard controllers, mouse, Super Scope and single Justifier input paths | PNG screenshots, AVI capture, Game Genie and scoped WRAM PAR cheats |
| Experimental PowerFest, firmware-driven ST010 and disconnected XBAND board support | Native chooser, drag-and-drop, typed-path fallback and persistent settings |

Enhancement-chip and peripheral coverage remains partial. Experimental boards require the appropriate user-supplied cartridge components or authorized firmware; see [known limitations](#known-limitations).

## Compatibility

| Status | ROM entries | Share |
| :--- | ---: | ---: |
| PASS | 965 | 97.87% |
| FAIL | 3 | 0.30% |
| UNVERIFIED | 18 | 1.83% |
| **Total** | **986** | **100.00%** |

| Verification milestone | PASS | FAIL | UNVERIFIED |
| :--- | ---: | ---: | ---: |
| Frozen CP008 baseline | 663 | 12 | 311 |
| v0.2 prerelease (CP014) | 778 | 2 | 206 |
| **v0.3 source (CP034 evidence)** | **965** | **3** | **18** |

The v0.3 register records **187 additional startup passes** since v0.2. All 986 entries count, including prototypes and duplicate images. There are 981 unique raw SHA-256 identities, of which 960 are recorded PASS. This collection is not a census of every SNES release.

A PASS means a recognizable title, menu or equivalent startup milestone, not full gameplay, audio or graphical accuracy. Two PowerFest passes require the assembled four-chip configuration; Firearm (prototype) and the standalone PowerFest Kart component have documented later rendering defects. UNVERIFIED indicates insufficient evidence, not a confirmed broken ROM. Results are cumulative; a full post-fix sweep is outstanding.

To identify an exact cartridge image, calculate `sha256sum your-rom.sfc` and search the [complete compatibility register](docs/COMPATIBILITY_CURRENT.md) or [CSV ledger](docs/cp034_verification/COMPATIBILITY_CURRENT.csv).

[Unresolved games](docs/PROBLEM_ROMS.md) · [Verification history](docs/VERIFICATION_HISTORY.md) · [Frozen baseline](docs/COMPATIBILITY_STATUS.md)

## What's new in v0.3

| Area | Improvements |
| :--- | :--- |
| CPU and PPU | WAI/interrupt behavior, CPU MMIO and PPU open bus, and restoration of derived PPU brightness after loading states |
| Cartridge hardware | Header and reset-vector selection, SRAM inference, LoROM/HiROM DSP-1 decoding and experimental PowerFest, ST010 and XBAND boards |
| Audio CPU | SPC700 direct-page and word read/write bus ordering |
| Compatibility | NFL Quarterback Club Beta and Wordtris startup issues resolved through shared hardware fixes; extended idle and input-driven retests |
| State management | Assembled PowerFest v25 snapshots with deterministic Lost Levels replay; ordinary v24 serialization retained |
| Linux release engineering | Eleven ROM-free regression fixtures, updated native packaging, documentation and exact-hash ledgers |

These are targeted hardware improvements, not a claim of cycle-perfect emulation. [Full release notes](docs/RELEASE_NOTES_v0.3.md) · [Changelog](CHANGELOG.md)

## Hardware accuracy

| Diagnostic outcome | Entries | Share |
| :--- | ---: | ---: |
| PASS | 122 | 55.71% |
| FAIL | 31 | 14.16% |
| UNVERIFIED | 66 | 30.14% |
| **Total** | **219** | **100%** |

Percentages are rounded independently. Diagnostic entries are files, not individual subtests or a percentage of hardware accurately emulated. These verdicts are carried forward from the diagnostic register. The eleven ROM-free CTest regressions exercise specific hardware and integration behavior independently of external test ROMs.

[Current accuracy register](docs/ACCURACY_CURRENT.md) · [Frozen diagnostic baseline](docs/ACCURACY_STATUS.md) · [Developer guide](docs/DEVELOPER_GUIDE.md)

## Controls

| Action | Default shortcut |
| :--- | :--- |
| Open ROM / quit | Ctrl+O / Ctrl+Q |
| Reset / pause | F2 / P |
| Display mode cycle / fullscreen | Esc / F11 |
| Save / load / next state slot | F5 / F8 / F6 |
| Screenshot | F9 |
| Start / stop AVI recording | F10 / F12 |
| Rewind / fast-forward | Hold R (enable first) / T |
| Configure controller input | Configure → Controller |

User data defaults to `~/.local/share/HodgkinsStudios/CipherSNES/` or `$XDG_DATA_HOME/HodgkinsStudios/CipherSNES/`. See the [user guide](docs/USER_GUIDE.md) for peripheral configuration, recordings, cheats and state restrictions.

## Known limitations

| Confirmed startup failure | Current blocker |
| :--- | :--- |
| F1 ROC II | Genuine, authorized ST010 firmware is needed for real game validation. |
| PowerFest '94 Baseball | Natural tournament transitions into Kart and baseball remain unverified. |
| XBAND | Modem reset/self-test, passthrough and remaining board behavior are incomplete; no network service is implemented. |

Super Game Boy BIOS variants require an integrated Game Boy core and ICD bridge; a visible border alone is not a working Game Boy session. Some title-screen passes have later graphics or gameplay defects. Full hardware timing, analog audio/video fidelity, physical controller/desktop testing and complete post-fix commercial and diagnostic sweeps remain outstanding.

Back up saves and states before upgrading. Ordinary v24 and assembled PowerFest v25 states are distinct. ST010 and XBAND save/load are intentionally unsupported; physical PowerFest rewind/TAS UI verification remains outstanding.

## Documentation

| Getting started | Technical reference |
| :--- | :--- |
| [User guide](docs/USER_GUIDE.md) | [Core and developer guide](docs/DEVELOPER_GUIDE.md) |
| [Build and installation](docs/PLATFORMS.md) | [Accuracy and diagnostics](docs/ACCURACY_CURRENT.md) |
| [Release notes](docs/RELEASE_NOTES_v0.3.md) | [Compatibility register](docs/COMPATIBILITY_CURRENT.md) |
| [Contributing](CONTRIBUTING.md) | [Verification history](docs/VERIFICATION_HISTORY.md) |
| [PowerFest board](docs/POWERFEST_BOARD.md) | [ST010 board](docs/ST010_BOARD.md) · [XBAND board](docs/XBAND_BOARD.md) |

The [documentation index](docs/README.md) links the historical baselines, test methodology and release evidence.

<details>
<summary>Source layout</summary>

| Directory | Responsibility |
| :--- | :--- |
| `src/backend/core/` and `include/snes/` | Hardware emulation |
| `src/core/` and `include/CipherSNES/` | Native core API |
| `src/desktop/` | Primary SDL2 desktop |
| `tests/` | Regression and integration tests |
| `packaging/` | Native Linux packaging and release validation |

</details>

## Reporting issues

Before opening an [issue](https://github.com/HodgkinsStudios/CipherSNES/issues), check the [unresolved ROM register](docs/PROBLEM_ROMS.md). Include the emulator version or commit, Linux distribution, cartridge region, ROM SHA-256, expected behavior, actual behavior and reproduction steps. Do not attach copyrighted ROMs or firmware.

## Acknowledgements and license

CipherSNES benefits from independent test suites, reference implementations and the SNES hardware documentation and preservation communities. See [third-party notices](THIRD_PARTY_NOTICES.md) for UI component licensing and the [accuracy register](docs/ACCURACY_CURRENT.md) for diagnostic identities.

Distributed under the [MIT License](LICENSE). Copyright © 2026 Hodgkins Studios. No commercial game ROMs, external test-ROM binaries, firmware, private saves or precompiled executables are included in the source distribution.

Nintendo, Super Nintendo and Super Famicom are trademarks of their respective owners. CipherSNES is independent and is not affiliated with or endorsed by Nintendo.
