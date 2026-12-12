# CP027 — experimental PowerFest event board (2026-12-11 EST)

Restored CP026 only; archive SHA-256 `7f9346c41be53a6cc16570d837a544d457bb974a5e61cbf2a405a966fb057524` matched Drive metadata. Verified eight target ROM hashes, including all six fails and two controls. Six original fails reproduced on CP026. The scoring ROM's shared-RAM test loop and the Lost Levels standalone BRK loop motivated implementing their actual four-chip board instead of patching ROMs.

Implemented opt-in MX15001-style PowerFest board, shared RAM, chip selection, approximate competition timer, ROM bank windows and existing HLE DSP-1 bridge. Added `.pf94` manifest loading to the public core and default Linux desktop picker. Fixed an intermediate dangling secondary-CPU runtime pointer after moving Cartridge by rebinding before reset. Normal single-ROM mapping remains unchanged. No game-specific ROM patches. Save states, rewind/TAS snapshots unsupported for this board; save-state rejection happens before file truncation. Full hardware timing and exact DSP fidelity remain incomplete.

Direct assembled-board run completed 1800 frames; manifest run scheduled for 3600 interrupted by execution limit after logged frame 2160. Both show scoring title at frame 120, transition to chip 1 at 643 and Lost Levels World 1-1 at 960. Manifest run also shows movement through pipes, score 400. Temporary visual captures were used for verification (exception to historical no-new-captures rule) and excluded from checkpoint; no commercial ROMs, firmware, saves, images or build trees added. New synthetic board test and six existing tests pass (7/7); native Linux Release desktop compiled. No physical desktop testing or complete post-fix resweep. No project GitHub changes; attempted read-only external ares reference lookup returned 404.

## Results

**957 PASS / 4 FAIL / 25 UNVERIFIED (986 entries)**, with two conditional multi-chip PASS entries. Diagnostic results 122/31/66 unchanged. Frozen baseline unchanged. Prior individual-file FAIL evidence retained. Ledger scopes PASS to hardware manifest configuration, not standalone dump boot. Prior standalone Kart title-only PASS carried forward; its assembled-board transition remains unverified.

- #592 Scoring: PASS in assembled `.pf94` configuration; title confirmed.
- #593 Lost Levels: PASS in assembled `.pf94` configuration; gameplay confirmed.
- #591 Baseball: previous standalone FAIL remains; included in board, but no natural transition reached.
- #221 F1 ROC II: ST010/011/018 loader rejection; firmware/integration missing.
- #512 NFL Quarterback Club beta: device error, NMI wait B1:8209/820C.
- #975 XBAND: CPU STOP D0:3AD9, board/modem/passthrough missing.

Next investigate baseball and Mario Kart natural transitions; validate timer end to end, then NFL beta controller detection and ST010/XBAND hardware. Maintain exact evidence, preserve old verdicts without asserting a full sweep. See POWERFEST_BOARD.md and cp027_verification.
