# CP020 — extended unverified game retests (2026-12-10)

Restored CP019 full source only, independently SHA-256 verified against previously read Drive metadata: a1ae223694bbeac6647b034b0a91631712f9ccbfeefb8dfd847ed3eb99f216da. Reassembled the six supplied split ZIP parts using zip -s 0. Clean native Linux Release core build (desktop disabled); all six CTest regressions pass. No core/frontend edits and no GitHub changes.

Completed 25 of the 96 queued extended retests, each with exact ROM SHA-256, fresh saves, 1800 rendered frames and ordinary varied Start/A/B input; reviewed all twelve sampled frames per game, return codes 0. 21 PASS, 4 UNVERIFIED. No new FAIL. PASS is title/menu or equivalent only. Transient frame-review contact sheets were used locally then removed; no new commercial captures included in checkpoint. The full execution logs record frame hashes and CPU PC/PBR/stop state. The Mask beta and final both execute around $82:CA54–CA58 while producing black frames; common cause not yet established.

Game ledger: **836 PASS / 2 FAIL / 148 UNVERIFIED (986)**. 71 awaiting extended retests; 77 retested but unresolved. Diagnostic accuracy unchanged at 122 PASS / 31 FAIL / 66 UNVERIFIED. Frozen baselines and published v0.2 preserved. No full desktop validation, full post-CP019 resweep, or hardware validation.

## Individual verdicts

- 343 John Madden Football '93 (USA) (Rev 1).sfc: PASS, frame 600; John Madden Football '93 title; subsequent Buffalo at Washington matchup and coin toss.
- 346 Judge Dredd (USA).sfc: PASS, frame 600; Judge Dredd Start Game/Password title menu; later active scene and pause overlay.
- 347 Jungle Book, The (USA) (Beta).sfc: PASS, frame 1440; The Jungle Book Start Game/Options title menu; chapter one story card later.
- 348 Jungle Book, The (USA).sfc: PASS, frame 1440; The Jungle Book Start Game/Options title menu; chapter one story card later.
- 349 Jungle Strike (USA).sfc: UNVERIFIED, frame 1800; Jungle Strike title animation appears but lower logo and helicopter are visibly corrupted; no confirmed menu or complete title screen.
- 355 Justice League Task Force (USA).sfc: PASS, frame 1440; Justice League Task Force title with Story/Battle/Versus/Options.
- 361 Ken Griffey Jr.'s Winning Run (USA).sfc: PASS, frame 1560; Ken Griffey Jr.'s Winning Run recognizable title and later partial Press Start prompt; visible graphic defects.
- 363 Kid Klown in Crazy Chase (USA) (Beta).sfc: PASS, frame 840; Kid Klown in Crazy Chase Start/Option title; stage one and active gameplay scene later.
- 364 Kid Klown in Crazy Chase (USA).sfc: PASS, frame 840; Kid Klown in Crazy Chase Start/Option title; stage one and active gameplay scene later.
- 378 Knights of the Round (USA).sfc: PASS, frame 1320; Knights of the Round title with 1P/2P/Option and later player selection.
- 382 Lagoon (USA).sfc: UNVERIFIED, frame 1800; Castle and landscape intro followed by Nasir/Lakeland story dialogue; no confirmed title/menu or gameplay.
- 384 Last Action Hero (USA).sfc: PASS, frame 1440; Last Action Hero active city stage with Jack, score, energy and countdown; subsequent player animation and timer changes.
- 387 Legend (USA) (Beta).sfc: PASS, frame 1560; Legend title with 1 Player/Option/Start Legend menu.
- 388 Legend (USA).sfc: PASS, frame 1440; Legend title with player count/Option/Start Legend menu.
- 404 Lost Vikings 2 (USA).sfc: PASS, frame 1680; The Lost Vikings II title and New Game/Options/Password menu.
- 412 Madden NFL 96 (USA) (Sample).sfc: PASS, frame 1680; Madden NFL 96 complete title, EA Sports branding and licensed by Nintendo credit.
- 413 Madden NFL 96 (USA).sfc: PASS, frame 1680; Madden NFL 96 complete title, EA Sports branding and licensed by Nintendo credit.
- 429 Marvel Super Heroes - War of the Gems (USA) (Beta).sfc: PASS, frame 480; War of the Gems Press Start title, stage selection and character selection, later combat scene.
- 430 Marvel Super Heroes in War of the Gems (USA).sfc: PASS, frame 1440; War of the Gems title with Game Start/Option/Password.
- 431 Mary Shelley's Frankenstein (USA) (Beta).sfc: PASS, frame 1800; Mary Shelley's Frankenstein title with Start Game/Options/Password menu.
- 432 Mary Shelley's Frankenstein (USA).sfc: PASS, frame 1800; Mary Shelley's Frankenstein title with Start Game/Options/Password menu.
- 433 Mask, The (USA) (Beta).sfc: UNVERIFIED, frame 1800; All sampled frames black; CPU not stopped, no title or explicit error.
- 434 Mask, The (USA).sfc: UNVERIFIED, frame 1800; All sampled frames black; CPU not stopped, no title or explicit error.
- 436 Maui Mallard in Cold Shadow (USA).sfc: PASS, frame 1680; Cold Shadow title and Game Start/Options/Password menu, dark/partially distorted graphics.
- 437 Mecarobot Golf (USA).sfc: PASS, frame 1320; Recognizable Mecarobot Golf title over robot and golf course; subsequent intro scenes.
