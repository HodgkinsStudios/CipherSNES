# CipherSNES — Build and installation

[Back to README](../README.md)

Ubuntu Linux is the sole supported development platform. The primary desktop uses SDL2 loaded at runtime and an optional GTK3 native chooser with typed-path fallback. No Windows, macOS, Flatpak or AppImage targets or distribution recipes are maintained.

## Build from source

```bash
sudo apt update
sudo apt install build-essential cmake pkg-config libarchive-dev libsdl2-2.0-0 libgtk-3-0t64
cmake -S . -B build-cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build-cmake --parallel 2
ctest --test-dir build-cmake --output-on-failure
./build-cmake/CipherSNES
```

The GTK runtime package is `libgtk-3-0` on older Ubuntu releases. Optional legacy Linux launchers:

```bash
sudo apt install libx11-dev libgtk-3-dev libsdl2-dev
cmake -S . -B build-legacy -DCMAKE_BUILD_TYPE=Release -DCIPHERSNES_BUILD_X11=ON -DCIPHERSNES_BUILD_GTK=ON
cmake --build build-legacy --parallel 2
./build-legacy/CipherSNES-X11
./build-legacy/CipherSNES-GTK
```

Native install: `cmake --install build-cmake --prefix "$HOME/.local"`. GNU Make: `make -j2 launcher` then `./RUN_CipherSNES.sh`; optional `make launcher-x11`, `make launcher-gtk`, `make core`. Code::Blocks is configured for the primary desktop. `CIPHERSNES_BUILD_SHARED=ON` builds a shared core. Physical Ubuntu desktop verification is still required. See the release evidence and verification history for automated test scope. See [UI upgrade](UI_UPGRADE_CP036.md). Optional Cairo and GIO are runtime-loaded; the fallback bitmap font remains available.

## v0.3.2 native packages

The authorized release workflow targets Ubuntu 24.04 x86-64. When the v0.3.2 native desktop package is published, install with `sudo apt install ./CipherSNES-0.3.2-ubuntu24.04-amd64.deb`. See the project Releases page for available downloads. Verify assets against `SHA256SUMS.txt` before installing. No alternative OS or containerized packages are produced. The optional legacy frontends can be built from source.
