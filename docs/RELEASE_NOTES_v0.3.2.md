# CipherSNES v0.3.2 — hardware accuracy update

Prepared native Ubuntu/Linux x86-64 prerelease candidate, based on CP046 and packaged in CP047. Publication is gated by the Ubuntu release workflow. Independent C++17 SNES/Super Famicom core with the existing SDL2 desktop.

## Changes since v0.3.1

- SPC700 memory and control timing: selected operand, pointer, stack and branch phases (CP038–039). Two diagnostic entries now pass.
- S-DSP echo arithmetic, GAIN/ADSR transitions, hidden envelope latch and sample output/ENVX/OUTX ordering (CP040–041, CP045). Full envelope-rate and per-clock pipeline accuracy remains incomplete.
- SA-1 host MMIO open bus (CP041).
- 65C816 memory phases, IRQ mask polling, interrupt entry and RTI, final bus-slot IRQ sampling and conditional discarded reads (CP042–044). Four IRQ demo entries and two IRQB entries promoted; both IRQB copies satisfy all five original checks.
- HDMA descriptor order, discarded reads, full line counter and half-slot transfer phases (CP046). Partial timing improvements, not complete HDMA/MDR passes.
- Retain all desktop features, battery SRAM, ordinary v24 and assembled PowerFest v25 save-state formats and CSNTAS1 TAS movies. Back up user data before upgrading.

## Recorded evidence

| Register | PASS | FAIL | UNVERIFIED | Total |
|---|---:|---:|---:|---:|
| Games | 965 | 3 | 18 | 986 |
| Diagnostic ROMs | 130 | 24 | 65 | 219 |

Game startup 97.87%; diagnostic entry pass rate 59.36% (not a hardware accuracy percentage). 18 unique failed diagnostic hashes. Compared with v0.3.1, eight diagnostic entries promoted (seven FAIL and one UNVERIFIED to PASS). 22 ROM-free CTests in the core. Results are cumulative, not fresh full sweeps. Startup PASS is not full-game playability; two PowerFest entries require the assembled four-chip configuration. See [diagnostic register](ACCURACY_CURRENT.md), [compatibility](COMPATIBILITY_CURRENT.md), [remaining game blockers](PROBLEM_ROMS.md) and [hardware completeness](HARDWARE_COMPLETENESS.md).

Remaining known limitations include IRQ/NMI timing, HDMA/MDR arbitration, hardware math, DSP rate and voice pipeline, PPU/revision-sensitive behavior and experimental enhancement chips. Physical controller/audio testing, calibrated performance, full ROM sweeps and Ubuntu release CI remain outstanding. No ROMs or firmware bundled.

[Build/install](PLATFORMS.md) · [User guide](USER_GUIDE.md) · [Release checklist](RELEASE_CHECKLIST.md) · [Changelog](../CHANGELOG.md)
