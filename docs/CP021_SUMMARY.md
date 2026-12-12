# CP021 — extended unverified game retests (2026-12-10)

Continued directly from the CP020 working tree; its packaged archive SHA-256 matches Drive metadata: 5de1d533b69d2a9617e1983eb1e8ab1b21bbfb5799a83f9ddea74f4e3fe5d1ee. Reused the same reassembled six-part ROMset and identical CP020 native Linux Release core executable (desktop disabled); all six CTest regressions rerun and pass. No core/frontend edits and no GitHub changes.

Completed 25 of the 71 queued extended retests, each with exact ROM SHA-256, fresh saves, 1800 rendered frames and ordinary varied Start/A/B input; reviewed all twelve sampled frames per game, return codes 0. 17 PASS, 8 UNVERIFIED. No new FAIL. PASS is title/menu or equivalent only. Transient frame-review contact sheets were used locally then removed; no new commercial captures included in checkpoint. The full execution logs record frame hashes and CPU PC/PBR/stop state. Mr. Do! renders black throughout; both Mr. Bloopy prototypes show only background fragments. NBA Jam Tournament Edition variants and NBA Live 97/98 may warrant a longer intro budget. The original NFL Quarterback Club retail now reaches its title; the separate original beta failure remains unchanged.

Game ledger: **853 PASS / 2 FAIL / 131 UNVERIFIED (986)**. 46 awaiting extended retests; 85 retested but unresolved. Diagnostic accuracy unchanged at 122 PASS / 31 FAIL / 66 UNVERIFIED. Frozen baselines and published v0.2 preserved. No full desktop validation, full post-CP019 resweep, or hardware validation.

## Individual verdicts

- 449 Metal Morph (USA).sfc: PASS, frame 1680; Metal Morph Control Center menu with Start/Options/Audio; some graphic distortion.
- 450 Metal Warriors (USA).sfc: PASS, frame 1440; Recognizable Metal Warriors title over starfield; later dark intro scene.
- 452 Michael Jordan - Chaos in the Windy City (USA).sfc: UNVERIFIED, frame 1800; Basketball and stack logo remains essentially unchanged after frame 600; no title/menu.
- 455 Mickey's Playtown Adventure - A Day of Discovery! (USA) (Proto).sfc: PASS, frame 1320; Mickey's Playtown Adventure Press Start title, age selection and later room scene.
- 466 MLBPA Baseball (USA).sfc: PASS, frame 1800; MLBPA Baseball title and Game Select menu.
- 470 Mortal Kombat (USA).sfc: PASS, frame 1680; Mortal Kombat title and Tournament/Options menu.
- 471 Mortal Kombat 3 (USA) (Beta 1).sfc: PASS, frame 1680; Mortal Kombat 3 Select Your Fighter character menu.
- 472 Mortal Kombat 3 (USA) (Beta 2).sfc: PASS, frame 1080; Mortal Kombat 3 fighter select, Choose Your Destiny and later Round 1/Fight.
- 474 Mortal Kombat II (USA) (Rev 1).sfc: PASS, frame 1800; Mortal Kombat II Start menu and Choose Your Fighter selection.
- 478 Mr. Bloopy - Saves the World (USA) (Proto) (1994-06-21 Levels 000).sfc: UNVERIFIED, frame 1800; Repeated city/building/cave backgrounds, no clear menu, character or gameplay; prototype behavior not established.
- 479 Mr. Bloopy - Saves the World (USA) (Proto) (1994-06-22 Levels-B).sfc: UNVERIFIED, frame 1800; Mostly black with intermittent building background; no clear menu/character/gameplay.
- 481 Mr. Do! (USA).sfc: UNVERIFIED, frame 1800; All sampled frames black; CPU not stopped; no explicit error.
- 485 Muhammad Ali Heavyweight Boxing (USA) (Proto).sfc: PASS, frame 480; Muhammad Ali title and Start/Options, later boxer profile and ring scene; noticeable graphics defects.
- 492 NBA Jam (USA) (Rev 1).sfc: PASS, frame 1680; NBA Jam title Press Start and Head to Head/Team Game/Options menu.
- 493 NBA Jam (USA).sfc: PASS, frame 1680; NBA Jam title Press Start and Head to Head/Team Game/Options menu.
- 494 NBA Jam - Tournament Edition (USA) (Beta).sfc: UNVERIFIED, frame 1800; Licensing and publisher logos, then white screen; no title/menu.
- 495 NBA Jam - Tournament Edition (USA).sfc: UNVERIFIED, frame 1800; Licensing and animated publisher logos, then mostly black; no title/menu.
- 496 NBA Live 95 (USA).sfc: PASS, frame 1560; NBA Live 95 recognizable title and Game Setup menu.
- 497 NBA Live 96 (USA).sfc: PASS, frame 1440; NBA Live 96 complete title and copyright over city skyline.
- 498 NBA Live 97 (USA).sfc: UNVERIFIED, frame 1800; EA/NuFX and NBA logos; late dark frames, no confirmed title/menu.
- 499 NBA Live 98 (USA).sfc: UNVERIFIED, frame 1800; Licensing, EA/THQ/Tiertex logos; no confirmed title/menu.
- 507 NCAA Football (USA).sfc: PASS, frame 1560; NCAA Football title, game options and home team selection.
- 513 NFL Quarterback Club (USA).sfc: PASS, frame 1440; NFL Quarterback Club title logo over sky; visibly stretched, later black; no menu or gameplay verified.
- 514 NFL Quarterback Club 96 (USA) (Beta).sfc: PASS, frame 1560; NFL Quarterback Club 96 Play menu, subsequent team selection; not the original NFL Quarterback Club beta failure.
- 515 NFL Quarterback Club 96 (USA).sfc: PASS, frame 1560; NFL Quarterback Club 96 title with Play/Practice/Simulation and game setup menu.
