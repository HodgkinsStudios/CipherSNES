# CP026 — cartridge decoding accuracy (2026-12-11 EST)

Restored CP025 only; SHA-256 `2cdacf7ac1014854bdd16982732ce033626f964170e6ea22e6cfcdcc1029729f`. Native Linux Release core build, desktop launcher disabled, 6/6 synthetic CTest passed. All 986 game SHA-256 hashes verified. Loader comparison across 986 entries changed only Batman (#54, HiROM $8011 to LoROM $8000) and Skuljagger beta (#678, false HiROM $FF09 to LoROM $8003). No ROM patches or new per-game heuristics. Loader penalizes mismatched map bytes with absent checksum, rewards common reset opcodes, and gives filled metadata candidates higher confidence only with eight coherent active interrupt vectors. Both synthetic competing-header cases pass; first fails against CP025.

Large LoROM DSP1 (>1 MiB) uses banks 60–6F/E0–EF, DR below $4000, SR above, and no longer intercepts program ROM. Status readiness is synchronous HLE, not cycle-accurate. Synthetic DSP multiply/status checks pass. A broader experimental decoder was tested on ten other DSP ROMs (eight existing passes remained visible, Ballz still inconclusive, PowerFest Mario Kart lost title and stopped). Rejected broad change, restored legacy behavior for all other board types. CP025 and final CP026 Mario Kart runs both show title at frame 600 and subsequent graphical corruption, preserving title-only PASS. Other eight DSP pass observations are intermediate-build evidence, not final resweep. Final build retested the three new passes and PowerFest Mario Kart for 3600 frames each; six remaining fails retested on intermediate CP026 with unchanged loader metadata and unaffected DSP board paths. Full final-build resweep not performed.

## Results

**955 PASS / 6 FAIL / 25 UNVERIFIED (986)**. Diagnostic results 122/31/66 unchanged, not rerun. No physical hardware test or full-game certification. No GitHub changes. Temporary test frame samples, ROMs, saves, firmware and build trees excluded from archive. All 9 original fails attempted.

- 54 Batman - Revenge of the Joker (U).smc: PASS; Corrected LoROM header selection; title/new game menu at 1080, Stage 1 at 2640 and gameplay at 3000.
- 678 Skuljagger - Revolt of the Westicans (USA) (Beta).sfc: PASS; Corrected false header selection; title at 1080, player mode menu at 2640, chapter 1 at 2880; intro still has rendering issues.
- 748 Super Bases Loaded 2 (USA).sfc: PASS; Large DSP1 LoROM board decode; title at 960, mode/team/stadium menus and match intro at 3600.
- 594 PowerFest 94 - Super Mario Kart (USA).sfc: PASS; Original title reproduced on final narrowed DSP core, same as CP025; later graphical corruption persists.
- 221 F1 ROC II - Race of Champions (U).smc: FAIL; ST010 family unsupported; loader explicitly rejects cartridge.
- 512 NFL Quarterback Club (USA) (Beta).sfc: FAIL; Unsupported device message persists; NMI wait at B1:8209/820C.
- 591 PowerFest 94 - Ken Griffey Jr. Presents Major League Baseball (USA).sfc: FAIL; PowerFest baseball component black screen; PC 00:F44C persists.
- 592 PowerFest 94 - Scoring (USA).sfc: FAIL; PowerFest scoring component black screen; PC 00:81FB–8203 loop persists.
- 593 PowerFest 94 - Super Mario Bros. - The Lost Levels (USA).sfc: FAIL; PowerFest Lost Levels component black screen; BRK loop at 00:0000–0002.
- 975 XBAND (USA).sfc: FAIL; XBAND startup CPU STOP at D0:3AD9 persists.

## Remaining work

ST010 firmware and uPD96050 integration (no verified firmware supplied); NFL beta controller detection path; PowerFest multi-component event cartridge mapping/control; XBAND modem and passthrough; later address the 25 unverified games and full compatibility/diagnostic sweep. PowerFest and XBAND board requirements are investigation hypotheses, not implemented or established root causes. Other DSP board windows remain legacy approximations.
