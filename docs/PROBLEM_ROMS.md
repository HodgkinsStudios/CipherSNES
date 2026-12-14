# CipherSNES — Unresolved game ROMs

**v0.3.2 local development · CP046 carried-forward CP034 verdicts: 3 FAIL, 18 UNVERIFIED.** These are exact archive entries, not claims of bad dumps. Wait patterns are observations, not established causes. See [current register](COMPATIBILITY_CURRENT.md) for hashes and evidence provenance.

## FAIL

| ID | ROM filename | Latest observed issue or blocker |
|---:|---|---|
| 221 | F1 ROC II - Race of Champions (U).smc | Genuine authorized ST010 firmware needed; experimental integration exists. |
| 591 | PowerFest 94 - Ken Griffey Jr. Presents Major League Baseball (USA).sfc | Natural Kart/baseball transition not verified in assembled event board. |
| 975 | XBAND (USA).sfc | Modem reset/self-test and remaining cartridge hardware incomplete. |

## UNVERIFIED

| ID | ROM filename | Latest observed issue or blocker |
|---:|---|---|
| 15 | Aero the Acro-Bat (U) [!].smc | Publisher logo; CPU waits for WRAM flag $0104. |
| 27 | American Tail, An - Fievel Goes West (U).smc | Black output; repeated BRK/RTI sequence observed. |
| 45 | Ballz 3D (U) [!].smc | PF Magic logo persists after HiROM DSP correction. |
| 137 | Chou-Genjin 2.sfc | Animated landscape then black/white transition. |
| 152 | Combatribes, The (U).smc | Black output; direct-page counter polling. |
| 181 | Dirt Trax FX (U) [!].smc | Super FX startup; black output. |
| 288 | Hagane - The Final Conflict (USA).sfc | Dark intro/HUD fragments; no confirmed milestone. |
| 329 | Jeff's Shoot'Em Up (USA) (Proto).sfc | Iguana logo/starfield; WRAM flag $0106 wait. |
| 452 | Michael Jordan - Chaos in the Windy City (USA).sfc | EA logo; audio-driver acknowledgement wait. |
| 478 | Mr. Bloopy - Saves the World (USA) (Proto) (1994-06-21 Levels 000).sfc | Static building/background; prototype progression unclear. |
| 479 | Mr. Bloopy - Saves the World (USA) (Proto) (1994-06-22 Levels-B).sfc | Static building/background; prototype progression unclear. |
| 676 | SimEarth - The Living Planet (USA).sfc | FCI logo then black; audio-port echo wait. |
| 715 | Star Fox - Super Weekend (USA).sfc | Super FX startup; no recognizable title. |
| 756 | Super Bomberman 2 (USA).sfc | Animated intro followed by static scene. |
| 769 | Super Game Boy (Japan, USA) (Beta).sfc | SGB border; integrated GB/ICD and attached GB game required. |
| 770 | Super Game Boy (Japan, USA) (Rev 1).sfc | SGB border; integrated GB/ICD and attached GB game required. |
| 774 | Super High Impact (USA) (Beta).sfc | Black output; waits for IPL AA while uploaded SPC driver runs. |
| 929 | Wayne Gretzky and the NHLPA All-Stars (USA).sfc | Time Warner logo then black; CPU WRAM loop. |

Two conditional PowerFest passes (#592 and #593) require the four-chip manifest. Firearm prototype (#248) and standalone PowerFest Kart (#594) have title-screen PASS with later rendering defects. Do not infer full-game playability.

CP038 paired short execution probes do not establish any new milestones; see [CP038 summary](CP038_SUMMARY.md).

CP039: all 24 loadable short game pairs matched; no new title milestone. ST010 still rejects without firmware. See [CP039 summary](CP039_SUMMARY.md).
