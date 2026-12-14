# CipherSNES — Developer guide

[Back to README](../README.md) · [Platform builds](PLATFORMS.md) · [Contributing](../CONTRIBUTING.md)

CipherSNES is a C++17 SNES/Super Famicom emulator built around a reusable emulation core and platform-specific desktop frontends. This document covers architecture, build targets, verification and maintenance expectations.

## Source layout

| Location | Responsibility |
| --- | --- |
| `include/snes/` and `src/backend/core/` | CPU, PPU, SPC700, DSP, memory/bus, DMA, cartridges, enhancements, save states and system emulation |
| `src/backend/util/` | Backend support utilities |
| `include/CipherSNES/` and `src/core/` | Host-facing core API and helpers |
| `src/desktop/` | Primary CipherNES-style SDL2 desktop and Linux chooser |
| `src/frontend_x11.cpp` | Optional legacy Linux X11/XWayland frontend |
| `src/frontend_native_picker.cpp` | Linux native file-picker helper |
| `src/frontend/` | Optional Linux GTK3/SDL2 frontend |
| `tests/` | 22 ROM-free regression targets and desktop event smoke |
| `CMakeLists.txt` | Native Linux build configuration |
| `Makefile` and `CipherSNES.cbp` | Existing Linux GNU Make and Code::Blocks workflows |
| `packaging/` | Platform application packaging and metadata |
| `.github/workflows/` | Linux CI and manual v0.3.2 prerelease workflow |
| `assets/` | Application branding and icons |

The frontends must remain independent of emulator hardware behavior. They provide presentation, input, host audio and UI services to the shared core.

## Building and testing

**Native Linux CMake** (requires CMake 3.20+, C++17 compiler and libarchive):

~~~bash
cmake -S . -B build-cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build-cmake --parallel 2
ctest --test-dir build-cmake --output-on-failure
~~~

By default, Linux builds the SDL2 desktop frontend; use `-DCIPHERSNES_BUILD_X11=ON` for the optional legacy X11 launcher; use `-DCIPHERSNES_BUILD_GTK=ON` to build the GTK3/SDL2 frontend. Other options include `CIPHERSNES_BUILD_SHARED=ON` for a shared core and `BUILD_TESTING=OFF` to omit CTest targets. See the [platform guide](PLATFORMS.md) for the exact prerequisites and commands.

**Linux GNU Make and Code::Blocks:**

~~~bash
make -j2 launcher        # Primary SDL2 desktop launcher
make -j2 launcher-x11    # Optional legacy X11 and native picker
make -j2 launcher-gtk    # GTK3/SDL2 frontend (requires development dependencies)
make -j2 core            # static and shared core libraries
make -j2 shared          # shared core library
make clean               # remove Make-generated build/, bin/ and lib/
~~~

The Makefile defaults to optimized GCC compilation (`-O3 -flto=auto`). Reduce parallelism on low-memory systems. Build directories and generated binaries should not be committed.

## Emulation and accuracy policy

- Hardware behavior belongs in the core; operating-system interaction belongs in the frontend.
- Prefer documented hardware semantics and reproducible diagnostic evidence over title-specific hacks.
- Keep frontend frame pacing separate from emulated CPU/PPU/APU scheduling and timing.
- Do not classify a diagnostic as PASS solely because the emulator displays a frame, stops execution or survives a timeout.
- For each diagnostic, record the author's actual success/failure condition and classify **PASS**, **FAIL**, **UNVERIFIED**.
- Preserve Linux functionality when changing the shared core.

## Public regression test

The repository contains twenty-two CTest regressions; `tests/portable_smoke.cpp` generates an original minimal SNES cartridge program, loads raw and ZIP-archived forms, executes a short frame sequence and verifies deterministic output.

~~~bash
ctest --test-dir build-cmake --output-on-failure
~~~

The generated ROM/ZIP test covers a narrow loading/execution/video integration path. The suite also covers desktop features, loader/timing and PPU open bus, CX4 execution, controller autoread, uPD96050, PowerFest, ST010, XBAND, PPU state brightness, SPC bus ordering/access/control timing, DSP echo/envelope/latch/state, SA-1 host open bus, CPU memory phases and IRQ mask/entry, HDMA descriptor/read-write phases, and bounded frontend rewind compression, framebuffer and stereo replay. It **does not** prove CPU instruction accuracy, exact PPU rendering, DMA/HDMA behavior, SPC700/DSP fidelity or commercial game compatibility.

See the [current diagnostic results](ACCURACY_CURRENT.md) and [current game compatibility](COMPATIBILITY_CURRENT.md). The [frozen accuracy](ACCURACY_STATUS.md) and [frozen compatibility](COMPATIBILITY_STATUS.md) baselines are historical comparators. Historical CP70 results are not current results.

## Assets, user data and portability

The GTK frontend stores saves under a GLib-selected user-data location in the `HodgkinsStudios/CipherSNES` namespace. The Linux X11 frontend uses conventional XDG user directories where available. Application settings, local firmware and cartridge data should not be written to the source checkout.

Native installation uses CMake and the Linux desktop assets in `packaging/`. Test the primary desktop and optional Linux fallbacks where available. See [desktop feature guide](UI_UPGRADE_CP036.md).

## Pull requests and release hygiene

- Make focused changes and explain the expected behavior, implementation and testing evidence.
- Keep ROMs, firmware, proprietary test files, generated binaries, private saves and temporary diagnostics out of the repository.
- The synthetic regressions are **original generated tests** and belong in source control. External diagnostic ROM sets may be used separately when properly authorized.
- Update the changelog and user-facing documentation when features, platform support or externally visible behavior change.
- For a release, validate Ubuntu builds, package integrity, architecture, runtime dependencies and SHA-256 manifests.
- Do not report a source build as an emulator-accuracy pass.

Use the [release checklist](RELEASE_CHECKLIST.md) before publishing.
