# CipherSNES v0.3 — experimental prerelease

Native Ubuntu 24.04 amd64 SDL2 desktop; C++17 source version 0.3.0. This is an experimental prerelease, not a stable or cycle-perfect emulator. Publication is gated on successful Ubuntu workflow validation and explicit maintainer approval.

## Highlights

- 965 of 986 game entries reach title/menu or equivalent (97.87%), up from 778 in the published v0.2 record. Three confirmed FAIL and 18 UNVERIFIED remain; two PASS require assembled PowerFest. Full gameplay is not implied.
- Shared CPU WAI/interrupt and MMIO open-bus fixes, PPU open-bus correction, PPU state brightness restoration, cartridge header/reset-vector detection, generic SRAM inference, LoROM/HiROM DSP decoding, SPC700 bus-order correction.
- Experimental PowerFest four-chip timer/ROM/RAM board, persistent/transient v25 states and deterministic natural Lost Levels replay. Natural Kart/baseball transition still unresolved; ordinary v24 states unchanged.
- Firmware-driven experimental ST010 board (authentic authorized sidecar required), experimental XBAND board and modem RAM transactions (no network service, POST not verified).
- Native Linux desktop with retained input/remapping, save states, rewind, recording, TAS, cheats and optional legacy launchers. Eleven original generated CTest regressions.
- CipherNES-inspired README, refreshed documentation, exact-hash compatibility and diagnostic ledgers, updated Linux package version and manual publication workflow.

## Recorded evidence and limitations

| Suite | PASS | FAIL | UNVERIFIED | Total |
|---|---:|---:|---:|---:|
| Games | 965 | 3 | 18 | 986 |
| Diagnostic ROMs | 122 | 31 | 66 | 219 |

Game counts are cumulative CP034 evidence, not a fresh complete v0.3 sweep; diagnostic results are carried forward. See [compatibility](COMPATIBILITY_CURRENT.md), [accuracy](ACCURACY_CURRENT.md), [unresolved titles](PROBLEM_ROMS.md), and [verification history](VERIFICATION_HISTORY.md). Firearm prototype and standalone PowerFest Kart have documented post-title graphics issues. SGB BIOS variants require integrated GB/ICD support; ST010 firmware, PowerFest tournament transitions, and XBAND modem reset/self-test remain blockers. Hardware timing, full gameplay, full post-fix sweeps and physical desktop/controller/audio verification remain incomplete.

Verify `SHA256SUMS.txt` in the download directory and install `CipherSNES-0.3.0-ubuntu24.04-amd64.deb` using `sudo apt install ./CipherSNES-0.3.0-ubuntu24.04-amd64.deb`. See [platform build guide](PLATFORMS.md). Back up saves before updating; ST010 and XBAND states are intentionally rejected, ordinary v24 and event v25 states are distinct. No game ROMs, firmware, saves or captured game media are distributed.
