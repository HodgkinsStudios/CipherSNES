# CP034 — SPC700 bus-order regression and targeted startup traces (2026-12-11 EST)

Parent strictly CP033, archive 9,099,282 bytes SHA-256 `48b3da503b9a4325b2c888c76ae6eb4fd051537b38c2beec86b29c8979381ad8`; independently downloaded and verified against manifest and ZIP integrity in same session, clean extraction. Native Release baseline 10/10 CTests. Targets reused from CP033 verified ROM extraction. No GitHub operation.

## Inherited-core headless traces (1800 frames, eight completed)

- #15: CPU 84:A3A6/A3A9 polls $0104; SPC repeats driver wait at 0749–074F.
- #27: Repeated CPU BRK/RTI sequence; underlying cause not established.
- #152: CPU 00:82D2/82D4 polls direct-page counter; SPC remains active.
- #329: CPU 03:E02A/E02D polls $0106; SPC IPL waits for CC handshake at FFCF/FFD2.
- #452: CPU C2:C8CC/C8CF waits for audio-driver acknowledgement; SPC 0A00/0A03 repeats comparison.
- #676: CPU 00:B0A5/B0A8 waits for F3 echo; SPC 0446/0449 repeatedly reads port/input state.
- #774: CPU 96:8BB0/8BB3/8BB5 waits for IPL AA signature while uploaded SPC driver is still running.
- #929: Repeated CPU WRAM loop; SPC stopped.

Wait patterns are observations, not root causes. Correct shared SPC700 bus sequence for the six dp,dp ALU instructions (source fetch/read before destination fetch/read) and MOV dp,dp, and interleave low-byte read/write before high-byte read/write for INCW/DECW. Preserve result, NZ flags and cycle count; no fabricated port echoes or game-specific checks. Source of bus-order evidence: Kris Bleakley, SPC700 instruction operations table, https://www.crazysmart.net.au/kindred/files/spc700_inst_op.pdf (table 1-1 page 2). This improves access ordering, not proof of full cycle-exact behavior. New synthetic regression checks the mapped audio port latches, CMP non-write, result and bus phase sequence, INCW/DECW carry/borrow and cycle counts. It fails inherited code (`SPC bus access order`) and passes final code. Direct-page wrap edge not explicitly tested. All 11 CTests and native Linux Release build pass.

## Final CP034 visual review
- #15: 1800 completed frames, idle. Sunsoft then Iguana logo; wait persists, no title.
- #329: 1800 completed frames, idle. Iguana/starfield persists; no title.
- #452: 1800 completed frames, idle. EA basketball logo persists; copyright text alone not title/menu.
- #676: 1800 completed frames, idle. FCI logo then black; wait persists, no title.
- #774: 1800 completed frames, idle. Black sampled frames; no title.
- #780: 720 completed frames, idle. Recognizable Super Mario Kart title at frame 240; passing control retained.
- #512: partial input test. Sampled through frame 960; publisher logos, run interrupted before prior title milestone; previous PASS not changed.
- #956: partial input test. Wordtris options at frame 720 and gameplay screen at frames 1200/1440; run interrupted before 1800-frame target; prior PASS retained.

Final batch tool timeout interrupted two control runs. No compatibility verdict promoted or demoted on this pass; previous PASS evidence remains documented. 965 PASS / 3 FAIL / 18 UNVERIFIED of 986 (97.87%); diagnostic ledger 122/31/66 unchanged, no full post-fix sweep. Two PowerFest conditional assembled passes, three confirmed hardware blockers unchanged. User's priority is 18 unverified titles. Next: trace earliest APU handshake divergence, interrupt/WRAM flag waits and Super FX startup; consider paired independent reference traces, not forced acknowledgements. SGB BIOS variants need GB/ICD subsystem and attached GB game. Prototype-specific progression may require genuine controller actions; no assumption of bad dump. No new ROM, firmware, save, capture, binary or build tree in archive; preserve frozen history and include text evidence only.
