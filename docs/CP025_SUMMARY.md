# CP025 — remaining ROM triage (2026-12-10 EST)

Continued directly from verified CP024; SHA-256 `01db2007b09c9f0381a8db57bf6315e320ec2924bb31a1fe8aa0ac93b7cb55a4`. No new core changes. CP024 open-bus fix and its regression preserved. 6/6 CTest passed again.

## Results

33 remaining queued ROMs completed 3600-frame runs on CP024 corrected core, 118,800 emulated frames and 858 frame samples visually reviewed. All runner exit codes 0; those are not game verdicts. 15 newly PASS, 7 confirmed FAIL, 11 remain UNVERIFIED. Seven failures corroborated by separate 600-frame instruction traces (XBAND trace stopped early due to CPU STOP). They are failures in the current tested configuration, not proof of invalid or damaged dumps. Combined CP024/025: all 80 original targets tested, 48 new passes, seven new confirmed failures, 25 still unverified. Ledger **952 PASS / 9 FAIL / 25 UNVERIFIED (986)**. No full post-fix resweep; 32 CP024 runs used pre-fix CP023 core, carried forward. Diagnostic 122/31/66 unchanged. Some title/menu passes have graphical defects; accessory menu passes do not certify attached hardware functionality. No physical hardware verification. Temporary ROMs/captures/saves/builds excluded. No GitHub changes.

## Individual verdicts

- 27 American Tail, An - Fievel Goes West (U).smc: UNVERIFIED, frame 3600; Black output throughout; CPU addresses vary; no conclusive startup failure. (CP024 corrected core).
- 38 Ashita no Joe.sfc: PASS, frame 2520; Recognizable Tomorrow’s Joe title and 1P/2P/options menu; subsequent boxing graphics corrupted. (CP024 corrected core).
- 51 Bass Masters Classic - Pro Edition (U) [!].smc: PASS, frame 960; Bass Masters Classic Pro Edition title and subsequent tournament rules. (CP024 corrected core).
- 54 Batman - Revenge of the Joker (U).smc: FAIL, frame 3600; Black output; separate trace confirms CPU at 00:8021/8024 waiting for audio port 0 to echo 01, while SPC IPL remains at FFCF/FFD2 waiting for CC with output AA. Same CPU loop through 3600. Current startup handshake fails. (CP024 corrected core).
- 152 Combatribes, The (U).smc: UNVERIFIED, frame 3600; Black output; CPU polling direct-page counter at 82D2/82D4, but changing trace values prevent firm failure conclusion. (CP024 corrected core).
- 181 Dirt Trax FX (U) [!].smc: UNVERIFIED, frame 3600; Black output; Super FX activity continues; CPU eventually polls at 7F:0778/077A, hardware timing remains unverified. (CP024 corrected core).
- 248 Firearm (USA) (Proto).sfc: UNVERIFIED, frame 3600; Severe mosaic/static graphics; no recognizable title or confirmed interactive milestone. (CP024 corrected core).
- 288 Hagane - The Final Conflict (USA).sfc: UNVERIFIED, frame 3600; Intro and HUD fragments, dark character scene; no confirmed title or responsive gameplay. (CP024 corrected core).
- 291 HardBall III (USA).sfc: PASS, frame 1200; HardBall III title, game setup and field/pitching. (CP024 corrected core).
- 329 Jeff's Shoot'Em Up (USA) (Proto).sfc: UNVERIFIED, frame 3600; Iguana logo then corrupted graphics; no confirmed prototype milestone. (CP024 corrected core).
- 481 Mr. Do! (USA).sfc: PASS, frame 720; Mr. Do! title and Press Start; later gameplay fragments. (CP024 corrected core).
- 530 No Escape (USA).sfc: PASS, frame 1800; No Escape title; subsequent jungle gameplay/HUD and pause overlay. (CP024 corrected core).
- 591 PowerFest 94 - Ken Griffey Jr. Presents Major League Baseball (USA).sfc: FAIL, frame 3600; Black output; separate trace shows only RTI at 00:F44C in all sampled CPU instructions at frames 360–600, persists through frame 3600. Startup execution trapped in current mapping. (CP024 corrected core).
- 592 PowerFest 94 - Scoring (USA).sfc: FAIL, frame 3600; Black output; trace confirms repeated zero writes to 30:6000 indexed by X=04FE, readback FFFF and repeat branch at 00:81F8–8203; no startup progress. Current mapping fails memory test. (CP024 corrected core).
- 593 PowerFest 94 - Super Mario Bros. - The Lost Levels (USA).sfc: FAIL, frame 3600; Black output; trace alternates TSB and BRK at 00:0000/0002 from frame 240 onward, with same trap through 3600. Current startup execution fails. (CP024 corrected core).
- 666 Shien's Revenge (USA) (Beta).sfc: PASS, frame 2760; Shien’s Revenge title, Start/Training/Options/Password menu and subsequent gameplay. (CP024 corrected core).
- 667 Shien's Revenge (USA).sfc: PASS, frame 2760; Shien’s Revenge title, Start/Training/Options/Password menu and subsequent gameplay. (CP024 corrected core).
- 678 Skuljagger - Revolt of the Westicans (USA) (Beta).sfc: FAIL, frame 3600; Black output; trace alternates opcode FF at 00:FFFF and BRK at 00:0003, from frame 120 through final test. Current startup execution trapped; ROM validity not established. (CP024 corrected core).
- 740 Super 8 (USA) (Unl).sfc: PASS, frame 600; Tri-Star cartridge selection menu; accessory boot menu only, no attached NES cartridge test. (CP024 corrected core).
- 748 Super Bases Loaded 2 (USA).sfc: FAIL, frame 3600; Black output; trace confirms audio SPC stopped at 0003 while CPU waits at 82:F520/F523 for a port echo, persistent through frame 3600. Startup deadlock in current configuration. (CP024 corrected core).
- 756 Super Bomberman 2 (USA).sfc: UNVERIFIED, frame 3600; Animated ships/characters then static intro; no confirmed title or gameplay. (CP024 corrected core).
- 767 Super Double Dragon (USA).sfc: PASS, frame 1080; Super Double Dragon title, mode selection and gameplay. (CP024 corrected core).
- 769 Super Game Boy (Japan, USA) (Beta).sfc: UNVERIFIED, frame 3600; Super Game Boy border with blank inner display; no attached GB cartridge or integrated GB hardware test. (CP024 corrected core).
- 770 Super Game Boy (Japan, USA) (Rev 1).sfc: UNVERIFIED, frame 3600; Super Game Boy border with blank inner display; no attached GB cartridge or integrated GB hardware test. (CP024 corrected core).
- 774 Super High Impact (USA) (Beta).sfc: UNVERIFIED, frame 3600; Black output throughout, no confirming trace for root cause. (CP024 corrected core).
- 885 Tri-Star (USA) (Unl).sfc: PASS, frame 600; Tri-Star cartridge selection menu; no attached NES cartridge test. (CP024 corrected core).
- 886 Troddlers (USA).sfc: PASS, frame 1080; Troddlers solo mode menu; later mission selection and gameplay. (CP024 corrected core).
- 904 Ultimate Mortal Kombat 3 (USA).sfc: PASS, frame 2520; Ultimate Mortal Kombat 3 Start/Options menu, character selection and difficulty selection. (CP024 corrected core).
- 910 Urban Strike (USA).sfc: PASS, frame 1080; Urban Strike recognizable title, later options menu with significant graphical faults. (CP024 corrected core).
- 920 Vortex (USA) (En,Es).sfc: PASS, frame 3120; Vortex title, later cockpit-style scene; Super FX graphical faults remain. (CP024 corrected core).
- 929 Wayne Gretzky and the NHLPA All-Stars (USA).sfc: UNVERIFIED, frame 3600; Time Warner publisher screen followed by black; no confirmed title or causal trace. (CP024 corrected core).
- 973 X-Men - Mutant Apocalypse (USA).sfc: PASS, frame 2640; X-Men Mutant Apocalypse title, mission menu, briefing and character selection. (CP024 corrected core).
- 975 XBAND (USA).sfc: FAIL, frame 3600; Black output; separate trace confirms CPU STOP at D0:3AD9 from frame 101; all subsequent samples remain stopped. Current standalone configuration fails boot; modem hardware not tested. (CP024 corrected core).

## Next investigations

Audio IPL handshake and SPC startup, PowerFest cartridge mapping, XBAND hardware, Super Game Boy integrated subsystem, graphical faults, remaining black-screen and intro-only cases. Preserve all regressions and evidence.
