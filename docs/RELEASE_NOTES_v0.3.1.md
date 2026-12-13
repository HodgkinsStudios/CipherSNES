# CipherSNES v0.3.1 — desktop modernization candidate

Native Ubuntu/Linux, C++17 and SDL2. The primary desktop has been redesigned to follow CipherNES. No emulator hardware fixes or ROM verdict changes in this update. The optional X11/GTK launchers remain available.

## Highlights

- Six menus, System/Light/Dark appearance, optional system Cairo text, compact status bar, and seven-category Preferences.
- Tabbed twelve-button SNES controller configuration, hotkeys, persistent host controller selection, and keyboard menu navigation.
- Master host volume, output folder shortcut, TAS recording countdown, compressed rewind with frame and stereo-audio history, and TAS cursor branching. Native capture and state formats are unchanged.
- Existing SNES peripherals, recording, cheats, firmware loading and experimental boards are retained. Optional presentation filter is a simple horizontal RGB filter, not an analog SNES composite decoder.

## Recorded evidence

| Suite | PASS | FAIL | UNVERIFIED | Total |
|---|---:|---:|---:|---:|
| Games | 965 | 3 | 18 | 986 |
| Diagnostic ROMs | 122 | 31 | 66 | 219 |

Both registers are inherited CP034 evidence, not a new full sweep. Two game PASS entries require assembled PowerFest. Startup PASS does not imply full gameplay. [Frontend guide](UI_UPGRADE_CP036.md) · [Current limitations](PROBLEM_ROMS.md) · [Verification](cp036_verification/VERIFICATION.txt).

The v0.3.1 native package is published only after the authorized Ubuntu release workflow passes build, tests, desktop smoke, package validation and checksums. Physical controller/audio testing and full post-fix sweeps remain outstanding. Back up user data before upgrading.
