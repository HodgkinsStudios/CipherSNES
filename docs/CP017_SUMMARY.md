# CP017 — post-release compatibility retest (2026-12-09)

Restored CP016 only; SHA-256 ea443c35d6f654d0681daf7ca543956e5e2bd6eb4d1cbc2aba9d93d2747a15df matches recorded Drive metadata. Prior interrupted CP017 run had no recoverable ledger or archive. Re-extracted and verified all 986 ROMs. Clean Release core build with desktop launcher disabled and all six CTest regressions passed.

Completed 24/155 queued extended retests (1800 frames, varied Start/A/B, full rendering, fresh save directory); 17 PASS, 7 UNVERIFIED, all execution return codes 0. Every sampled frame of unresolved entries reviewed, no screenshots written. Current game results 795 PASS / 2 FAIL / 189 UNVERIFIED. Diagnostics 122/31/66 carried forward. No core/frontend modifications, no new hardware fixes, no GitHub modifications. Published v0.2 reports remain unchanged. 131 entries still await extended retests, 58 already retested but unresolved (7 this pass, 51 CP014).

Title-screen PASS is not full gameplay verification. American Gladiators and Chavez II show graphical defects. No full compatibility resweep or physical device testing.
