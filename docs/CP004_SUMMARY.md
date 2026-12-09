# CipherSNES — accuracy baseline (NEXT CP004)

2026-12-07 · Native Linux · version 0.1.0. No emulation behavior changed.

| Status | Entries | Unique raw SHA-256 hashes |
|---|---:|---:|
| PASS | 121 | 110 |
| FAIL | 32 | 23 |
| UNVERIFIED | 66 | 57 |
| Total | 219 | 190 |

Verdict coverage: 153/219 (69.86%). CP003: 115 PASS, 23 FAIL, 81 UNVERIFIED. CP004 added 6 PASS and 9 FAIL entries (3 PASS and 4 FAIL unique hashes). Pass rate is not hardware accuracy. See [CP003 archive](CP003_ACCURACY_ARCHIVE.md), [CSV](baseline/TEST_ROM_BASELINE.csv), [JSON](baseline/TEST_ROM_BASELINE.json), evidence (archived evidence: `baseline/evidence/cp004/terminal_oracles.json`).

## Method and limitations

Restored CP003 SHA-256 `1eece8bc76ecf60bf87b4a0b32feb93349010605a40df2581572c0d778e5432f`, verified every ROM raw SHA-256, built native Linux and passed CTest 1/1. All 54 source/include files byte-identical to CP003. Only testing tools and documentation changed; no commercial ROMs or GitHub modifications. Tests were targeted, not a full fresh sweep. Duplicate verdicts propagated only by identical raw SHA-256.

IRQ/NMI verdicts are based on executed ROM-defined terminal loops and code signatures, not color alone. The 005 variant executes only test 4, unlike 132. Embedded expected table provenance for IRQ is not independently verified on a physical SNES; the NMI source explicitly documents real hardware capture. The no-glitch control 191 verdict is limited to visible sprite geometry at two sampled frames.

Other observations remain UNVERIFIED: HBlank VRAM test 002 changes the pattern halfway down but its exact artifact behavior is not verified; 003 lacks a precise stress-test reference. 018 three sampled frames stationary, but mixed-mode output not fully validated. SMP speed 183 measured 31,999 Hz DSP sample rate, near nominal 32 kHz but outside the few supplied hardware samples; no universal tolerance or fixed hardware revision specified. 149/150 remained black/nonterminal after 3000 frames, SRAM all FF at 600 frames; not a diagnostic FAIL without a validated completion/field timing oracle. Noise 180 completed five frames; the 60-frame retry was interrupted by the execution limit before a result was saved. All ten S-CPU-A DMA variants completed 600 frames with green/no red output, but this does not prove hardware-specific glitches or an exhaustive no-error control. Timing measurements 081/082/083/100/103 and other probes retained, not declared PASS just for completion. Prior CP003 limitations including frontend input timing, Ubuntu desktop/GTK, and revision-specific references still apply.

## Newly adjudicated

| ID | ROM | Status | Evidence |
|---|---|---|---|
| 004 | snes-test-roms-master/KungFuFurby-test-ROMs/demo_irqtest.smc | FAIL | IRQ demo variant; SRAM test index 05, subsequent bytes 01 01. 600 frames; reached ROM-defined FAIL loop at PC $808e, verified terminal CGRAM writes and uniform framebuffer. Capture (archived evidence: `baseline/evidence/cp004/004.png`) |
| 005 | snes-test-roms-master/KungFuFurby-test-ROMs/demo_nmitest.smc | PASS | NMI demo variant; executes test 4 only (binary startup selects 04), SRAM 04 02; no claim of all four tests. 600 frames; reached ROM-defined PASS loop at PC $803e, verified terminal CGRAM writes and uniform framebuffer. Capture (archived evidence: `baseline/evidence/cp004/005.png`) |
| 006 | snes-test-roms-master/KungFuFurby-test-ROMs/irq.smc | FAIL | IRQ timing comparator, 4096-byte embedded table at normalized ROM offset 0x8000. Final SRAM mismatches 1619/4096 bytes against embedded expected table; first at offset 0x0, actual 2a expected 0f. 3000 frames; reached ROM-defined FAIL loop at PC $80b1, verified terminal CGRAM writes and uniform framebuffer. Capture (archived evidence: `baseline/evidence/cp004/006_3000.png`) |
| 007 | snes-test-roms-master/KungFuFurby-test-ROMs/nmi.smc | FAIL | NMI timing comparator; supplied nmi.asm documents hardware-captured expected table. Final SRAM mismatches 1382/4096 bytes against embedded expected table; first at offset 0x0, actual 21 expected 20. 600 frames; reached ROM-defined FAIL loop at PC $808d, verified terminal CGRAM writes and uniform framebuffer. Capture (archived evidence: `baseline/evidence/cp004/007.png`) |
| 131 | snes-test-roms-master/jonasquinn-test-roms/nmi_irq/demo_irq.smc | FAIL | IRQ demo; supplied demo_irq.asm defines red fail and blue pass, SRAM test index 05. 600 frames; reached ROM-defined FAIL loop at PC $808e, verified terminal CGRAM writes and uniform framebuffer. Capture (archived evidence: `baseline/evidence/cp004/131.png`) |
| 132 | snes-test-roms-master/jonasquinn-test-roms/nmi_irq/demo_nmi.smc | PASS | NMI demo; supplied demo_nmi.asm defines red fail and blue pass; startup calls tests 1 through 4, SRAM index 04. 600 frames; reached ROM-defined PASS loop at PC $8059, verified terminal CGRAM writes and uniform framebuffer. Capture (archived evidence: `baseline/evidence/cp004/132.png`) |
| 191 | snes-test-roms-master/undisbeliever-inidisp/hdma-2100-glitch-2ch-0a.sfc | PASS | Author README and hdma-2100-glitch-2ch-0a.asm explicitly identify a no-sprite-glitch control; HDMA alternates brightness $0f/$0d. Frame 60 equals frame 120; 4172 yellow OBJ pixels match clean control 205 in position exactly. Feature-scoped visible no-glitch verdict, not a general hardware timing guarantee. Capture (archived evidence: `baseline/evidence/cp004/191_120.png`) |

