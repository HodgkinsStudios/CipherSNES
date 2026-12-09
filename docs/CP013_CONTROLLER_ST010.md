# CP013 — Controller serial accuracy and experimental uPD96050

Restored from verified CP012 (SHA-256 `dfbc9f098fcd10ef57ed6f2ed14404e78a622acae95d12da7299f2f2c2734de9`). No title-specific patches or external emulator code imported.

## Controller changes

`Bus::stepMasterCycles` now advances the real serial ports throughout the existing 4224-master-clock auto-read window rather than snapshotting a controller word at completion. Results shift in at 16 edges, with a 128-clock initial phase in this model. WRIO selects the multitap pair for both manual and automatic reads. The multitap identification signature is returned while latch is asserted. Added optional controller MMIO trace events. Synthetic CTest exercises standard pads, auto/manual transitions, mouse continuation, both multitap pairs and disconnected ports. Hardware start phase, exact clock edges, WRIO behavior during concurrent access and peripheral timing still need more testing. Existing state format unchanged; old states saved in the middle of an auto-read may not replay identically because the old implementation did not advance serial positions. No claim of exact hardware timing.

## Experimental uPD96050

Original standalone instruction-level implementation in `include/snes/core/Upd96050.hpp` and `src/backend/core/Upd96050.cpp`. Loads caller-provided 52 KiB packed program/data image with explicit endian selection; executes OP/RT/JP/LD, arithmetic and signed multiply, accumulator flags, moves, data-ROM and RAM access, branches and subroutines, DR/SR 8/16-bit host handshake, and fractional nominal clock advancement. Unknown branch encodings fault. Synthetic firmware is constructed in the regression program at runtime and never retained. Unit tests check high-bank calls/returns, upper RAM and data-ROM addressing, multiply, DR transfer and status, endian decoding, carry/zero branches and clock remainder. Tests are self-authored, not a physical chip oracle. No real firmware, full opcode coverage, serial-pin behavior, interrupt handling, bus contention, board mapping, battery persistence, integration with cartridge scheduling, or save-state support verified. The nominal clock defaults to 11 MHz pending board verification. This core is deliberately not enabled by the commercial cartridge loader; ST010/ST011/ST018 remain unsupported in production. Do not mark F1 ROC II PASS without real firmware and visual startup confirmation. No firmware bytes included.

Technical references: https://patrickjohnston.org/ASM/ROM%20data/snestek.htm (uPD77C25/96050 opcode, host I/O and ST010 sections); https://snes.nesdev.org/wiki/Controller_reading ; https://wiki.superfamicom.org/controllers . Independent implementation; no external emulator source code used.

## Retests

- X2/X3: exact raw hashes matched CP012. Both title menus observed at 1320 frames using ordinary late Start, no new screen files. CX4 status clear.
- `cx4test.sfc`, `cx4test.swc`: exact raw hashes, all 7 result rows each PASS at 1200 frames, PC 00:812F. `controller strobebehavior.smc`: exact raw hash, 600 frames with B held then A added; explicit Passed, PC 00:882B.
- NFL Quarterback Club beta: 600 frames, unchanged unsupported-device message, PC B1:8209. The controller MMIO trace has ten matching events, all writes to $4200/$4201; no manual or automatic result register reads in the captured run. NMI trace confirms handler execution and wait flag $166A clears. This does not establish the root cause; investigate startup initialization and data-bank/MMIO behavior, not fake controller results.
- F1 ROC II: exact raw hash, loader rejection unchanged. No identifiable ST010 firmware in supplied archives. For future integration, require a user-provided verified firmware dump, wire board decoding and RAM/battery state, serialize chip runtime with firmware identity, and validate with real software. No ST011/ST018 claim.

Native Linux Release build, CTest 6/6. Only targeted ROMs rerun. Totals unchanged: 673/2/311 games; 122/31/66 diagnostics. Full post-change ROM sweep, physical Ubuntu desktop, legacy mid-auto-read save migration and actual ST010 verification remain outstanding. No GitHub access or publication, no game screenshots or ROMs in archive.
