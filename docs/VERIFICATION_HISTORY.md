# CipherSNES verification history

This is a cumulative record, not repeated full sweeps. Current v0.3.1 candidate inherits the CP034 verdicts. Frozen reports retain their original identities.

| Checkpoint | PASS | FAIL | UNVERIFIED | Evidence |
|---|---:|---:|---:|---|
| CP008/009 | 663 | 12 | 311 | Frozen game baseline |
| CP014/015 | 778 | 2 | 206 | Published v0.2 record |
| CP024 | 937 | 2 | 47 | CPU MMIO open-bus correction / targeted retests |
| CP027 | 957 | 4 | 25 | Experimental PowerFest board, two conditional passes |
| CP028 | 958 | 3 | 25 | NFL beta SRAM recovery / ST010 / event timer |
| CP029–030 | 958 | 3 | 25 | XBAND decoder / PowerFest states |
| CP031 | 960 | 3 | 23 | PPU brightness restore / Famicom Detective Club II / Ys III |
| CP032 | 963 | 3 | 20 | PPU open bus / Wordtris, Jungle Strike, SOS |
| CP033 | 965 | 3 | 18 | HiROM DSP / idle titles Best of the Best and Firearm |
| CP034–035 | 965 | 3 | 18 | SPC700 sequencing; v0.3 candidate preparation, no new commercial verdicts |
| CP036 | 965 | 3 | 18 | v0.3.1 frontend modernization; no new ROM verdicts |

See [current full register](COMPATIBILITY_CURRENT.md), [diagnostic register](ACCURACY_CURRENT.md), [CP034 summary](CP034_SUMMARY.md) and [changelog](../CHANGELOG.md) for scope and details. Diagnostic ledger: 122 PASS, 31 FAIL, 66 UNVERIFIED across 219 entries; no full final-core diagnostic sweep. Complete historical development evidence remains in the private checkpoints. The clean release source retains current and frozen ledgers and selected text reports, not historical captures or raw logs.
