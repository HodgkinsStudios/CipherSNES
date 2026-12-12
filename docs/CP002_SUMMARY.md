# CipherSNES — accuracy baseline (NEXT CP002)

2026-12-07 · Native Linux · version 0.1.0. No emulation behavior changed.

| Status | Entries | Unique raw SHA-256 hashes |
|---|---:|---:|
| PASS | 110 | 102 |
| FAIL | 12 | 8 |
| UNVERIFIED | 97 | 80 |
| Total | 219 | 190 |

Verdict coverage: 122/219 (55.71%). CP001: 82 PASS, 8 FAIL, 129 UNVERIFIED. CP002 added 28 PASS, 4 FAIL. Pass rate is not hardware accuracy. See [CP001 archived report](CP001_ACCURACY_ARCHIVE.md), [CSV](baseline/TEST_ROM_BASELINE.csv), [JSON](baseline/TEST_ROM_BASELINE.json), evidence (private archive: `baseline/evidence/cp002/`).

## Method

Restored CP001 SHA-256 `2462d26aaf2664bfae7b57451af2ce6e22c70cf314ae30e63d872d7afb0131b4`; all 219 ROM bytes independently matched their recorded hashes. Rebuilt native X11 and probe, CTest 1/1 passed. Ran targeted fresh instances using 120–1800 frames, plus explicit controller input sequences. All four ADC/SBC variants and two earlier 8-bit variants reached Passed. The Sour DMA IRQ test matched all 19 author-listed results. Exact duplicates 008/148 independently rerun. CP002 uses human review of explicit displayed terminal text and source/reference values, not a generalized OCR classifier. Result screenshots and JSON retained; raw RAM and ROMs excluded. HblankEmuTest pass is limited to its visible author-defined condition, not overall PPU accuracy.

Unresolved: hardware measurements, interactive multi-stage tests, dump comparisons, analog/visual/audio tests, revision-specific glitches, and timeouts. `spc_mem_access_times` red table not sufficient to assign FAIL. `test_math` and `test_mul` blue STP only indicate capture completion. RetroRegen reached splash but Start pulses did not progress. `test_noise` CP001 timeout remains unresolved. No commercial games tested, no GitHub edits. Ubuntu GUI and GTK still unverified.

