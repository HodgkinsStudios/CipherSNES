# CipherSNES — User guide

[Back to README](../README.md) · [Install/build](PLATFORMS.md) · [Frontend design](UI_UPGRADE_CP036.md)

Applies to the v0.3.2 prerelease candidate.

## Opening a game

Open a legally obtained raw SNES cartridge or supported ZIP through File → Open ROM or drag-and-drop. Region and cartridge hardware are detected automatically. No ROMs or firmware are bundled.

## Menus

| Menu | Function |
|---|---|
| File | Open ROM, import user-supplied SPC700 IPL, quit |
| Emulation | Pause, reset, cartridge reload, states/slots, speed, enable rewind |
| View | Windowed, fullscreen, stretched, status bar, integer scaling, experimental video filter, screenshot |
| Settings | Preferences, controller configuration, ports, mute, DSP voices |
| Tools | Video recording, TAS, cheats, Game Genie encoder/decoder, hardware information |
| Help | Keyboard shortcuts, About |

Ctrl+F1 opens keyboard menu navigation; arrows, Enter and Escape navigate. Ctrl+O opens a ROM; Ctrl+Q quits. F2 resets, Shift+F2 reloads the cartridge, P pauses, F5 saves, F8 loads, F6 selects the next slot, F9 captures a PNG, F10 starts and F12 stops AVI, F11 toggles fullscreen, Escape cycles display modes (or closes a panel). Hold R for enabled rewind or T for fast-forward. Settings panels suspend emulation; held inputs are suppressed on return.

## Preferences and controllers

The seven categories are General, Video, Audio, Input, Emulation, Recording and Advanced. Appearance supports System, Light and Dark; changes save automatically. Host volume is separate from recorded samples. The optional filter is a frontend horizontal RGB presentation filter, not a calibrated analog decoder. Native RGB is default.

Controller configuration has two port tabs plus a Hotkeys view. Click the keyboard or pad binding, then press the desired control. Select device to cycle Auto, Keyboard only or available controllers. Save commits bindings and device choice; Return discards edits since Save. All twelve SNES buttons are present. Standard pads and mouse are available on both ports; port 2 also supports Super Scope and single Justifier. Port settings may disconnect devices. The primary desktop retains exclusive gamepad/keyboard game input switching; keyboard hotkeys continue to work.

## Recording, rewind and TAS

PNG and AVI use native unfiltered game frames; AVI includes stereo 32 kHz PCM and stops on resolution change. Video notification, timer and output folder can be set in Recording. Open recording directory uses the desktop file manager. Rewind is opt-in, up to 600 snapshots within the 64 MiB history budget; resolution changes clear history. It requires supported transient states and standard pads, all voices, no AVI or active cheats. TAS requires compatible states and standard pads with all voices. Optional three-second countdown precedes recording; rewind can branch recording or move playback cursor. The CSNTAS1 movie format is unchanged. Cheats default disabled; PAR writes remain limited to canonical WRAM. ST010 and XBAND states/rewind/TAS remain unsupported.

## Saves and firmware

Default user data: `~/.local/share/HodgkinsStudios/CipherSNES/` or `$XDG_DATA_HOME/HodgkinsStudios/CipherSNES/`. Back up this directory before upgrading. Ordinary states write v24; assembled PowerFest writes v25. Do not exchange states between ROM identities/configurations.

- [PowerFest](POWERFEST_BOARD.md): explicit four-chip manifest, partial experimental board/tournament support.
- [ST010](ST010_BOARD.md): raw cartridge and authorized 53,248-byte sidecar; no ZIP sidecar support.
- [XBAND](XBAND_BOARD.md): incomplete experimental disconnected board.

[Current compatibility](COMPATIBILITY_CURRENT.md) is startup-only; [known problems](PROBLEM_ROMS.md) describes outstanding issues. Physical controller/desktop/audio testing remains separate from automated tests.
