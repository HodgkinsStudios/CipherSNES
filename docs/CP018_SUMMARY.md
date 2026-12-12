# CP018 — extended compatibility retests (2026-12-10)

Restored CP017 only; full source SHA-256 d6938ee56bc71b969250c6bb8cc0defe31cf9019537cabac9cf62bca667318b9 independently matched its manifest. Reassembled all six ROM archive volumes and verified 986 raw ROM hashes. Release core build with desktop disabled, 6/6 CTest regressions passed.

Ran 18 of the 131 queued extended game retests (1800 frames, ordinary varied Start/A/B inputs, full rendering, fresh save directories), plus both known FAIL entries. 6 newly PASS, 12 remain UNVERIFIED; both FAIL reproduced. 19 completed full frame budget, one rejected at load. Visual samples reviewed in memory, no game screenshot files written. Game ledger now 801 PASS / 2 FAIL / 183 UNVERIFIED; diagnostics carried forward at 122/31/66. 113 queued games remain, 70 previously extended-retested but still unresolved.

## Newly passing
- Chester Cheetah - Wild Wild Quest (U) (59734).smc — frame 1680: Recognizable Chester Cheetah Wild Wild Quest title with Game Start and Option.
- Cybernator (U).smc — frame 1680: Cybernator title and Game Start/Option menu.
- Death and Return of Superman, The (U).smc — frame 840: The Death and Return of Superman title, Start Game and Options; level 1 card later.
- Donkey Kong Country 3 - Dixie Kong's Double Trouble (U) [!].smc — frame 1560: Donkey Kong Country 3 Select Game and Enter Name file menus.
- Equinox (U).smc — frame 960: Equinox stone title and copyright screen, subsequently isometric map and character.
- ESPN Sunday Night NFL (U).smc — frame 1560: Recognizable ESPN Sunday Night NFL title with team helmets.

## Priority accuracy findings
- F1 ROC II: loader rejects ST010-family processor, exit 3; proper processor support remains necessary.
- NFL Quarterback Club beta: standard controller error remains visible through frame 1800.
- Final Fantasy Mystic Quest USA Rev 1, USA original, Japan: all black; all report CPU stopped at 00:8254 across samples. Shared CPU/boot investigation warranted; no root cause established.
- Dirt Trax FX and Combatribes: black samples; Firearm prototype: corrupted/static patterns. No verdict upgrade.
- No core/frontend changes, no diagnostic ROM reruns, no GitHub operations. No physical device testing or full gameplay verification. Frozen and released v0.2 records unchanged.
