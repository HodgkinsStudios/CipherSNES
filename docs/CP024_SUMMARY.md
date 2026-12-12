# CP024 — extended retests and CPU register open bus (2026-12-10 EST)

Restored CP023 only; source SHA-256 `bca641e73f99cee2d3721aeba5a3aa60d6b5a93c1687b5f0e7ecd717c19d92a6` matches Drive. Reassembled split ROM archive; all 80 targeted ROM hashes independently matched the ledger. Clean Linux Release build, desktop disabled; 6/6 CTest passed before and after fix.

## Shared core correction

Both Mask variants previously polled `$420B` in the same CPU loop at `82:CA54–CA58`. The read dispatch sent write-only CPU registers `$4200–$420F` to cartridge fallback; normally unmapped cartridge data returned FF instead of the CPU's prior data bus value. The correction routes the full `$4200–$421F` CPU MMIO window through the existing register decoder, which returns open bus for undriven reads. System-bank mirrors only. Synthetic regression tests LDA/LSR/BCS polling, all 16 write-only/unused addresses in four bank mirrors and non-system bank mapping; fails on the old core and passes on the fix. References: https://snes.nesdev.org/wiki/DMA_registers and https://snes.nesdev.org/wiki/Open_bus. No game-specific overrides. Both Mask variants reach their Start/Options menu and gameplay on corrected core, with graphical defects. Other possible hardware timing cases remain open.

## Results

47 distinct 3600-frame runs; 169,200 emulated frames, 1,222 frame samples visually reviewed. All completed exit code 0. 32 tests used the pre-fix CP023 core, 15 the corrected core. 33 newly PASS, 14 remain UNVERIFIED; no new confirmed FAIL. Ledger **937 PASS / 2 FAIL / 47 UNVERIFIED (986)**; diagnostic 122/31/66 carried forward. No full resweep, diagnostic rerun, desktop runtime or physical device verification. Source change is narrowly scoped; historical passes were not all rerun. Temporary review images and ROMs remain outside checkpoint. No GitHub changes.

## Individual verdicts

- 138 Chou-Mahou Tairiku Wozz.sfc: PASS, frame 3240; The Magical Land of Wozz title and Continue/New Game; then file selection. (CP023 core).
- 151 College Slam Basketball (U) [!].smc: PASS, frame 1680; College Slam logo/Press Start followed by main options and team selection. (CP023 core).
- 223 Famicom Tantei Club Part II.sfc: UNVERIFIED, frame 3600; Nintendo Power introduction progressed to red landscape; no game title or interactive game milestone. (CP023 core).
- 252 Fireteam Rogue (USA) (Proto 1).sfc: PASS, frame 2640; Recognizable Fireteam Rogue title; later message/menu-like scene with visual corruption. (CP023 core).
- 262 Frank Thomas Big Hurt Baseball (USA).sfc: PASS, frame 1800; Big Hurt Baseball title ball; later game setup and exhibition options. (CP023 core).
- 349 Jungle Strike (USA).sfc: UNVERIFIED, frame 3600; Jungle Strike title animation with persistently clipped lower logo/helicopter; credits only, no menu. (CP023 core).
- 494 NBA Jam - Tournament Edition (USA) (Beta).sfc: PASS, frame 1920; NBA Jam Tournament Edition title, options and player initials entry. (CP023 core).
- 495 NBA Jam - Tournament Edition (USA).sfc: PASS, frame 1920; NBA Jam Tournament Edition title, options and player initials entry. (CP023 core).
- 498 NBA Live 97 (USA).sfc: PASS, frame 2040; NBA Live 97 title, game setup and team/player select. (CP023 core).
- 499 NBA Live 98 (USA).sfc: PASS, frame 2400; NBA Live 98 title, then game setup menu. (CP023 core).
- 749 Super Bases Loaded 3 - License to Steal (USA).sfc: PASS, frame 3240; Super Bases Loaded 3 full title after initial backup-data warning. (CP023 core).
- 830 Syndicate (USA).sfc: PASS, frame 840; Syndicate title, later main menu and world map. (CP023 core).
- 850 Terminator 2 - Judgment Day (USA).sfc: PASS, frame 1920; Terminator 2 Judgment Day title with start/options; later street scene, substantial visual faults. (CP023 core).
- 851 Terminator, The (USA).sfc: PASS, frame 2760; The Terminator title with Press Start; later dark gameplay output. (CP023 core).
- 858 Tick, The (USA).sfc: PASS, frame 2040; The Tick title, options and opening gameplay scene. (CP023 core).
- 859 Time Slip (USA).sfc: PASS, frame 1440; Time Slip title with Press Start, later gameplay HUD and character. (CP023 core).
- 884 Toys - Let the Toy Wars begin! (USA).sfc: PASS, frame 3600; Opening story and briefing lead to visible playable-style level with HUD and character; graphics issues. (CP023 core).
- 891 True Lies (USA) (Beta).sfc: PASS, frame 960; True Lies title and New Game/Password/Options, later scene/dialogue. (CP023 core).
- 908 Universal Soldier (USA) (Proto).sfc: PASS, frame 1440; Universal Soldier title, start/options/passcode menu and later gameplay. (CP023 core).
- 916 Venom - Spider-Man - Separation Anxiety (USA).sfc: PASS, frame 2520; Separation Anxiety title and one-player/two-player/passcode menu. (CP023 core).
- 932 We're Back! - A Dinosaur's Story (USA).sfc: PASS, frame 3120; Corrupted title, but Manhattan Zone 1 gameplay/HUD and toggled PAUSED overlay with input. (CP023 core).
- 934 Wheel of Fortune (USA).sfc: PASS, frame 1800; Recognizable Wheel of Fortune title followed by player-selection screen; text corruption. (CP023 core).
- 953 Wolverine - Adamantium Rage (USA) (Beta 1).sfc: PASS, frame 1080; Recognizable Wolverine Adamantium Rage title; later opening gameplay and story. (CP023 core).
- 954 Wolverine - Adamantium Rage (USA) (Beta 2).sfc: PASS, frame 1080; Recognizable Wolverine Adamantium Rage title; later opening gameplay and story. (CP023 core).
- 955 Wolverine - Adamantium Rage (USA).sfc: PASS, frame 1080; Recognizable Wolverine Adamantium Rage title; later opening gameplay and story. (CP023 core).
- 956 Wordtris (USA).sfc: UNVERIFIED, frame 3600; Publisher/legal Wordtris text persists; actual menu not observed. (CP023 core).
- 959 World Cup USA 94 (Japan) (En,Fr,De,Es,It,Nl,Pt,Sv).sfc: PASS, frame 2880; World Cup USA 94 logo with flag selection, then map/player select. (CP023 core).
- 960 World Cup USA 94 (USA) (En,Fr,De,Es,It,Nl,Pt,Sv).sfc: PASS, frame 2640; World Cup USA 94 logo with flag selection, then map/team selection. (CP023 core).
- 981 Zero the Kamikaze Squirrel (USA).sfc: PASS, frame 3360; Zero story advances to side-scrolling scene with HUD, character and moving plane; no clean title observed. (CP023 core).
- 982 Zombies Ate My Neighbors (USA).sfc: PASS, frame 2280; Recognizable Zombies Ate My Neighbors title, player selection and Level 1 scene. (CP023 core).
- 15 Aero the Acro-Bat (U) [!].smc: UNVERIFIED, frame 3600; Sunsoft then persistent Iguana logo; no title/menu. (CP023 core).
- 45 Ballz 3D (U) [!].smc: UNVERIFIED, frame 3600; Persistent cycling-color PF Magic logo, only Ballz copyright; no title/menu. (CP023 core).
- 137 Chou-Genjin 2.sfc: UNVERIFIED, frame 3600; Animated circular opening scene then static landscape; no game title/menu or confirmed gameplay. (corrected core).
- 478 Mr. Bloopy - Saves the World (USA) (Proto) (1994-06-21 Levels 000).sfc: UNVERIFIED, frame 3600; Background scenes cycle after input; no visible player/HUD or confirmed prototype milestone. (corrected core).
- 479 Mr. Bloopy - Saves the World (USA) (Proto) (1994-06-22 Levels-B).sfc: UNVERIFIED, frame 3600; Building background and black frames; no visible player/HUD or confirmed prototype milestone. (corrected core).
- 69 Best of the Best - Championship Karate (U).smc: UNVERIFIED, frame 3600; Animated martial artists/referee on black; no title/menu or gameplay HUD. (corrected core).
- 452 Michael Jordan - Chaos in the Windy City (USA).sfc: UNVERIFIED, frame 3600; Persistent basketball and stacked triangular graphic; no title/menu. (corrected core).
- 433 Mask, The (USA) (Beta).sfc: PASS, frame 1680; MDR fix: Mask title and Start/Options, then level and HUD; some corrupted cutscene/graphics. (corrected core).
- 434 Mask, The (USA).sfc: PASS, frame 1680; MDR fix: Mask title and Start/Options, then level and HUD; some corrupted cutscene/graphics. (corrected core).
- 536 Olympic Summer Games (USA).sfc: PASS, frame 2520; Olympic Summer Games title, main menu and event selection. (corrected core).
- 542 Out of this World (USA) (Beta).sfc: PASS, frame 2520; Out of This World title and Start/Continue; later dark gameplay/pause screen. (corrected core).
- 585 Porky Pig's Haunted Holiday (USA).sfc: PASS, frame 2520; Porky Pig Haunted Holiday recognizable title, followed by story and opening gameplay scene. (corrected core).
- 676 SimEarth - The Living Planet (USA).sfc: UNVERIFIED, frame 3600; License text then black throughout; no title or menu. (corrected core).
- 688 SOS (USA).sfc: UNVERIFIED, frame 3600; Opening credits, ship and character ID, sailing narrative; no interactive milestone. (corrected core).
- 715 Star Fox - Super Weekend (USA).sfc: UNVERIFIED, frame 3600; Mostly black then pink/blue screen with HUD fragments; no recognizable title/menu. (corrected core).
- 980 Ys III - Wanderers from Ys (USA).sfc: UNVERIFIED, frame 3600; Ys intro and narrative dialogue; no confirmed title/menu or responsive gameplay. (corrected core).
- 295 Havoc (USA) (Beta).sfc: PASS, frame 600; HAVOC title on mountain backdrop, then inventory/selection menu and scene/HUD. (corrected core).
