# CipherSNES — User guide (v0.3 candidate)

[Back to README](../README.md) · [Install/build](PLATFORMS.md)

## Getting started

Launch `CipherSNES` (installed package) or `./build-cmake/CipherSNES` (source build). Use File → Load Rom, the native chooser or typed-path fallback, or drag a supported raw cartridge or ZIP onto the window. Use legally obtained cartridge images. Region and cartridge hardware are detected by the core. Compatibility is scoped to the actual boards and titles tested.

## Desktop controls

| Menu | Function |
|---|---|
| File | Load raw/ZIP ROM, reset, optional user-supplied 64-byte SPC700 IPL, quit |
| Input | Connect/disconnect two ports, standard pad and mouse, port 2 Super Scope or single Justifier |
| Configure | Two-port bindings and hotkeys, save/reset/unassign, display mode and speed |
| System | Pause, save/load and choose among five slots, enable bounded rewind |
| Record | PNG and AVI capture; optional custom directory |
| Audio | Mute and eight individual S-DSP voices |
| TAS | Record/replay two standard pad masks per frame from a compatible state |
| Cheats | SNES Game Genie read patches and canonical 7E/7F WRAM PAR writes |
| Help | About CipherSNES |

Defaults: Ctrl+O open, Ctrl+Q quit, F2 reset, P pause, F5 save, F8 load, F6 next slot, F9 PNG, F10 start AVI, F12 stop AVI, F11 fullscreen, Esc cycles windowed/fullscreen/stretched (or closes an open panel/menu), R held for enabled rewind, T held for fast-forward. Opening controller remapping pauses emulation. Input bindings and hotkeys persist.

Rewind is opt-in and bounded to 100 snapshots/64 MiB; capture writes raw game frames and stereo 32 kHz PCM, stops on resolution change. TAS requires compatible states, standard pads and all eight voices; capture, cheats and rewind have mutual restrictions. Cheats default disabled; PAR writes are deliberately limited to canonical WRAM. These are user tools, not compatibility-test workarounds.

## Saves and firmware

Default data directory: `~/.local/share/HodgkinsStudios/CipherSNES/` (or `$XDG_DATA_HOME/HodgkinsStudios/CipherSNES/`). Back up the entire directory before upgrading. Ordinary states write v24; assembled PowerFest writes v25. Do not exchange states between different ROM identities or cartridge configurations. ST010 and XBAND states/rewind/TAS are unsupported. Physical desktop PowerFest rewind/TAS is not certified.

- [PowerFest four-chip manifest](POWERFEST_BOARD.md): requires the four raw component images; timer and partial tournament behavior are experimental.
- [ST010 sidecar](ST010_BOARD.md): use a raw cartridge file and authorized 53,248-byte firmware; ZIP sidecar resolution is unsupported.
- [XBAND](XBAND_BOARD.md): incomplete experimental disconnected interface, not online service support.

No game ROM, firmware or external diagnostic binaries are provided. [Current compatibility](COMPATIBILITY_CURRENT.md) is startup-only; [known problems](PROBLEM_ROMS.md) and [historical UI guide](UI_UPGRADE_CP010.md) describe evidence and limitations.
