# CipherSNES v0.2 prerelease

Ubuntu 24.04 x86-64 native SDL2 desktop package. C++17 source is provided for native Linux builds including optional X11 and GTK3 launchers. This is an experimental prerelease, not a stable or cycle-perfect emulator.

- CipherSMS-inspired desktop, two-port remapping, peripheral controls, save states, rewind, PNG/AVI capture, eight DSP voice controls, TAS input movies and SNES cheats.
- Improved CPU operand timing, cartridge mapping, CX4 instruction execution and controller polling.
- Game compatibility: 778 PASS / 2 FAIL / 206 UNVERIFIED across 986 entries. Diagnostic accuracy: 122 PASS / 31 FAIL / 66 UNVERIFIED across 219 entries. These are targeted retests plus carried-forward results through CP014, not a complete rerun on v0.2. PASS for games means title/menu or equivalent, not full gameplay.
- Known limitations: F1 ROC II requires ST010 firmware and integration; NFL Quarterback Club (Beta) still reports a controller error. CX4 timing and uPD96050 implementation are experimental. Rendering, audio and interrupt timing issues remain. Physical controller/audio testing remains outstanding.

Verify `SHA256SUMS.txt`; install with `sudo apt install ./CipherSNES-0.2.0-ubuntu24.04-amd64.deb`. See README and current accuracy/compatibility reports for details. No ROMs or firmware included.
