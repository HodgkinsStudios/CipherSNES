# CP006 — Game compatibility sweep, batch 1

Date: 2026-12-08 (America/Toronto). Parent CP005 SHA-256: `fb7de11613e17e8b89a993a9d3c23d8c67ae070c201bde47e4e64c25d9c3d745`.

## Scope and results

Reassembled six parts of the supplied game archive using Info-ZIP `zip -s 0`; extracted outer 986 ZIPs and read each sole cartridge member using Python zipfile (CRC checked on read). 986 ROM entries, 981 unique raw SHA-256 hashes, 1,437,159,424 extracted bytes. Original sources untouched. Raw SHA-256 includes any copier header; exact duplicate bytes retain separate entries. Archive name and exact member filename are preserved. Sort by archive filename casefold then original filename; indexes stable across batches. Extensionless ROM extracted to an `.sfc` local alias; raw filename and bytes retained in inventory.

Batch 1 entries 0001–0500: 500 attempted, 649 executions, including 149 generic controller-input retries. 644 executions completed the requested frame budget; five loader rejections. PASS 118, FAIL 7, UNVERIFIED 375. Entries 0501–0986: 486 NOT_TESTED. Final compatibility document deferred until after both batches, per user.

PASS requires visually recognizable game title, selection menu, or recognizable in-game/demo scene. This is a limited startup milestone, not full gameplay/audio/rendering accuracy; observed obvious defects noted. FAIL requires explicit load rejection, frame fault, or ROM-reported blocking error. UNVERIFIED = title not confirmed, not a failure verdict. No automatic non-black-screen PASS. Samples reviewed in memory; no new game screenshots, screen captures, frame dumps, save files or ROM binaries included. Prior diagnostic evidence remains byte-identical. Frame sampling can miss brief titles. No physical hardware or frontend GUI testing.

Initial 156 entries: 240 emulated frames (samples 60, 120, 240). Entries 157–500: 600 frames passive (samples 60,120,240,360,600). 149 of first 156 retried with 600 frames, Start pulse at 180 and every 120 frames thereafter, A pulse at 240 and every 120 frames thereafter, two frames held, via normal controller API. Additional samples at 180,300,420,480,540. Full video rendering each frame. Experimental chips allowed so timing-sensitive supported processors are exercised; explicit unsupported chips still rejected. Fresh System and separate save base for each execution. No per-game hacks. No interactive retry for entries 157–500 this pass. No claim that every unverified ROM is broken. A beta/prototype invalid reset vector may reflect source dump rather than emulator. No game-specific fixes, no GitHub actions.

Linux Release build and CTest 1/1 PASS; 54 source/include files byte-identical to CP005, 939 frozen baseline/evidence files byte-identical. No GTK or Ubuntu desktop test. Test ROMs not rerun.

## Files

- `docs/game_sweep/GAME_ROMSET_INVENTORY.csv`: all 986 exact ROM filenames, paths, sizes, hashes.
- `docs/game_sweep/GAME_COMPATIBILITY_PROGRESS.csv`: all 986 with status, evidence, run budget and attempts.
- `docs/game_sweep/CP006_BATCH_0001_0500.csv`: exactly the first 500.
- `docs/game_sweep/CP006_EXECUTION_LOG.jsonl`: text-only per-attempt logs and sample color-count/nonblack statistics (not screenshots).
- `tools/game_sweep_probe.cpp`: standalone read-only harness; prints transient RGB buffers only to stdout, never image files. Do not redirect stdout to a file; consume in memory. Build against the verified native core.

## Next pass

CP007: continue entries 0501–0986 only (486). Keep CP006 ledger intact and append results. Use longer startup budgets and normal controller input when feasible; revisit unresolved entries after the initial full collection sweep. Once both batches attempted, produce compatibility document with every game name, SHA-256 and status, including unresolved entries. No fixes until sweep completed or explicit authorization.
