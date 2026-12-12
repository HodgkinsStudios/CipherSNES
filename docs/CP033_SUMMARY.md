# CP033 — idle boot retests and HiROM DSP-1 address decoding (2026-12-11 EST)

Parent strictly CP032, archive 8,952,364 bytes SHA-256 `c5ac83b001786fb5e9fa1fb23886cd5f3603ae14f7e8fb8c5f2c89d53aec482f`; recovery copy verified against CP032 manifest, ZIP tested before clean extraction. Live Drive metadata matches size and hash. Native Linux Release build and inherited 10/10 CTests. Six-part archive reconstructed, 20 unverified ROMs and 4 control/reference ROM files SHA-256 verified (23 initial targets/controls plus Mario Kart); only Mario Kart used as additional passing control in final visual run. No GitHub operation.

All 20 inherited UNVERIFIED entries completed 3600-frame no-input boot tests on CP032 baseline. Samples every 240 frames visually reviewed; final-core targeted tests are listed separately below. No timeout-only failure. CP033 corrects generic mode-21 DSP-1 host decoding: DR at $00–1F/$80–9F:6000–6FFF, SR at $00–1F/$80–9F:7000–7FFF. Normal ROM and $20–3F/$A0–BF SRAM windows no longer intercepted. Status no longer consumes DR bytes or changes command state. Documentation: https://patrickjohnston.org/ASM/ROM%20data/snestek.htm and https://sources.debian.org/src/libretro-snes9x/1.53%2Bgit20160522-1/memmap.cpp . Existing synchronous HLE status and math approximations remain; no new fake command responses, no LLE firmware, no changes to other DSP board modes. Expanded synthetic regression fails inherited core and passes final core. All 10 CTests pass, native desktop builds; actual UI not manually tested.

## Baseline idle observations (CP032 core)
- #15: Sunsoft and persistent Iguana publisher logo; final sampled PC 84:A3A9 (wait for nonzero RAM flag $0104).
- #27: Black display at all sampled frames; CPU at 00:81DB.
- #45: Accolade logo then cycling PF Magic logo; no title/menu.
- #69: Recognizable Best of the Best Championship Karate title screen at frame 240, retained through frame 3600.
- #137: Circular animated intro landscape followed by black/white transition, no recognized title/menu.
- #152: Black sampled frames; CPU at 00:82D4 (compare direct-page counter).
- #181: Black sampled frames; Super FX title.
- #248: Recognizable Firearm title artwork at frame 240; subsequent mosaic/corrupt graphics; gameplay not verified.
- #288: Dark intro/cutscene with character and HUD-like fragments at 1440; no confirmed title/menu or responsive gameplay.
- #329: Persistent Iguana logo and starfield; no title/menu; CPU at 03:E02A/E02D (RAM flag $0106 poll).
- #452: Persistent EA basketball/triangles logo; no title/menu; CPU at C2:C8CF in audio-port comparison loop.
- #478: Static building background; no recognized title/menu.
- #479: Static building background; no recognized title/menu.
- #676: FCI logo/legal text then black; CPU at 00:B0A5/B0A8 in audio-port comparison loop.
- #715: Nearly black throughout; no title/menu; Super FX title.
- #756: Animated space/ship intro then static characters against sky; no recognized title/menu.
- #769: Super Game Boy border, empty center; no Game Boy cartridge attached, integrated GB/ICD hardware absent.
- #770: Super Game Boy border, empty center; no Game Boy cartridge attached, integrated GB/ICD hardware absent.
- #774: Black sampled frames; CPU at 96:8BB0/8BB3/8BB5 waiting for APU boot signature.
- #929: Time Warner logo then black; no recognized title/menu.

## Final CP033 visual confirmations
- #45: 1800 frames completed. UNVERIFIED. PF Magic logo persists after HiROM DSP decoder fix; no title/menu.
- #69: 1800 frames completed. PASS. Recognizable full Best of the Best Championship Karate title at frame 240, with animated fighter and copyright; no gameplay claim.
- #248: 600 frames completed. PASS. Recognizable Firearm prototype title artwork at frame 240 and 480; later corruption observed in baseline; no gameplay claim.
- #780: 1800 frames completed. PASS. Recognizable Super Mario Kart title at frame 240, animated title through completed idle run; passing control retained; no gameplay claim.

Game ledger: **965 PASS / 3 FAIL / 18 UNVERIFIED of 986 (97.87%)**. Newly promoted #69 Best of the Best and #248 Firearm prototype; the latter has known severe later graphics corruption. PASS is title/menu only. Two assembled PowerFest passes remain conditional. Diagnostic ledger unchanged 122 PASS / 31 FAIL / 66 UNVERIFIED. Remaining confirmed fails #221 ST010 firmware, #591 natural PowerFest tournament transition, #975 XBAND modem self-test. No new work on those three this pass per requested unverified focus. SGB BIOS variants still UNVERIFIED; need real GB subsystem, ICD bridge and attached GB ROM; do not claim border alone constitutes a working SGB. Further focus: APU IPL handshake and audio-port synchronization (SimEarth, Michael Jordan, Super High Impact); NMI/WRAM polling (Aero, Jeff); Super FX and graphics startup cases. These are leads, not confirmed root causes. Full post-fix game and diagnostic sweep outstanding. All frozen historical reports and inherited diagnostic evidence retained; current README/changelog/ledgers/checkpoint rules updated. No new commercial ROM, firmware, save, screenshots, executables or build trees in archive; only text logs.
