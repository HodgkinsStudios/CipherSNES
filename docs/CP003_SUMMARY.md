# CipherSNES — accuracy baseline (NEXT CP003)

2026-12-07 · Native Linux · version 0.1.0. No emulation behavior changed.

| Status | Entries | Unique raw SHA-256 hashes |
|---|---:|---:|
| PASS | 115 | 107 |
| FAIL | 23 | 19 |
| UNVERIFIED | 81 | 64 |
| Total | 219 | 190 |

Verdict coverage: 138/219 (63.01%). CP002: 110 PASS, 12 FAIL, 97 UNVERIFIED. CP003 added 5 PASS, 11 FAIL. Pass rate is not hardware accuracy. See [CP002 archive](CP002_ACCURACY_ARCHIVE.md), [CSV](baseline/TEST_ROM_BASELINE.csv), [JSON](baseline/TEST_ROM_BASELINE.json), [evidence](baseline/evidence/cp003/).

## Method and limitations

Restored CP002 SHA-256 `0702464655250c64f4e7528df7b7b84e7884267b96f070f43e981a3d8371d51d`, independently matched 219 ROM hashes, rebuilt native Linux, CTest 1/1 passed. All 54 source/include files byte-identical to CP002. Freshly ran all 80 previously unverified unique hashes (60 or 600 frames, noise 2 frames), plus 14 120-frame repeat runs and interactive probes. All 80 completed assigned budget. `cp003_input_probe.cpp` uses public core API only. No commercial ROMs or GitHub edits.

Visual results are feature-scoped against supplied author captures, not exhaustive or independently captured hardware verification. INIDISP failures are relative to the supplied 3-chip reference, not a universal revision-independent verdict; probabilistic HDMA and flashcart-related glitches remain unverified. SRAM provenance is the supplied test archive, not independently verified physical hardware. Telling LYs passes with varying scanline inputs through core API but fails with frame-boundary input; desktop frontend is not proven. RetroRegen has two automatic failures, remaining manual checks not completed. `test_noise` two-frame retry does not settle its long-run timeout. No new core fixes, and prior PASS/FAIL verdicts unchanged. Ubuntu desktop/GTK still unverified.

## Newly adjudicated

| ID | ROM | Status | Evidence |
|---|---|---|---|
| 001 | RetroRegen-SNES-Test-latest/RetroRegen-SNES-Test-v0.3.13/RetroRegen-SNES-Test-v0.3.13.sfc | FAIL | RetroRegen chip diagnostic results: CPU/PPU2 timing cross-check FAIL and APU clock vs video FAIL; other 18 automatic rows PASS. 180-frame startup, Start/Down/A pulses, 1000-frame wait; manual operator checks not completed. Capture (archived evidence: `baseline/evidence/cp003/001_chip_4.png`) |
| 084 | snes-test-roms-master/VitorVilela7/SnesSpeedTest/speed_test_v51.sfc | FAIL | Author README speed table: WRAM/BW-RAM expected 5.37 MHz, measured 10.73835 MHz; I-RAM/I-RAM expected approximately 3.74 MHz, measured 10.73835 MHz. Large discrepancies are beyond nominal oscillator variation. Page 1/4 suffices to establish failure. Capture (archived evidence: `baseline/evidence/cp003/084_600.png`) |
| 123 | snes-test-roms-master/jonasquinn-test-roms/color_halve_proof/demo.smc | PASS | Author addsub_proof.txt: color math must halve after adding. All 128 top scanlines RGB (0,0,58) and remaining 96 RGB (0,0,66), corresponding to blue 7 and 8 in the core LUT; scope is this color-halving experiment. Capture (archived evidence: `baseline/evidence/cp003/123_60.png`) |
| 141 | snes-test-roms-master/jonasquinn-test-roms/rto/rto.smc | PASS | Supplied rto/correct.png RGB pixel-for-pixel match for entire 256x223 reference; emulator has 224 lines, extra bottom line excluded. Red bounds x15..44, y0..14, count 412. Incorrect reference differs. Capture (archived evidence: `baseline/evidence/cp003/141_60.png`) |
| 168 | snes-test-roms-master/jonasquinn-test-roms/test_math/test_math.sfc | FAIL | Completed STP and SRAM differs from supplied test_math.ufo and test_math.emu at offset 0x13: actual 02, both references 00. First 320 compared bytes vs UFO reference contain 11 mismatches. Reference provenance: archive names UFO/EMU; no fresh hardware capture. Capture (archived evidence: `baseline/evidence/cp003/168_600.png`) |
| 176 | snes-test-roms-master/jonasquinn-test-roms/test_mdrhdma2/test_mdrhdma.sfc | FAIL | Reached final blue loop and SRAM terminator AAAA. Source writes H counter words at offsets 0/2 and open bus samples from offset 4. Supplied test_mdrhdma.srm begins 1b 01 20 01 21 21 21 21; actual 19 01 1d 01 ff ff aa aa. Supplied reference provenance not independently verified. Capture (archived evidence: `baseline/evidence/cp003/176_600.png`) |
| 177 | snes-test-roms-master/jonasquinn-test-roms/test_mul/test_mul.sfc | FAIL | Completed STP. FF*01 operand pair matches test_mul.asm and results/mul-ff-01.ufo; first 19 written bytes differ in 7 places (offset 4 actual 01 vs 07). Also differs from supplied test_mul.srm. Capture (archived evidence: `baseline/evidence/cp003/177_600.png`) |
| 184 | snes-test-roms-master/tepples-tellinglys/tellinglys.sfc | PASS | Core input entropy test with public stepInstruction and 12 button presses at varied scanlines 15..191 reached explicit Pass! at frame 737. Frame-boundary input independently reached Incorrect behavior; frontend integration remains a known limitation (X11 polls outside runFrame). Verdict scoped to core API with varied input, not desktop frontend. Capture (archived evidence: `baseline/evidence/cp003/184_mid_final_13.png`) |
| 196 | snes-test-roms-master/undisbeliever-inidisp/hdma-21ff-glitch.sfc | PASS | Author README and 3-chip SFC capture label this a non-glitch control. Clean OBJ and brick pattern at frames 60 and 120, visually consistent with reference; scoped to captured no-glitch condition, not exhaustive pixel timing. Capture (archived evidence: `baseline/evidence/cp003/196_120.png`) |
| 200 | snes-test-roms-master/undisbeliever-inidisp/inidisp_d7_glitch_test.sfc | FAIL | 3-chip reference and author README show sprite glitch from $0f80 write. Frames 60 and 120 clean, identical RGB to non-glitch control 205; missing captured glitch. Scoped to author 3-chip reference. Capture (archived evidence: `baseline/evidence/cp003/200_120.png`) |
| 203 | snes-test-roms-master/undisbeliever-inidisp/inidisp_hammer_0f.sfc | FAIL | Author documents brightness glitch for STA $2100 and hardware capture shows affected brightness. Both frames 60/120 identical RGB to clean control 205. Scoped to documented 3-chip behavior. Capture (archived evidence: `baseline/evidence/cp003/203_120.png`) |
| 204 | snes-test-roms-master/undisbeliever-inidisp/inidisp_hammer_0f00.sfc | FAIL | Author documents brightness glitch for STX $20ff with $0f00 and hardware capture shows it. Both frames 60/120 identical RGB to clean control 205. Scoped to documented 3-chip behavior. Capture (archived evidence: `baseline/evidence/cp003/204_120.png`) |
| 205 | snes-test-roms-master/undisbeliever-inidisp/inidisp_hammer_0f0f.sfc | PASS | Author README and hardware capture explicitly say $0f0f control does not glitch. Clean OBJ/brick pattern at frames 60/120 consistent with reference. Scoped to captured no-glitch condition. Capture (archived evidence: `baseline/evidence/cp003/205_120.png`) |
| 206 | snes-test-roms-master/undisbeliever-inidisp/inidisp_hammer_0f8f.sfc | FAIL | Author hardware screenshot shows diagonal dark streaks and disrupted OBJ; both frames 60/120 clean and identical RGB to non-glitch control 205. Scoped to supplied 3-chip capture. Capture (archived evidence: `baseline/evidence/cp003/206_120.png`) |
| 208 | snes-test-roms-master/undisbeliever-inidisp/inidisp_hammer_0f_long.sfc | FAIL | Author documents sprite glitch for STA $802100 and supplied photo shows corruption; both frames 60/120 identical RGB to clean control 205. Scoped to author 3-chip capture. Capture (archived evidence: `baseline/evidence/cp003/208_120.png`) |
| 209 | snes-test-roms-master/undisbeliever-inidisp/inidisp_hammer_8f0f.sfc | FAIL | Author hardware reference shows diagonal illuminated lines against forced blank for $8f0f hammer; both frames 60/120 entirely black (one RGB value). Scoped to supplied 3-chip capture. Capture (archived evidence: `baseline/evidence/cp003/209_120.png`) |

