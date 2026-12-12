# CP019 — WAI interrupt admission and compatibility retests (2026-12-10)

Restored CP018 only; SHA-256 `7ac56c2eb0e30334928bfb5028822bbc5133b5c116b93b28a53ccf22a44db61e` matched its manifest. Native Linux Release core build, desktop disabled; all 6 CTest regressions passed. Reassembled supplied six-part ROMset, and verified each of the 20 tested games and nine diagnostic ROMs against their exact ledger hashes. No ROM or firmware redistributed.

## Actual hardware accuracy change

Before the fix, Mystic Quest USA stopped at frame 44 (PPU frame counter 43), PC $00:8254, after $00:B865 WAI, $00:B866 REP, an IRQ transfer to $00:B86C, a mis-width immediate load and BRK followed by STP. In CP018, asynchronous IRQ/NMI assertion cleared waiting_ before the scheduler's latched poll necessarily admitted the interrupt. A late edge could allow a subsequent opcode to run before vectoring. CPU65816::step now releases WAI and services eligible pending interrupts before fetching the next opcode; a masked IRQ releases WAI without vectoring; NMI takes priority. Normal non-WAI instruction polling is unchanged. Added synthetic regressions for idle, late IRQ/NMI, stacked return PC and RTI, masked wake and priority. The new test failed against the CP018 CPU object and passed against CP019. No game-specific patch or fake interrupt. Save-state layout unchanged, but pending WAI state behavior differs; subcycle timing, brief IRQ pulses, and legacy mid-wait save-state replay are not independently verified. The shared CPU is also used by SA-1; no exhaustive SA-1 regression sweep.

## Game results

20 completed 1800-frame retests using ordinary Start/A/B input, full rendering, fresh save directories, exact hashes; 14 PASS, 6 UNVERIFIED, no stopped CPU in sampled frames. Three Mystic Quest variants now reach title/name entry and gameplay. Visible in-game graphical defects remain. The other 11 newly passing games were queued retests; their improvement cannot be attributed solely to the CPU fix without equivalent before/after tests. No new screenshots stored. All remaining verdicts carried forward, not a complete post-change sweep.

- Final Fantasy - Mystic Quest (USA) (Rev 1).sfc: PASS, frame 480; Title at frame 480; name entry thereafter, gameplay and dialogue by frame 1800; graphical defects in map, no CPU stop.
- Final Fantasy - Mystic Quest (USA).sfc: PASS, frame 480; Title at frame 480; name entry thereafter, gameplay and dialogue by frame 1800; graphical defects in map, no CPU stop.
- Final Fantasy USA - Mystic Quest (Japan).sfc: PASS, frame 480; Japanese name-entry menu at frame 480; subsequent map and dialogue, graphical defects; no CPU stop.
- Fireteam Rogue (USA) (Proto 1).sfc: UNVERIFIED, frame 1800; Narrative intro and publisher credit; extremely dark ambiguous character scene at 1800, no verified title/menu.
- First Samurai (USA).sfc: PASS, frame 1560; Options screen shows BGM, key type and button assignments, subsequent samurai cutscene.
- Flashback - The Quest for Identity (USA) (En,Fr,De).sfc: PASS, frame 1080; Flashback title and Start/Password/Options/Demo menu, later jungle gameplay.
- Flintstones, The (USA) (Beta).sfc: PASS, frame 480; Flintstones title with Start, Options, Passwords and Hiscore; later platform gameplay.
- Frank Thomas Big Hurt Baseball (USA).sfc: UNVERIFIED, frame 1800; Legal text, animated Big Hurt logo and partially faded player logo; no clear title/menu.
- Full Throttle - All-American Racing (USA) (Beta).sfc: PASS, frame 1680; Full Throttle Racing title, main menu with one/two players, controls and race.
- Gods (USA).sfc: PASS, frame 1320; Gods title, The City level card and gameplay by 1800.
- Hagane - The Final Conflict (USA).sfc: UNVERIFIED, frame 1800; Nearly black throughout; CPU active around C0:D250-D258.
- HardBall III (USA).sfc: UNVERIFIED, frame 1800; Legal screen then black, no menu or gameplay identified.
- Havoc (USA) (Beta).sfc: UNVERIFIED, frame 1800; Static tent and character scene with HUD; no verified menu or responsive gameplay.
- Home Alone (USA).sfc: PASS, frame 840; Home Alone title/options menu and house dialogue; black later, gameplay not verified.
- Home Improvement - Power Tool Pursuit! (USA).sfc: PASS, frame 1560; Set 1-1 Ready stage screen, subsequent active gameplay and pause menu.
- Itchy & Scratchy Game, The (USA).sfc: PASS, frame 1560; Itchy & Scratchy title with Start Game and Options Menu.
- J.R.R. Tolkien's The Lord of the Rings - Volume 1 (USA).sfc: PASS, frame 1800; Lord of the Rings Volume One title and Start/Continue/Options.
- Jeff's Shoot'Em Up (USA) (Proto).sfc: UNVERIFIED, frame 1800; Corrupted patterns and graphics throughout, no verified title.
- Jim Lee's WildC.A.T.S - Covert-Action-Teams (USA).sfc: PASS, frame 1560; Fight/Options/Password menu with dark logo, recognizable team cutscene at 1800.
- Jissen Bass Fishing Hisshouhou in USA (Japan).sfc: PASS, frame 1560; Title with Push Start then Mode Select Tournament/Practice/Name Entry/System.

Game ledger: **815 PASS / 2 FAIL / 169 UNVERIFIED (986)**. 96 extended retests queued; 73 previously retested but unresolved. Existing FAIL cases F1 ROC II and NFL Quarterback Club beta carried forward; not rerun in CP019. ST010 integration/verified firmware and the controller startup error remain outstanding.

## Targeted diagnostic checks

Nine exact-hash diagnostic entries (012, 013, 015, 135, 155, 004, 005, 131, 132) rerun with prior frame budgets and no input. Six retained their explicit blue PASS terminal result, three retained their explicit red FAIL result. Other entries carried forward, including duplicate files not independently rerun. Diagnostic ledger unchanged: 122 PASS / 31 FAIL / 66 UNVERIFIED. No full diagnostic resweep, physical hardware validation or full desktop build/test in this pass. No GitHub changes.
