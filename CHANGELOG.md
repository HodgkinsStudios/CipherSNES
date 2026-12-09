# Changelog

## v0.2 — prerelease (December 9, 2026)

- Native Ubuntu Linux only; CipherSMS-style SDL2 desktop with optional Linux X11 and GTK3 fallbacks.
- CPU operand timing, cartridge mapping, CX4 instruction execution and controller polling improvements; experimental standalone uPD96050 foundation.
- Working compatibility: 778 PASS / 2 FAIL / 206 UNVERIFIED (986 entries); diagnostic accuracy: 122 / 31 / 66 (219 entries). Targeted retests plus carried-forward results; no fresh complete sweep.
- Native Ubuntu x86-64 package and checksum workflow; prerelease, not a stable or cycle-accurate claim.
- Known blockers: F1 ROC II (ST010 firmware/integration), NFL Quarterback Club (Beta), and unresolved timing/rendering/audio diagnostics.

## NEXT CP014 — Documentation and unverified game retest

- Update README/developer guide to distinguish current working reports from frozen baselines.
- Retest 158 unverified games (156 visually reviewed); 105 newly confirmed PASS, no core changes.
- Native Linux Release build and 6/6 CTest regressions pass.

## NEXT CP013 — Controller serial accuracy and experimental ST010 foundation

- Clock actual controller serial lines throughout automatic polling; fix multitap identification and pair selection.
- Add standalone firmware-driven experimental uPD96050 interpreter and synthetic regression; production loader remains unchanged pending integration and firmware verification.
- Retain X2/X3 title-menu and CX4 diagnostic passes; controller strobe diagnostic retained. Both remaining game failures still reproduced.

## NEXT CP012 — CX4 instruction execution

- Execute cartridge-resident CX4 programs instead of fixed entry-number command handlers.
- Add mathematically generated data ROM, arithmetic, RAM and DMA paths, with timing still experimental.
- Mega Man X2/X3 reach their title menus without earlier CX4 self-test errors; retain both CX4 diagnostics.
- Add original synthetic CX4 regression and deterministic save-state replay evidence.

## NEXT CP011 — CPU timing and cartridge detection

- Correct CPU operand-phase timing and recover eight previously rejected cartridges using general mapping inference.
- Preserve frozen baseline provenance; multiplication timing diagnostic now passes.

## NEXT CP010 — CipherSMS-style Linux desktop

- Replace the default launcher with the SDL2 desktop shell adapted from CipherSMS.
- Add SNES remapping, peripherals, save states, rewind, recording, DSP controls, TAS and cheat UI.
- Retain legacy Linux launchers as optional fallbacks; no other platform builds.
- Preserve frozen CP009 baselines and hardware backend.
- Add original synthetic desktop regressions and event smoke.

## NEXT CP004 — interrupt and embedded-reference diagnostics

- Resolved 15 entries (6 PASS / 9 FAIL) across seven unique raw ROM hashes.
- Added terminal-loop, embedded table and no-glitch control evidence.
- Preserved all emulation source and previous verdicts.

## NEXT CP003 — reference and interactive diagnostic review

- Resolved 16 previously unverified entries (5 PASS / 11 FAIL); 81 remain.
- Added reference SRAM comparisons, image review, and varied-scanline input probe.
- Preserved all emulation source files and existing verdicts.

## NEXT CP002 — unverified diagnostic review

- Adjudicated 32 previously unverified entries using fresh execution and explicit results.
- Added controller-input probe and retained evidence; no core changes.

## NEXT CP001 — Ubuntu-only baseline (December 7, 2026)

- Removed non-Linux build and alternate distribution packaging paths; retained native X11 and optional GTK3/SDL2.
- Added a headless diagnostic probe and reproducible raw-hash inventory; no hardware accuracy fixes in this pass.
- Added a current diagnostic chart, execution evidence and local checkpoint handoff rules.

## v0.1 — fresh release candidate (November 15, 2026)

- Prepared a single clean cross-platform v0.1 source tree using the existing emulator core.
- Replaced the legacy project logo with the supplied CipherSNES neon badge everywhere: README, Linux X11 About/window icon, GTK3 About/window icon, application metadata, Windows EXE and macOS `.app` icon.
- Added native multi-resolution `.ico` and `.icns` icons, and regenerated X11's dependency-free PPM derivative from the approved source image.
- Retained the Linux X11 and GTK3/SDL2 frontend options and platform packaging scripts.
- Set program, package and release-workflow versions to 0.1; removed the previously pinned v0.2 automatic publisher.
- Removed the outdated previous-logo About screenshot pending a new verified capture.

**Validation:** current v0.1 GitHub Actions and real-device test outcomes must be recorded after they run. A passing synthetic ROM smoke test alone does not establish hardware accuracy.

See [Accuracy and compatibility](docs/ACCURACY_STATUS.md) for the limitations of the earlier historical diagnostic baseline.
