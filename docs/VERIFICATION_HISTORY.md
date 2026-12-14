# CipherSNES verification history

This is a cumulative record, not repeated full sweeps. Current v0.3.2 candidate inherits CP034 commercial verdicts; CP039 promotes two diagnostic entries; CP040 improves DSP subtests; CP041 adds DSP latch and SA-1 open-bus corrections with no new verdict change; CP042 promotes four IRQ demo entries; CP044 promotes both IRQB entries. Frozen reports retain their original identities.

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
| CP037 | 965 | 3 | 18 | Published v0.3.1; verdicts inherited |
| CP038 | 965 | 3 | 18 | SPC700 timing corrections, 13/13 CTests, paired short probes, no new verdicts |
| CP039 | 965 | 3 | 18 | 14/14 CTests; SPC memory and SMP diagnostic passes; no new commercial verdicts |
| CP040 | 965 | 3 | 18 | 16/16 CTests; DSP echo/envelope subtest progress; no new ROM verdicts |
| CP041 | 965 | 3 | 18 | 19/19 CTests; all 21 unique failed diagnostic hashes probed; no commercial retest |
| CP042 | 965 | 3 | 18 | 21/21 CTests; four IRQ diagnostic entries promoted; commercial verdicts carried forward |
| CP043 | 965 | 3 | 18 | 22/22 CTests; IRQ/NMI entry and RTI phases, partial diagnostic improvement; verdicts unchanged |
| CP044 | 965 | 3 | 18 | 22/22 CTests; IRQB all five stages PASS for two entries; commercial verdicts inherited |
| CP045 | 965 | 3 | 18 | 22/22 CTests; sample-level S-DSP output/register order; no new ROM verdicts |
| CP046 | 965 | 3 | 18 | 22/22 CTests; HDMA descriptor order and within-slot timing; partial oracle progress, no new verdicts |
| CP047 | 965 | 3 | 18 | v0.3.2 release preparation; no new ROM verdicts |

See [current full register](COMPATIBILITY_CURRENT.md), [diagnostic register](ACCURACY_CURRENT.md), [CP034 summary](CP034_SUMMARY.md) and [changelog](../CHANGELOG.md) for scope and details. Diagnostic ledger: 130 PASS, 24 FAIL, 65 UNVERIFIED across 219 entries; no full final-core diagnostic sweep. Complete historical development evidence remains in the private checkpoints. The clean release source retains current and frozen ledgers and selected text reports, not historical captures or raw logs.
