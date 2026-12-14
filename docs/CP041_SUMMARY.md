# CP041 — DSP hidden envelope latch and SA-1 host open bus

Parent CP040 private source: 9,866,544 bytes, SHA-256 `ab83a71d8728fe711dcb45e3f8d9cd676c73de227fd55eeee5dae67a7be30c3d`; all three manifest entries and ZIP integrity verified before clean extraction. Native Linux Release build with X11 (GTK disabled); baseline 16/16, final 19/19 CTests. Desktop Xvfb event and TAS playback smoke PASS. No GitHub operations or version bump.

## Implemented corrections

S-DSP bent-increase GAIN uses the previous tentative pre-clamp envelope even when rate gating suppresses a visible update. Store the latch as a tagged negative value in the previously used envelopeCounter slot to retain v24/v25 serialized layout. Legacy positive counters fall back to visible envelope on first update; old states cannot reconstruct information the previous core never stored. Tested actual CP040 v24 and assembled PowerFest v25 state files against CP041 and tested deterministic persistent/transient state replay. This is backward loading, not a promise that older executables understand the new semantics. Source reference: https://blog.weghos.com/snes9x/snes9x/apu/bapu/dsp/SPC_DSP.cpp.html .

SA-1 host reads of $2200–$23ff in system-bank mirrors now return main CPU open bus except $2300; embedded SA-1 register reads unaffected. Hardware reference: https://snes.nesdev.org/wiki/SA-1 . New `dsp-envelope-latch` and `sa1-host-open-bus` regressions fail CP040 and pass CP041; `dsp-envelope-state` tests restoration. No ROM patches, version-value hacks, or fake diagnostic success.

## Diagnostic results

All 30 failed entries and five passing controls matched exact raw SHA-256 and size. All 21 unique failed ROMs executed: 19 paired idle CP040/CP041 probes at 120–3000 frames reproduce identical framebuffer hash and reported CPU endpoint; #86 tested at 600 frames changes the host table to OPEN at $2301–$2310 but still displays FAILED; #87 at 3000 frames reproduces CP040's terminal `Envelope/envelope rates Failed 02`. The exact #86 SA1VersionCodeTest image has an unconditional branch at $00:9EA9 to the failure counter DEC at $00:9EAF, skipping the success INC. Its literal FAIL is retained, not counted as a pass or represented as a straightforward emulator defect. See targeted_results.txt for disassembly bytes and output hashes. #168 still has 11 mismatches against supplied SRAM oracle. Idle probes of interactive or revision-sensitive ROMs are not complete oracle tests. Nine duplicate entries verified by hash, not executed independently.

Five prior PASS controls #85/#88/#89/#90/#92 reproduce exact framebuffer hashes (600/600/5000/120/600 frames). No new ROM-level PASS or FAIL assignment. Diagnostics 124 PASS / 30 FAIL / 65 UNVERIFIED; games 965 PASS / 3 FAIL / 18 UNVERIFIED unchanged (no new commercial retest). Preserve all prior evidence. No new raw captures, ROMs, saves, binaries or build trees in archive.

## Next priorities and limitations

Investigate remaining DSP rate test with actual per-phase register/voice pipeline and rate timing; IRQ/NMI/HDMA and CPU math tests with adequate test inputs and original oracles. Independent executable reference/hardware comparison, physical audio/controller testing, GTK build and full regression/commercial sweep still outstanding. Maintain frontend, API and existing v24/v25 layout. See `docs/cp041_verification`, `docs/CHECKPOINT_RULES.md` and current ledgers. Continue known failed diagnostics first without abandoning prior approved hardware completion scope.
