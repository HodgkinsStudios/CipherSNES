# Experimental XBAND board — CP029

Explicit opt-in experimental cartridge capability; header recognition requires a credible standard 1 MiB HiROM type 02 header, valid checksum/complement pair, extended maker format and the published `XBND` game code. No name/hash-specific CPU patch. Original ROM bytes untouched. No external telephone or network connection is attempted.

## Implemented

- BIOS at $D0-$DF:0000-FFFF and bank $00/$80 upper reset window; provisional $50-$5F mirror. Dedicated 64 KiB battery SRAM at $E0-$FF with provisional $60-$7D mirror, except reserved board I/O. Normal HiROM SRAM mapping does not apply. SRAM save file persists through reset and reload.
- Word-aligned RC2324DPL host register interface $FB:C180-C1BE; odd addresses undriven, actual CPU open bus retained for unknown I/O. Reserved ASIC aperture treated as undriven except disconnected card/serial GPIO ports. No inserted cartridge synthesized.
- Timed X/Y RAM and X I/O access transactions, direction/data and ACC bit handshake, backing storage, NEWC configuration completion, separate modem soft reset, no fake remote line or RX bytes. Access service interval of 2240 master cycles is an approximation. Control/status masks and disconnected GPIO defaults are provisional, not measured.
- Board state save/load intentionally rejected while device state incomplete. Rewind remains unsupported. No DSP firmware execution, coefficient ROM, true modem modulation, TX drain, external IRQ routing, FRED register completeness, card interface or passthrough emulation.

## Reproduction and evidence

In the private development checkpoint, read-only `tools/cp029_xband_trace.cpp` records actual bus accesses (build against CipherSNESCore); `tools/cp024_blocker_probe.cpp` records CPU/SPC. The private `docs/cp029_verification` includes trace logs, regression results and final sampled-output hash. Inherited STOP at D0:3AD9 (frame 101) eliminated after dedicated decode. Intermediate poll of FBC1BA cleared naturally after implementing real RAM access: final reads at master cycles 94491372 (8A), 94492630 (0A). BIOS writes software reset at FBC188, then repeatedly reads FBC1B2 (register 19h) at D5:40F6; it expects 46h. Related Rockwell modem literature describes POST and device revision bytes following reset, but exact RC2324DPL revision/checksum/self-test output and timing are not established. Do not supply 46h or arbitrary register data merely to pass startup. Final 1800 frames execute without STOP; all eleven sampled frames are black. Menu not reached, FAIL unchanged. The synthetic CTest establishes internal model invariants only, not real hardware equivalence.

References for board decoding and register fields: SNEStek / fullsnes (https://problemkaputt.de/fullsnes.htm and https://patrickjohnston.org/ASM/ROM%20data/snestek.htm), XBAND hardware reverse-engineering notes; related Rockwell RFX144V24/RFX96V24 designer guide section 3.2.10 (related part, not confirmation of exact RC2324DPL POST). No external emulator implementation imported. Exact mirrors, board ASIC and reset data remain research targets.
