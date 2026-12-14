# Changelog

## v0.3.2 — prepared release candidate (CP047)

- Consolidates CP038–CP046 hardware improvements listed below; 130/24/65 diagnostic entries and 965/3/18 commercial entries (cumulative).
- Updates version metadata, release documentation and clean public source export; no new emulation behavior or ROM verdicts.
- Preserves v24/v25 states, CSNTAS1 movies, all 22 CTests and the redesigned desktop. Publication not authorized.

### Development CP046 — HDMA descriptor and transfer phases

- Separate data and descriptor passes, perform discarded descriptor reads, decrement full eight-bit counter, sample HDMA reads midway and write at end of eight-clock slot.
- Four exact HDMA timing entries improve 13 -> 12/32 mismatching words; MDR first H improves one dot. Both diagnostic types remain FAIL. All 22 CTests, thirteen PASS controls retained.
- No version, layout, frontend or GitHub changes. See `docs/CP046_SUMMARY.md`.

### Development CP045 — DSP output envelope and register latches

- Apply the previous envelope to the current voice output; calculate the next envelope after publishing ENVX/OUTX. Read external latches instead of live ENVX.
- Expanded envelope and v24/v25 state fixtures; 22/22 CTests. 17 paired probes retain CP044 framebuffer/CPU endpoints; no new ROM verdicts.
- Reject unsuccessful WRAM refresh/ALU experiments; see `docs/CP045_SUMMARY.md`. No version, state-layout, frontend or GitHub changes.

### Development CP044 — IRQB bus polling and discarded instruction reads

- Correct IRQ admission when hardware interrupt stack writes affect CPU MMIO, final bus-slot IRQ sampling, and implied instruction discarded reads for pending interrupts.
- Both exact IRQB entries now pass all five subtests. Diagnostics 130 PASS / 24 FAIL / 65 UNVERIFIED; IRQ SRAM mismatches 1617 -> 1562, still FAIL.
- Extended IRQ mask and interrupt-entry regressions, all 22 CTests pass. No version, save-state format, frontend or commercial verdict change; no GitHub writes. See `docs/CP044_SUMMARY.md`.

### Development CP043 — Hardware interrupt entry and RTI phases

- Perform hardware IRQ/NMI discarded opcode read and internal cycle before stacking; RTI idles before stack pulls.
- New failing-before/passing-after interrupt entry regression; 22/22 CTests. IRQB first three stages pass, NMI table mismatches 1382 -> 533; no new whole-ROM verdicts.
- Preserve v0.3.1, v24/v25 state layout, frontend and historical records. See `docs/CP043_SUMMARY.md`.

### Development CP042 — CPU memory phases and IRQ mask polling

- Fix indexed store/RMW timing, stack-relative operand phases and 16-bit high-first RMW writes.
- Sample the previous I mask during CLI, SEI, REP, SEP and PLP final-cycle IRQ polling; RTI uses restored status.
- Four IRQ demo diagnostic entries (two distinct hashes) now reach verified terminal PASS; 128/26/65 diagnostic ledger. 21/21 CTests. See `docs/CP042_SUMMARY.md`.
- Preserve v0.3.1, frontend, state layout and prior evidence. No GitHub writes.

### Development CP041 — DSP hidden envelope and SA-1 host open bus

- Correct bent-increase GAIN use of the prior tentative envelope; preserve v24/v25 layout with tagged latch in existing counter field and legacy fallback.
- Correct main CPU SA-1 MMIO reads ($2300 readable, other window addresses open bus).
- 19/19 CTests, five exact PASS controls, all 21 unique failed images exercised. No new full diagnostic passes; #86 unconditional failure branch documented; #87 envelope rates unchanged.
- See `docs/CP041_SUMMARY.md`.

### Development CP040 — S-DSP echo and envelope transitions

- Correct echo FIR chronology, signed arithmetic, voice accumulation and echo writeback; correct GAIN and ADSR envelope mode transitions.
- Two new failing-before/passing-after CTests; 16/16. #87 advances beyond echo and GAIN transition tests to envelope rates, remains FAIL. Four passing SPC controls reproduce prior framebuffer hashes. No verdict change.
- Preserve frontend, v24/v25 state layout and v0.3.1. See `docs/CP040_SUMMARY.md`.

### Development CP039 — SPC700 memory and control timing

- Correct duplicate bit-operation reads, AND1 timing, TSET/TCLR readback, branch and stack sequencing, indexed-pointer phases and implied indirect dummy reads.
- Blargg memory-access and SMP diagnostics reach explicit PASSED TESTS; 124 PASS / 30 FAIL / 65 UNVERIFIED. 14/14 CTests; commercial verdicts unchanged.
- Preserve frontend, v24/v25 state layout and published version. See `docs/CP039_SUMMARY.md`.

### Development CP038 — SPC700 data-access timing

- Correct auto-increment store, selected indexed and indirect accesses, indirect ALU source ordering and word reads. Preserve nominal cycle totals and state layouts.
- New regression fails CP037 and passes CP038; 13/13 CTests. Exact ROM hashes and paired execution evidence recorded, no game or diagnostic verdict change.
- No version bump or GitHub changes. See `docs/CP038_SUMMARY.md`.

## v0.3.1 — frontend modernization (CP036 candidate)

- CipherNES-style six-menu desktop, theme system, optional Cairo typography, status bar, seven-category Preferences and controller/hotkey panels.
- Persistent host controller choice, keyboard menu navigation, host master volume, optional presentation filter, recording folder shortcut and TAS countdown.
- Bounded compressed frontend rewind with framebuffer deltas, stereo reverse audio and TAS branch cursor; existing v24/v25 states and CSNTAS1 format retained.
- Native Linux candidate metadata and manual prerelease workflow; all hardware/API files and ROM verdicts unchanged.

## v0.3 — prepared release candidate (CP035)

- Prepare version 0.3.0, Linux package and explicit manual prerelease workflow; no GitHub publication performed.
- Restyle README after CipherNES, refresh active user/developer guides and release notes, add exact unresolved-game register and verify current ledgers.
- Carry forward CP034: 965 PASS / 3 FAIL / 18 UNVERIFIED of 986; diagnostic 122/31/66 of 219. Eleven ROM-free regressions; no new commercial or diagnostic ROM verdicts.
- Preserve all prior core behavior, frozen baseline reports and complete development evidence in the private checkpoint; stage separate cleaned release source.

## NEXT CP034 — SPC700 bus sequencing

- Correct direct-direct ALU/MOV and INCW/DECW access order without changing instruction clocks; new regression fails inherited implementation and passes final implementation. 11/11 CTests.
- Eight inherited-core traces and five completed final-core unverified retests; no additional PASS promotion. Mario Kart title retained, Wordtris gameplay visible in partial control. 965/3/18, no full post-fix sweep.

## NEXT CP033 — idle boot sweep and HiROM DSP-1 decoder

- Retested all 20 inherited unverified ROMs with idle boot on CP032; final-core title verification promotes Best of the Best and Firearm prototype (later rendering still corrupt). 965 PASS / 3 FAIL / 18 UNVERIFIED.
- Correct Mode 21 DSP-1 DR/SR decode, leave ordinary ROM/SRAM visible and make status non-destructive. Synthetic regression failed before and passes after; Mario Kart title remains visible, Ballz remains unverified. 10/10 CTests, no full final-core sweep.

## NEXT CP032 — PPU open bus and extended game retests

- Correct CPU/PPU1 read-data latch selection for write-only registers and SLHV; update PPU1 latch on multiply reads, not CPU writes. Expanded hardware regression fails pre-fix and passes afterward. Wordtris menu and gameplay verified; Jungle Strike helicopter gameplay and SOS idle title also verified.
- All 23 inherited unverified entries retested on baseline; targeted final-core confirmations. 963 PASS / 3 FAIL / 20 UNVERIFIED, 10/10 CTests. PowerFest natural input replay reaches frame 2142; 58 samples and text trace identical across fix. No complete tournament, diagnostic or full post-fix sweep.

## NEXT CP031 — PPU state restore and targeted ROM retests

- Rebuild the PPU derived brightness lookup on successful state load. No state format change. New regression fails on inherited implementation and passes on final core, covering persistent and transient ordinary and event states. Actual CP030 PowerFest state restores with 73 consecutive visible replay frames identical to uninterrupted execution.
- Famicom Tantei Club Part II and Ys III now PASS on final core; NFL beta title pass confirmed. 960/3/23 games; diagnostics carried forward; 10/10 CTests. No complete tournament, desktop rewind test or full post-fix sweep.

## NEXT CP030 — PowerFest save-state support

- Four-chip-only v25 state format records selected chip, configured timer duration, exact remaining master clocks, timeout status and shared RAM plus existing DSP/core state. Ordinary cartridges retain v24 and legacy readers. XBAND/ST010 remain gated.
- Synthetic board tests cover memory/disk/transient state, expiry, pending DSP byte, wrong chip identity and CRC rejection. Real assembled PowerFest reaches Lost Levels naturally at frame 643 and replays frames 721–840 from a snapshot with byte-identical complete states. Real CP029 ordinary v24 state migrates and replays identically in CP030.
- Native Release build, 9/9 CTests, no verdict changes. Full tournament, actual desktop rewind and complete post-fix sweep remain outstanding.

## NEXT CP029 — Experimental XBAND cartridge board

- Dedicated BIOS/SRAM mapping, battery persistence, open-bus-aware I/O, disconnected Rockwell modem RAM/configuration transactions and GPIO, opt-in and safe state gating.
- XBAND CPU STOP eliminated; 1800 frames complete without menu (all sampled frames black). Actual RC2324DPL reset/self-test response and FRED/passthrough incomplete; no fabricated result.
- New synthetic board regression; 9/9 CTests, native Linux Release build, unaffected NFL control traces identical. Game counts unchanged: 958/3/25. Diagnostic verdicts unchanged; full sweep outstanding.

## NEXT CP028 — SRAM metadata recovery and ST010 integration

- Conservative 2 KiB SRAM inference for credible plain RAM-board headers with invalid size exponents, preserving ROM bytes. NFL Quarterback Club beta reaches title.
- Experimental firmware-driven ST010 cartridge integration, host handshake, RAM mirroring, clocking, persistence and safe state rejection; genuine firmware still required.
- Natural PowerFest timer expiry and return to scoring verified through 24,000 frames. 958/3/25; 8/8 CTests; full post-fix sweep remains outstanding.

## NEXT CP027 — experimental PowerFest event board

- Explicit four-chip MX15001-style board, shared RAM, selection, timer, DSP bridge and `.pf94` manifest loading. Scoring and Lost Levels PASS in assembled configuration only. 957/4/25; seven CTests pass and Linux desktop builds. Remaining board transitions and full sweep outstanding. Save states/rewind/TAS unsupported in event mode.

## NEXT CP026 — cartridge decoding accuracy

- Shared loader header scoring and large DSP1 LoROM decoding fix; Batman, Skuljagger beta and Super Bases Loaded 2 now PASS. 955/6/25; synthetic regressions pass. Broader DSP changes rejected to preserve PowerFest Mario Kart title boot. Full sweep outstanding.

## NEXT CP025 — remaining ROM triage

- 33 targeted retests on CP024 corrected core, 15 new passes, 7 confirmed startup failures; ledger 952/9/25. All 80 CP023 targets retested. No new core changes, full resweep or GitHub changes.

## NEXT CP024 — CPU MMIO open bus and extended retests

- Corrected write-only CPU register reads to retain MDR; added a regression that fails on CP023. Both Mask variants now reach menu/gameplay.
- 47 targeted retests, 33 new passes; game ledger 937/2/47; diagnostic verdicts carried forward. No full resweep or GitHub changes.

## NEXT CP023 — differentiated long-intro retests

- 24 targeted 3600-frame retests on unchanged CP019 core; 22 new PASS, 2 unresolved. Working ledger 904/2/80; diagnostics unchanged.
- Updated evidence, documentation and handoff; no emulator core or GitHub changes.

## NEXT CP022 — final queued extended retests

- Completed 46 queued extended retests; 29 new PASS, 17 unresolved. Working game ledger 882/2/102; diagnostic ledger unchanged 122/31/66.
- Extended queue empty; 102 remaining unverified require deeper investigation. No emulator core or GitHub changes.

## NEXT CP021 — extended compatibility retests

- Retested 25 previously unverified ROMs on unchanged CP019 core; 17 new PASS, 8 unresolved. Working game ledger 853/2/131; diagnostic ledger unchanged 122/31/66.
- Updated exact-hash evidence, remaining queues and handoff. No GitHub or emulator core changes.

## NEXT CP020 — extended compatibility retests

- Retested 25 previously unverified ROMs on unchanged CP019 core; 21 new PASS, 4 unresolved. Working game ledger 836/2/148; diagnostic ledger unchanged 122/31/66.
- Updated exact-hash evidence, remaining queues and handoff. No GitHub or emulator core changes.

## NEXT CP019 — local WAI interrupt accuracy

- Fix late IRQ/NMI admission on WAI wake; add synthetic regression that fails against CP018.
- Three Mystic Quest variants reach title/name entry and gameplay; visual defects remain. Retest 20 games, 14 new PASS. Working game ledger 815/2/169; diagnostic ledger 122/31/66 with nine targeted checks retaining prior verdicts.
- Existing v0.2 prerelease and frozen baselines unchanged; no GitHub changes.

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
