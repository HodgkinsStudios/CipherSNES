# Experimental PowerFest '94 four-chip board (CP027)

The individual chip dumps are not independent standard cartridges. Extract all four raw files into one local directory and create a plain text file ending in `.pf94` containing exactly these five lines, adjusting filenames to match the raw dumps:

```text
CIPHERSNES_POWERFEST94_V1
PowerFest 94 - Scoring (USA).sfc
PowerFest 94 - Super Mario Bros. - The Lost Levels (USA).sfc
PowerFest 94 - Super Mario Kart (USA).sfc
PowerFest 94 - Ken Griffey Jr. Presents Major League Baseball (USA).sfc
```

Open the manifest in the default Linux desktop frontend. Paths may be relative to the manifest; chip order is mandatory. No copier headers, ZIPs or extra lines. Exact sizes in order: 262144, 524288, 524288, 1048576 bytes. See the CP027 hash ledger for the verified dump identities. No ROM bytes are included here.

The experimental board models shared 8 KiB RAM, chip selection, a competition countdown (six-minute default, programmable API 3–18 minutes), menu and program mapping and DSP-1 port selection using the existing HLE DSP implementation. Board RAM is volatile; reset retains board RAM and returns to scoring ROM. At CP027, state serialization was unsupported; CP030 adds v25 persistent and transient snapshots (see below). Desktop rewind/TAS remains unverified in event mode. Standalone loads do not automatically assemble the cartridge. Only the main desktop's manifest picker and public core path have been updated/tested; no physical desktop session was performed.

The scoring title and Lost Levels World 1-1 were visually observed with normal controller input; natural transitions into Mario Kart and baseball, exact electrical/timing behavior and real hardware comparison remain unverified. The synthetic test checks bank selection, mirroring, RAM, timer expiry, DSP multiply/status, manifest errors and initial state rejection (superseded by CP030 state support). The DSP is not firmware-level/cycle accurate. This is not a complete tournament implementation.

Hardware references: higan SNES cartridge documentation and MAME SNES cartridge event board implementation (public hardware behavior, not imported source): https://github.com/mamedev/mame/blob/master/src/devices/bus/snes/rom.cpp . Exact original board timing still requires verification.

## CP028 extended verification

Original manifest run completed 3600 frames (CP027 baseline). Text-only CP028 intermediate run completed 24000 frames with ordinary controller inputs: chip 1 selected at 643; timer expiry frame 22277; natural scoring chip return frame 22278. No forced switch, and no Kart or baseball transition. At CP028, full tournament, interrupts/electrical timing, save states and physical board comparison remained outstanding; CP030 implements state support below. See `cp028_verification/pf_long.log` in the private checkpoint. The later CP028 SRAM fallback is not applicable to the explicit PowerFest board.

## CP030 state support (supersedes CP027 state limitation)

Experimental assembled event-board persistent and transient state support is now implemented in a dedicated v25 format. Ordinary cartridges still write v24; v18–24 ordinary state readers are unchanged. The four-chip identity covers concatenated chip contents using the existing FNV identity and size, with CRC protection for persistent states; it is not a cryptographic authentication mechanism. The board section saves configured minutes, selected chip, exact remaining master clocks, timeout status and all 8 KiB shared RAM; existing serialization covers DSP queues, CPU/APU/PPU, bus and scheduler. Board section validated before main body and committed only after valid payload length. Public core restore has existing transient backup/rollback; low-level malformed checksummed main-body loads retain inherited nontransactional limitations. ST010/XBAND states remain intentionally rejected.

Synthetic tests verify disk and memory, transient rewind-style core snapshots, pending DSP output, deterministic replay, CRC/wrong-chip rejection and timer expiry restoration. Actual manifest CP030 natural Lost Levels entry at frame 643; snapshot at frame 720 (359s rounded), replay 120 ordinary-controller frames twice, 899416-byte final persistent states identical. CP029 ordinary v24 NFL Football state loaded and replayed in CP030, resulting state identical to CP029 replay; independent captures can differ in inherited wall-clock SPC7110 timestamp even on non-RTC cartridges, so migration comparison uses the same initial state. No state/video files retained. Desktop rewind/TAS UI, complete tournament and hardware timing still not verified. Neither save-state support nor test-only synthetic chip register writes prove natural Kart/baseball transitions.

## CP031 PPU state restore correction

Fresh state load could retain reset black brightness LUT despite serialized INIDISP; the shared state-load path now reconstructs it. CP030 actual state at frame 960 restored on CP031; 73 consecutive rendered frames 962–1034 pixel-identical to uninterrupted play. Normal controller input advanced Lost Levels to frame 1099, BG scroll 215; no natural Kart/baseball transition verified. No board timing or mapping changes. Desktop rewind/TAS UI still untested.

## CP032 input-only replay

See [powerfest_input_2142.txt](cp032_verification/powerfest_input_2142.txt) (decimal frame count, hexadecimal ordinary controller mask) and [comparison](cp032_verification/powerfest_comparison.txt). Cold-boot four-chip configuration, 2142 frames, selected Lost Levels chip, timer 336 s, score 800/2 coins. 58 rendered samples and trace byte-identical on CP031/CP032 cores. No natural Kart/baseball transition or forced selection. No board timing changes.
