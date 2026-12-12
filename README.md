<p align="center">
  <img src="assets/CipherSNES_icon.png" width="144" alt="CipherSNES logo" />
</p>
<h1 align="center">CipherSNES</h1>
<p align="center"><strong>Super Nintendo and Super Famicom emulation for Linux</strong><br />Independent C++17 core · SDL2 desktop frontend · Reproducible hardware testing</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/CipherSNES/releases"><img alt="v0.3 source version" src="https://img.shields.io/badge/version-v0.3-2563eb?style=flat-square" /></a>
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
  <a href="docs/RELEASE_NOTES_v0.3.md">Release notes</a> ·
  <a href="#compatibility">Compatibility</a>
</p>

## At a glance

CipherSNES combines a native C++17 emulation core with a CipherSMS-inspired SDL2 desktop frontend. It models the 65C816 CPU, PPU, SPC700/S-DSP, DMA, bus, controllers and cartridge hardware, with an emphasis on reproducible hardware testing and compatibility across SNES cartridge variants.

| Diagnostic ROMs | All-entry startup compatibility | ROM-free regressions |
| :---: | :---: | :---: |
| **122 / 219** | **97.87%** | **11 / 11** |
| Recorded diagnostic passes | 965 of 986 game entries | CP035 release-candidate verification |

**Source version:** v0.3 (0.3.0) · verification checkpoint CP035, based on CP034 hardware and compatibility evidence. See [GitHub Releases](https://github.com/HodgkinsStudios/CipherSNES/releases) for published downloads.

Startup compatibility, diagnostic accuracy and full-game playability are distinct measures. Results are cumulative, not a fresh full sweep on this source version.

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
| v0.3 (CP034 evidence) | 965 | 3 | 18 |

The 21 non-PASS entries remain in the denominator. UNVERIFIED means that the available evidence is insufficient to establish a verdict; a timeout alone does not mean a ROM is broken. Calculate `sha256sum your-rom.sfc` to look up an exact raw image in the [complete register](docs/COMPATIBILITY_CURRENT.md) or [CSV ledger](docs/cp034_verification/COMPATIBILITY_CURRENT.csv).

[All unresolved games](docs/PROBLEM_ROMS.md) · [Verification history](docs/VERIFICATION_HISTORY.md) · [Frozen baseline](docs/COMPATIBILITY_STATUS.md)

<details>
<summary>Remaining confirmed failure blockers</summary>

| Game | Current blocker |
| :--- | :--- |
| F1 ROC II | Experimental ST010 board needs genuine, authorized firmware; real game startup not verified. |
| PowerFest '94 Baseball | Natural transitions into Kart and baseball are not yet verified. |
| XBAND | Experimental modem register transactions eliminate the original CPU STOP; reset/self-test and remaining board behavior are incomplete. |

</details>

## Install and play

**See [published Linux x86-64 downloads](https://github.com/HodgkinsStudios/CipherSNES/releases)**, or build the current source locally. For the v0.3 package, verify the download against its `SHA256SUMS.txt` before installation on Ubuntu 24.04:

```bash
sha256sum -c SHA256SUMS.txt
sudo apt install ./CipherSNES-0.3.0-ubuntu24.04-amd64.deb
CipherSNES
```

The native package is intended for Ubuntu 24.04 amd64. On other Linux distributions or older Ubuntu versions, [build from source](docs/PLATFORMS.md). Open a legally obtained game with **File → Load Rom**. No game ROMs or firmware are bundled.

<details>
<summary>Build from source on Ubuntu</summary>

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

</details>

## Emulator features

| Hardware emulation | Desktop and tools |
| :--- | :--- |
| 65C816 CPU, PPU, DMA/HDMA and cartridge bus | Configurable two-port keyboard/gamepad controls, hotkeys and pause |
| SPC700 and eight-voice S-DSP audio | Mute, per-voice audio controls, stereo PCM capture |
| NTSC/PAL cartridge timing paths, scoped enhancement-chip support | Windowed, aspect-preserving or stretched fullscreen; speed and fast-forward controls |
| Raw SNES cartridge images, supported ZIP members, battery SRAM | Five save-state slots, bounded opt-in rewind and TAS input movies |
| Standard controllers, mouse, Super Scope and single Justifier input paths | PNG screenshots, AVI recording and SNES Game Genie / scoped WRAM PAR cheats |
| Experimental PowerFest four-chip board, ST010 firmware-driven processor and disconnected XBAND interface | Native file chooser, typed-path fallback, drag-and-drop, persistent user-local settings |

Chip coverage and peripheral behavior are incomplete; see [hardware limitations](#known-limitations). ST010 requires an authorized firmware sidecar. The experimental PowerFest board requires four raw chip dumps. XBAND does not connect to a network service. No firmware is distributed.

## Release highlights — v0.3

- Game register improves from 778 to 965 startup passes (+187) across the same 986 entries, with 18 still unverified. All three confirmed hardware blockers remain documented.
- Correct CPU WAI/interrupt behavior, CPU MMIO and PPU open-bus handling, cartridge-header/reset-vector selection and SRAM inference. NFL Quarterback Club Beta and Wordtris now reach their required milestones.
- Correct LoROM and HiROM DSP-1 register decoding and SPC700 direct-page and word read/write sequencing; these are targeted accuracy fixes, not cycle-perfect emulation.
- Experimental four-chip PowerFest board with timer, shared RAM, normal Lost Levels transition, natural timer expiry/scoring return and deterministic v25 state replay. Complete tournament operation is not verified.
- Experimental ST010 integration and XBAND cartridge/modem RAM transactions; no fabricated hardware responses or commercial ROM patches.
- Restore the derived PPU brightness lookup after loading a state; ordinary cartridges keep v24 serialization, assembled PowerFest uses v25.
- Eleven ROM-free CTest regressions, updated native Linux packaging, and complete current/frozen ledgers with evidence scope.

[Full release notes](docs/RELEASE_NOTES_v0.3.md) · [Changelog](CHANGELOG.md) · [Verification history](docs/VERIFICATION_HISTORY.md)

## Hardware accuracy

| Diagnostic outcome | Entries | Share |
|---|---:|---:|
| PASS | 122 | 55.71% |
| FAIL | 31 | 14.16% |
| UNVERIFIED | 66 | 30.14% |
| **Total** | **219** | **100%** |

Shares are independently rounded. The diagnostic register counts files, not individual subtests or percentage of hardware accurately emulated. The recorded verdicts are carried forward; a complete post-fix diagnostic sweep is still outstanding. The independently generated CTest fixtures exercise specific regressions without distributing external test-ROM binaries.

[Accuracy register and evidence](docs/ACCURACY_CURRENT.md) · [Frozen diagnostic baseline](docs/ACCURACY_STATUS.md) · [Developer guide](docs/DEVELOPER_GUIDE.md)

## Controls

| Action | Default |
| :--- | :--- |
| Open ROM / quit | Ctrl+O / Ctrl+Q |
| Reset / pause | F2 / P |
| Display mode cycle / fullscreen | Esc / F11 |
| Save / load / next slot | F5 / F8 / F6 |
| Screenshot | F9 |
| Start / stop AVI | F10 / F12 |
| Rewind / fast-forward | Hold R (enable first) / T |
| Configure keyboard or controller | Configure → Controller |

User data is stored under `~/.local/share/HodgkinsStudios/CipherSNES/` by default (or `$XDG_DATA_HOME/HodgkinsStudios/CipherSNES/`). See the [user guide](docs/USER_GUIDE.md) for controllers, firmware, recordings, cheats and save-state restrictions.

## Known limitations

- Full SNES hardware cycle accuracy, analog audio/video fidelity, physical controller/desktop validation and a full post-fix game and diagnostic sweep are not certified.
- Enhancement-chip accuracy is partial; Super Game Boy requires a real GB subsystem and ICD bridge. A visible SGB border alone is not a working Game Boy session.
- F1 ROC II needs authorized ST010 firmware; PowerFest full tournament and XBAND modem/passthrough are incomplete. See their board guides.
- Back up saves and states before upgrading. Ordinary v24 and assembled PowerFest v25 states are distinct; ST010 and XBAND state save/load are intentionally unsupported. Physical PowerFest rewind/TAS UI verification remains outstanding.
- Some title-screen passes have later graphics or gameplay defects. Remaining unresolved entries are documented without assuming they are bad dumps.

## Documentation and developer resources

| Getting started | Technical reference |
| :--- | :--- |
| [User guide](docs/USER_GUIDE.md) | [Core and developer guide](docs/DEVELOPER_GUIDE.md) |
| [Build and installation](docs/PLATFORMS.md) | [Accuracy and diagnostics](docs/ACCURACY_CURRENT.md) |
| [Release notes](docs/RELEASE_NOTES_v0.3.md) | [Compatibility register](docs/COMPATIBILITY_CURRENT.md) |
| [Contributing](CONTRIBUTING.md) | [Verification history](docs/VERIFICATION_HISTORY.md) |
| [PowerFest board](docs/POWERFEST_BOARD.md) | [ST010](docs/ST010_BOARD.md) · [XBAND](docs/XBAND_BOARD.md) |

See the [documentation index](docs/README.md) for historical baselines, test methodology and release readiness. Hardware is separated into `src/backend/core/` and `include/snes/`, the native API into `src/core/` and `include/CipherSNES/`, the SDL2 desktop into `src/desktop/`, and regression harnesses into `tests/`.

## Reporting issues

Please include the CipherSNES version or commit, Linux distribution, cartridge region, ROM SHA-256, expected and observed behavior and steps to reproduce. Search [existing issues](https://github.com/HodgkinsStudios/CipherSNES/issues) first. Do not attach copyrighted ROMs or firmware.

## Acknowledgements

CipherSNES benefits from independent test suites, reference implementations and SNES hardware documentation. See [third-party notices](THIRD_PARTY_NOTICES.md) for UI component licensing and the [accuracy register](docs/ACCURACY_CURRENT.md) for diagnostic identities. Thanks to the SNES emulation and preservation community for documenting hardware behavior.

## License

CipherSNES is distributed under the [MIT License](LICENSE). Copyright © 2026 Hodgkins Studios. See [third-party notices](THIRD_PARTY_NOTICES.md). No commercial game ROMs, external test-ROM binaries, firmware, private saves or precompiled executables are included in the source distribution.

Nintendo, Super Nintendo and Super Famicom are trademarks of their respective owners. CipherSNES is an independent project and is not affiliated with or endorsed by Nintendo.
