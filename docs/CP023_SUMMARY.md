# CP023 — differentiated long-intro retests (2026-12-10)

Restored CP022 only; SHA-256 810230477f7df493c05400b88fc6b0d4b2daa1008d7f3ad6791833371c40a74d matches previous Drive metadata. Reassembled six-part game archive; tested members matched their ledger SHA-256. Clean Linux Release core build, desktop launcher disabled; 6/6 CTest passed. No emulator core/frontend changes.

Completed 24 targeted 3600-frame runs (86,400 frames, 624 visually sampled frames; all return codes zero). Idle 2400 frames, then separated 8-frame Start and A presses at 300-frame intervals; fresh per-ROM saves. 22 PASS, 2 UNVERIFIED. No confirmed new failures. Title screen or equivalent is the criterion; graphical artifacts are explicitly noted. No game captures, ROMs, firmware, saves or build binaries packaged.

Game ledger: **904 PASS / 2 FAIL / 80 UNVERIFIED (986)**. Diagnostics unchanged 122/31/66. No full gameplay, full resweep, desktop launcher runtime, or physical SNES verification. Remaining unresolved games need additional differentiated retests or core debugging; no GitHub changes.

## Individual verdicts

- 239 Final Fantasy III (USA) (Beta).sfc: PASS, frame 2280; Recognizable Final Fantasy III title and copyright, followed by War of the Magi narrative; some dark rendering.
- 382 Lagoon (USA).sfc: PASS, frame 2760; Recognizable Lagoon title over canyon landscape, then Nasir story dialogue; some intro rendering artifacts.
- 658 Secret of Mana (USA).sfc: PASS, frame 720; Recognizable Secret of Mana title with copyright and credits, later menu/name entry with substantial text and background corruption.
- 688 SOS (USA).sfc: UNVERIFIED, frame 3600; Opening credits, ship cinematic, character ID and sailing narration; no title or confirmed interactive milestone.
- 716 Star Trek - Deep Space Nine - Crossroads of Time (USA) (Beta).sfc: PASS, frame 1200; Deep Space Nine Crossroads of Time title and Start Game/Options/Password menu.
- 717 Star Trek - Deep Space Nine - Crossroads of Time (USA).sfc: PASS, frame 840; Deep Space Nine Crossroads of Time title and Start Game menu, later station scenes and HUD.
- 719 Star Trek - The Next Generation - Future's Past (USA).sfc: PASS, frame 2520; Star Trek The Next Generation title with Press Start, later Enterprise bridge; text corruption in captain's log.
- 720 Stargate (USA) (Beta).sfc: PASS, frame 1560; Stargate title and Start Game/Difficulty/Password menu; later desert gameplay scene.
- 721 Stargate (USA).sfc: PASS, frame 1560; Stargate title and Start Game/Difficulty/Password menu; later desert gameplay scene.
- 825 Super Widget (USA).sfc: PASS, frame 1200; Super Widget title with Press Button, later Start/Continue selection and story scenes.
- 871 Todd McFarlane's Spawn - The Video Game (USA).sfc: PASS, frame 1440; Spawn title and Start Game/Password/Options menu, later character and HUD gameplay scene.
- 974 Xardion (USA).sfc: PASS, frame 2880; Xardion title with New Game/Continue; later game scene with some graphic defects.
- 980 Ys III - Wanderers from Ys (USA).sfc: UNVERIFIED, frame 3600; Small Ys III letters during scrolling town intro, then narrative dialog in bordered game view; no full title or confirmed controllable gameplay.
- 704 Spider-Man (USA).sfc: PASS, frame 2640; Spider-Man title and Start/Options, later character and HUD in indoor gameplay scene.
- 623 Ren & Stimpy Show, The - Time Warp (USA).sfc: PASS, frame 2640; Recognizable Time Warp subtitle after Ren and Stimpy title, followed by story and game scene with HUD.
- 625 Revolution X (USA).sfc: PASS, frame 2040; Revolution X title and Start/Options; later dark opening game display with HUD.
- 931 WCW Super Brawl Wrestling (USA).sfc: PASS, frame 1920; WCW SuperBrawl title and player/password/options menu; later wrestler selection and ring scene.
- 763 Super Caesars Palace (USA).sfc: PASS, frame 2880; Caesars Palace opening sign then interactive cashier menu with enter password/new account/cancel.
- 762 Super Caesars Palace (USA) (Beta).sfc: PASS, frame 2880; Caesars Palace opening sign then interactive cashier menu with enter password/new account/cancel.
- 773 Super Godzilla (USA).sfc: PASS, frame 1560; Super Godzilla title and Game Start/Option, then mission map and briefing.
- 831 T2 - The Arcade Game (USA).sfc: PASS, frame 840; Recognizable T2 The Arcade Game title, later opening HUD and pause screen; substantial corruption in high-score screen.
- 173 Demolition Man (U).smc: PASS, frame 1560; Recognizable Demolition Man title, later character story and helicopter/rope gameplay scene with HUD; dark rendering.
- 883 Toy Story (USA).sfc: PASS, frame 2880; Toy Story title with Press Start followed by Start/Options/Help menu and story dialog.
- 924 Warlock (USA) (Beta 1).sfc: PASS, frame 1080; Recognizable Warlock title with Begin/Preparations menu, followed by story sequence.
