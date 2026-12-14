<p align="center">
  <img src="assets/CipherSNES_icon_256.png" width="144" alt="CipherSNES logo" />
</p>
<h1 align="center">CipherSNES</h1>
<p align="center"><strong>Super Nintendo and Super Famicom emulation for Linux</strong><br />Independent C++17 core · SDL2 desktop frontend · Reproducible hardware testing</p>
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

---

## Overview

CipherSNES combines a native C++17 emulation core with a CipherNES-style SDL2 desktop frontend. It models the 65C816 CPU, PPU, SPC700/S-DSP, DMA, bus, controllers and cartridge hardware, with an emphasis on reproducible hardware testing and compatibility across SNES cartridge variants.

| Diagnostic ROMs | All-entry startup compatibility | ROM-free regressions |
| :---: | :---: | :---: |
| **130 / 219 (59.36%)** | **97.87%** | **22 / 22** |
| Cumulative diagnostic passes | 965 of 986 game entries (inherited) | ROM-free synthetic checks |

**Source version:** v0.3.2 (prerelease series; availability on Releases) · [Release notes](docs/RELEASE_NOTES_v0.3.2.md) · [Published downloads](https://github.com/HodgkinsStudios/CipherSNES/releases). Frontend design: CP036; local hardware and diagnostic verification: CP046; release preparation: CP047; commercial verdicts unchanged.

Startup compatibility, diagnostic accuracy and full-game playability are distinct measures. Results are cumulative, not a fresh full sweep on this source version.

## Desktop experience

The redesigned SDL2 desktop follows the CipherNES visual system: six menus, System/Light/Dark appearance, antialiased system fonts, a compact optional status bar, seven-category Preferences and tabbed two-port controller configuration. Existing SNES tools remain accessible, including cheats, recording, rewind, TAS and cartridge-specific options. The CP036 frontend redesign left hardware/API files unchanged; CP038–CP046 subsequently improved selected hardware phases without replacing the frontend.

<p align="center"><img src="assets/screenshots/preferences-light.png" width="700" alt="CipherSNES light-mode Preferences screen" /></p>

<p align="center"><em>Historical v0.3.1 desktop capture (unchanged frontend layout) without a game loaded.</em></p>

[Controller configuration](assets/screenshots/controller-small.png) · [Dark appearance](assets/screenshots/preferences-dark.png) · [Frontend guide](docs/UI_UPGRADE_CP036.md) · [Verification record](docs/cp036_verification/VERIFICATION.txt)

## Install and play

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


## Emulator features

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
| PASS | 965 | 97.87% |
| FAIL | 3 | 0.30% |
| UNVERIFIED | 18 | 1.83% |
| **Total** | **986** | **100.00%** |

The register counts every entry in the supplied 986-entry collection, including exact duplicates and prototypes; it is not a claim to cover every SNES release ever made. The collection has 981 unique raw SHA-256 identities, of which 960 are recorded PASS. A PASS means a recognizable title, menu or equivalent startup milestone, **not full gameplay or perfect graphics/audio**. Two PASS entries (PowerFest scoring and Lost Levels) require the explicit assembled four-chip configuration. Firearm (prototype) and the standalone PowerFest Kart component have documented later rendering defects.

| Recorded evidence | PASS | FAIL | UNVERIFIED |
|---|---:|---:|---:|
| Frozen CP008 game baseline | 663 | 12 | 311 |
| Published v0.2 prerelease (CP014) | 778 | 2 | 206 |
| v0.3.2 candidate (CP034 game evidence) | 965 | 3 | 18 |

The 21 non-PASS entries remain in the denominator. UNVERIFIED means that the available evidence is insufficient to establish a verdict; a timeout alone does not mean a ROM is broken. Calculate `sha256sum your-rom.sfc` to look up an exact raw image in the [complete register](docs/COMPATIBILITY_CURRENT.md) or [CSV ledger](docs/cp046_verification/COMPATIBILITY_CURRENT.csv).

[All unresolved games](docs/PROBLEM_ROMS.md) · [Verification history](docs/VERIFICATION_HISTORY.md) · [Frozen baseline](docs/COMPATIBILITY_STATUS.md)

<details>
<summary>Remaining confirmed failure blockers</summary>

| Game | Current blocker |
| :--- | :--- |
| F1 ROC II | Experimental ST010 board needs genuine, authorized firmware; real game startup not verified. |
| PowerFest '94 Baseball | Natural transitions into Kart and baseball are not yet verified. |
| XBAND | Experimental modem register transactions eliminate the original CPU STOP; reset/self-test and remaining board behavior are incomplete. |

</details>

## Release highlights — v0.3.2

| Area | Improvements since v0.3.1 |
| :--- | :--- |
| SPC700 | Correct memory-access, bit-operation, branch, stack and control timing; memory-access and SMP tests now pass. |
| 65C816 CPU | Correct indexed/store, stack-relative and RMW phases, IRQ mask sampling, interrupt entry, RTI and conditional discarded reads. Four IRQ demo entries and both IRQB entries now pass. |
| S-DSP | Correct echo FIR arithmetic, envelope transitions, hidden latch, output/envelope order and ENVX/OUTX publication. |
| Cartridge bus | Correct SA-1 host MMIO open-bus behavior. |
| HDMA | Correct descriptor sequencing, discarded reads, line counter and within-slot read/write phases. |
| Desktop and saves | Retain v0.3.1 desktop, v24/v25 save-state layouts and CSNTAS1 movies. |

Eight diagnostic entries were promoted since v0.3.1 (122 to 130 PASS); seven formerly failing entries and one formerly unverified entry became PASS. IRQ/NMI timing, HDMA/MDR, DSP envelope rates and math diagnostics remain incomplete. No new commercial verdicts. See [release notes](docs/RELEASE_NOTES_v0.3.2.md), [hardware completeness](docs/HARDWARE_COMPLETENESS.md) and [changelog](CHANGELOG.md).

## Hardware accuracy

| Diagnostic outcome | Entries | Share |
|---|---:|---:|
| PASS | 130 | 59.36% |
| FAIL | 24 | 10.96% |
| UNVERIFIED | 65 | 29.68% |
| **Total** | **219** | **100%** |

Shares are independently rounded. The diagnostic register counts files, not individual subtests or percentage of hardware accurately emulated. CP039 promoted two diagnostic entries, CP042 promoted four more (two distinct hashes), and CP044 promoted both IRQB entries (one unique hash); all other verdicts are carried forward; a complete post-fix diagnostic sweep is still outstanding. The twenty-two independently generated CTest fixtures exercise specific regressions without distributing external test-ROM binaries.

[Accuracy register and evidence](docs/ACCURACY_CURRENT.md) · [Exact diagnostic CSV](docs/cp046_verification/ACCURACY_CURRENT.csv) · [Frozen diagnostic baseline](docs/ACCURACY_STATUS.md) · [Developer guide](docs/DEVELOPER_GUIDE.md)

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

User data is stored under `~/.local/share/HodgkinsStudios/CipherSNES/` by default (or `$XDG_DATA_HOME/HodgkinsStudios/CipherSNES/`). See the [user guide](docs/USER_GUIDE.md) for controllers, firmware, recordings, cheats and save-state restrictions.

## Known limitations

- The horizontal presentation filter is not a hardware composite decoder; reload is a cartridge reload rather than an electrical hard reset. System appearance is sampled at startup, and duplicate controller GUID assignments can depend on device order.

- Full SNES hardware cycle accuracy, analog audio/video fidelity, physical controller/desktop validation and a full post-fix game and diagnostic sweep are not certified.
- Enhancement-chip accuracy is partial; Super Game Boy requires a real GB subsystem and ICD bridge. A visible SGB border alone is not a working Game Boy session.
- F1 ROC II needs authorized ST010 firmware; PowerFest full tournament and XBAND modem/passthrough are incomplete. See their board guides.
- Back up saves and states before upgrading. Ordinary v24 and assembled PowerFest v25 states are distinct; ST010 and XBAND state save/load are intentionally unsupported. Physical PowerFest rewind/TAS UI verification remains outstanding.
- Some title-screen passes have later graphics or gameplay defects. Remaining unresolved entries are documented without assuming they are bad dumps.

## Documentation

| Getting started | Technical reference |
| :--- | :--- |
| [User guide](docs/USER_GUIDE.md) | [Core and developer guide](docs/DEVELOPER_GUIDE.md) |
| [Build and installation](docs/PLATFORMS.md) | [Accuracy and diagnostics](docs/ACCURACY_CURRENT.md) |
| [Release notes](docs/RELEASE_NOTES_v0.3.2.md) | [Compatibility register](docs/COMPATIBILITY_CURRENT.md) |
| [Contributing](CONTRIBUTING.md) | [Verification history](docs/VERIFICATION_HISTORY.md) |
| [Hardware completeness](docs/HARDWARE_COMPLETENESS.md) · [CP046 development](docs/CP046_SUMMARY.md) | [PowerFest board](docs/POWERFEST_BOARD.md) · [ST010](docs/ST010_BOARD.md) · [XBAND](docs/XBAND_BOARD.md) |

See the [documentation index](docs/README.md) for historical baselines, test methodology and release readiness. Hardware is separated into `src/backend/core/` and `include/snes/`, the native API into `src/core/` and `include/CipherSNES/`, the SDL2 desktop into `src/desktop/`, and regression harnesses into `tests/`.

## Reporting issues

Please include the CipherSNES version or commit, Linux distribution, cartridge region, ROM SHA-256, expected and observed behavior and steps to reproduce. Search [existing issues](https://github.com/HodgkinsStudios/CipherSNES/issues) first. Do not attach copyrighted ROMs or firmware.

## Acknowledgements

CipherSNES benefits from independent test suites, reference implementations and SNES hardware documentation. See [third-party notices](THIRD_PARTY_NOTICES.md) for UI component licensing and the [accuracy register](docs/ACCURACY_CURRENT.md) for diagnostic identities. Thanks to the SNES emulation and preservation community for documenting hardware behavior.

## License

CipherSNES is distributed under the [MIT License](LICENSE). Copyright © 2026 Hodgkins Studios. See [third-party notices](THIRD_PARTY_NOTICES.md). No commercial game ROMs, external test-ROM binaries, firmware, private saves or precompiled executables are included in the source distribution.

Nintendo, Super Nintendo and Super Famicom are trademarks of their respective owners. CipherSNES is an independent project and is not affiliated with or endorsed by Nintendo.
