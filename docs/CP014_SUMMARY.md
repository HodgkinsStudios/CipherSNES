# CP014 — Completed bounded retest pass: documentation and unverified game retest

Date: 2026-12-09. Restored CP013 SHA-256 `252b6b6bb06e1c7d75ddee9be8f66b582bf444e531a8058f74b9ab6cae413357`. Clean native Linux Release build and CTest 6/6 PASS. Verified 986/986 raw ROM SHA-256 hashes after joining all six original parts. No emulator/core/frontend changes; no new diagnostic ROM executions. Frozen CP005/CP009 reports and historical evidence preserved.

- Documentation: current accuracy and compatibility links promoted in README/developer guide; current name/hash/status tables regenerated from complete ledgers. Frozen baseline totals remain historical.
- Game queue: prioritize 156 entries with prior 600-frame budget, then 155 with prior 1,200-frame budget. CP014 uses 1,200/1,800 frames respectively and generic Start/A/B inputs. RGB samples reviewed only in memory; no new screen capture files or screen dumps saved. CPU/frame hashes and text review retained.
- Executions recorded: 158; visually adjudicated: 156; pending visual review: 2; not run in CP014: 153. Unreviewed attempts have no new verdict. New PASS: 105; new FAIL: 0. Current 986 entries: 778 PASS / 2 FAIL / 206 UNVERIFIED. Diagnostics: 122 PASS / 31 FAIL / 66 UNVERIFIED (all carried forward).
- F1 ROC II still requires real ST010 firmware/integration; NFL beta remains failed. No full post-fix sweep. Title PASS is a limited milestone. Dark/corrupted output noted even when title/menu recognizable; publisher or story-only intros and ambiguous blank output do not establish PASS/FAIL. Accessory BIOS remains unverified without matching cartridge/device.

See `cp014_verification/EXECUTION_LOG.jsonl`, `VISUAL_VERDICTS.json`, `QUEUE.json`, `PENDING_REVIEW.json`, `NOT_RUN.json` and current CSVs. Resume unreviewed runs as needed, prioritizing previously 600-frame entries that have not been retested. No GitHub access or release.
