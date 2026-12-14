# CP045 — DSP output envelope and external register latches

Parent strictly CP044 (10,494,338 bytes, SHA-256 `16315cec39e3cb4ba7f72f17f94a6ee2a6322e9163512bd843cdf9aa0ae00232`); independently restored from the Drive readback, ZIP checked and clean extracted. Baseline and final Linux Release/X11 22/22 CTests. Version v0.3.1, v24/v25 save layout, frontend and GitHub unchanged.

## Implemented
- Apply the already calculated envelope to current voice output, publish ENVX and OUTX from that output, then calculate the next envelope. CPU reads return published register values rather than live internal ENVX. Inactive voices publish zero at the sample boundary. This corrects ordering at the existing sample-level resolution, not a claim of full S-DSP clock-phase accuracy. Reference: Snes9x/blargg SPC_DSP.cpp V3c, V6–V9; independent code, no reference source copied. Per-clock write collisions, KON delay, noise/interpolation and shared rate phase remain incomplete.
- Expanded existing envelope modes fixture (external latch writes, first output, changing direct GAIN, ENVX/OUTX, inactive publication). New assertions fail on CP044 original DSP.cpp and pass CP045. Extended v24/v25 ordinary/transient DSP state round-trip to check external register latches; no layout change. Existing 22 CTests retained, all pass.

## Diagnostic evidence
17 exact raw hashes and sizes independently confirmed against the CP044 ledger; paired parent/final idle probes at 60–5000 frames all retain framebuffer SHA256 and CPU endpoint. Existing SRAM dumps, where produced, match byte-for-byte. This is limited evidence, not audio waveform equality or a fresh sweep. Eleven prior PASS controls include both IRQB images (success STP $84C3), IRQ/NMI demos, test_irq, test_irq4200 and four SPC diagnostics, including 5000-frame #089. Six failed probes remain FAIL: IRQ #006 1562/4096 mismatches, NMI #007 533/4096, math #168 11/320, HDMA #011, multiplication #147 and DSP #087 (2000 frames, envelope-rate failure screen unchanged). No new verdicts.

## Rejected experiments
Investigated hardware multiplication/division around WRAM refresh using original test_math source and temporary bus tracing. Revision-2 refresh alignment alone changed 11/320 to 12/320 mismatches; combining earlier ALU read sampling brought it back to 11/320. Both experimental variants passed all 22 CTests and IRQB, but neither improved the hardware oracle over CP044. Reverted all six affected files exactly; retained only text evidence of the experiments. Do not treat these experiments as implemented hardware features.

## Frontend and scope
Isolated Xvfb desktop smoke PASS: input binding, save/load, screenshots, stereo AVI recording and 46-frame TAS replay. Not physical testing. Optional GTK, independent reference executable, calibrated performance, full commercial and diagnostic sweep, audio fidelity and physical controller testing remain outstanding. No new ROM, firmware, private save, raw capture or build artifact included; preserve frozen historical evidence. No GitHub operations or release.

Diagnostic register remains 130 PASS / 24 FAIL / 65 UNVERIFIED (219 entries, 59.36%; 18 unique failed hashes). Commercial register inherited 965 PASS / 3 FAIL / 18 UNVERIFIED (986 entries, 97.87%). Next priority remaining IRQ/NMI first divergent events, HDMA/MDR and bus arbitration, shared DSP rate phase/full voice pipeline, math bus/refresh sequencing, PPU INIDISP and enhancement/revision diagnostics. Keep literal #086 SA1VersionCodeTest FAIL with documented unconditional failure branch. Full hardware scope retained.
