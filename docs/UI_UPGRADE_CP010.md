# CipherSNES desktop upgrade — CP010

December 8, 2026 · CipherSNES 0.1.0 development source · Ubuntu-only target

Reference: supplied `CipherSMS-main.zip`. The new primary `src/desktop/` launcher adapts the actual reference's SDL2 drawing primitives, bitmap UI, menu layout, status bar, panel and chooser design. MIT notices retained under `third_party/`. The prior native X11 and GTK launchers remain optional Linux fallbacks; no Windows, macOS, Flatpak or AppImage build or package targets are maintained. Version unchanged; no release published.

## Desktop feature mapping

| Menu | Implemented SNES functionality |
| --- | --- |
| File | Load raw/ZIP ROM, native chooser and typed-path fallback, drag/drop, reset, optional 64-byte SPC700 IPL, quit |
| Input | Port 1/2 connect/disconnect, standard pad and mouse, port 2 Super Scope or single Justifier |
| Configure | Two-port 12-button keyboard/gamepad bindings, 9 hotkeys, default/save/unassign, auto hardware info, three display modes, 25/50/100% speed and 150% fast-forward hold |
| System | Pause, five save-state slots, bounded opt-in rewind |
| Record | PNG, raw AVI with 32 kHz stereo PCM, timer/toast, custom/default location, disabled recording settings while active |
| Audio | Mute, eight S-DSP voice toggles |
| TAS | Record/replay two standard controller masks per frame from a ROM-validated starting state, stop, reset-before-record |
| Cheats | Persist per-ROM Game Genie read patches and canonical 7E/7F WRAM PAR writes, encoder/decoder, individual/global enable |
| Help | CipherSNES About panel |

SNES hardware is detected automatically; no SMS hardware/region override or SMS cheat encoding. Game Genie support implements the SNES address permutation and byte substitution; PAR is deliberately limited to canonical WRAM, not MMIO or arbitrary hardware writes. Cheat files default disabled. Rewind retains at most 100 snapshots/64 MiB; capture is raw game output (timer/toast appear in UI only), stops on resolution change; TAS limited to standard pads, all eight voices and compatible state format, with rewind/cheats/capture mutually constrained. User-supplied firmware is not bundled. Legacy X11 common keyboard settings are migrated where recognized; new config, states, recordings and cheats are under the existing user data namespace (`$XDG_DATA_HOME/HodgkinsStudios/CipherSNES`, default `~/.local/share/HodgkinsStudios/CipherSNES`). State filenames use normalized cartridge identity; no promise of previous frontend state-slot filename migration.

Defaults: Ctrl+O open, Ctrl+Q quit, F2 reset, P pause, F5 save, F8 load, F6 next slot, F9 PNG, F10 start AVI, F12 stop AVI, F11 window/fullscreen, Esc cycle windowed/fullscreen/stretched (or close open panel/menu), R rewind (when enabled), T fast forward. Controller remap pauses the emulator while open.

## Verification

- CP009 SHA-256 verified against Drive metadata: `1be53a029a0a6b91aef5462368933e35aa4f4d4d9fb61bf3321f7770269b1361`.
- 37 hardware-backend files and 959 baseline/report/evidence files byte-identical. Only two host-facing core adapter files changed (Core.hpp/Core.cpp); no CPU/PPU/APU or cartridge hardware edits.
- CMake Release primary SDL2 and optional X11 + picker built; native install and branding audit passed.
- CTest 2/2: original generated raw/ZIP integration and new desktop feature test (state restore and corruption rejection, transient snapshot restore, actual ROM read override/WRAM effects, GG/PAR encoding, peripheral forwarding, capture writer).
- SDL event smoke on Xvfb: generated ROM, controller remap/save, About exit, save/load, PNG, stereo AVI validated by ffprobe (256x224, 32000 Hz, 2 channels), TAS recording and fresh-process replay (46 frames), fullscreen toggles, clean quit. Temporary original synthetic cartridge and captures automatically removed. No commercial ROM execution or screenshots.
- Native Linux install staged successfully. Build environment Debian 13, Xvfb/software renderer, dummy audio. Ubuntu physical desktop, real gamepad hotplug, pointer/light-gun behavior, audible audio quality, chooser interaction, long-run rewind, commercial title regressions, optional GTK build (dev dependencies absent), Code::Blocks and Make actual builds remain unverified. UI smoke validates exercised paths, not exhaustive parity or hardware accuracy.

Run smoke (X11 test environment with xvfb, x11-utils, libxtst6, Python 3, optional ffprobe):

```sh
SDL_AUDIODRIVER=dummy xvfb-run -a -s '-screen 0 1280x800x24' python3 tests/desktop_ui_smoke.py ./build-cmake/CipherSNES
```

Direct test playback: `CipherSNES path/to/rom.sfc --tas path/to/movie.tas --frames N --unpaced`.

## Frozen baselines

- Diagnostic 121 PASS / 32 FAIL / 66 UNVERIFIED (219 entries), unchanged.
- Games 663 PASS / 12 FAIL / 311 UNVERIFIED (986 entries), unchanged; title screen or equivalent only. No new compatibility verdicts.
