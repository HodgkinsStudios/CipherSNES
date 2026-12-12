# CipherSNES — Test ROM Accuracy Baseline

**Version 0.1.0 · Native Ubuntu Linux target · Frozen at CP004, documented in CP005 · 2026-12-07**

This is the canonical recorded diagnostic baseline for the unchanged CP004 emulation core. CP005 is documentation-only: all existing verdicts are retained, no diagnostic ROMs were re-executed, and no commercial game sweep was started. Future sessions should restore this baseline rather than rerun it merely to reconstruct the report. Targeted retesting remains appropriate when explicitly requested or when validating changes to the core.

## Results at a glance

| Status | Archive entries | Share of entries | Unique raw SHA-256 hashes |
|---|---:|---:|---:|
| PASS | 121 | 55.25% | 110 |
| FAIL | 32 | 14.61% | 23 |
| UNVERIFIED | 66 | 30.14% | 57 |
| **Total** | **219** | **100%** | **190** |

```text
Recorded outcomes (one block ≈ 2 percentage points)
PASS         ████████████████████████████                       121 / 219  (55.25%)
FAIL         ███████                                             32 / 219  (14.61%)
UNVERIFIED   ███████████████                                     66 / 219  (30.14%)
```

Verdict coverage: **153/219 (69.86%)**; unique-hash coverage: **133/190 (70.00%)**. Pass rate among decided entries: **121/153 (79.08%)**. These are ROM-level outcomes, not a percentage of total SNES hardware accuracy. Exact duplicates are retained as separate archive entries; their shared verdict is counted once in the unique-hash column.

## Baseline history

| Checkpoint | PASS | FAIL | UNVERIFIED |
|---|---:|---:|---:|
| CP001 | 82 | 8 | 129 |
| CP002 | 110 | 12 | 97 |
| CP003 | 115 | 23 | 81 |
| CP004 | 121 | 32 | 66 |
| CP005 (documentation only) | 121 | 32 | 66 |

## Interpretation and provenance

- **PASS:** the recorded applicable diagnostic condition was satisfied. Feature-scoped and input-dependent passes retain their original limitations.
- **FAIL:** a recorded applicable failure condition or reference mismatch was established.
- **UNVERIFIED:** insufficient evidence for a binary verdict; booting, a timeout, or a colored screen alone is not enough.
- SHA-256 hashes cover the exact raw archive member bytes, including any copier headers. IDs identify archive entries, not distinct hardware assertions.
- CP005 verified every recorded path, byte count and SHA-256 against the supplied test archive, and verified CSV/JSON identity fields and verdict consistency. This is a file-integrity check, not a fresh execution result.
- The original CP001–CP004 evidence and limitations remain in the checkpoint. In particular, hardware-revision-specific diagnostics, noise/OAM timing, some audio and interactive tests, and Ubuntu desktop/GTK verification remain outstanding.

**Test archive SHA-256:** `4ee4f94a11bdbdde5473988920ebbd298de3a7efe5c0cbd3930027edcca0a9df`
**Source checkpoint CP004 SHA-256:** `e900baa4a27962a9926ba1f697565df41650189219f946ea8c51d6935571960f`
**Frozen baseline CSV SHA-256:** `9e128bb6b529176dbcd232f2f971ae0919b2196df0f6f12e2e84fec2045d6c47`

**Recorded source:** [CP004 checkpoint](https://drive.google.com/drive/folders/1RXmI5-fUJFwXdWA7yKNoAJ_Gjc_fkQ0B). **Documentation checkpoint:** [CP005](https://drive.google.com/drive/folders/12ae5PZT54ufGxIi68Kw9jlSUkbarMfDC).

Evidence in the source tree: [complete CSV](baseline/TEST_ROM_BASELINE.csv), [JSON](baseline/TEST_ROM_BASELINE.json), [CP004 report and evidence references](CP004_ACCURACY_ARCHIVE.md), [CP003 archive](CP003_ACCURACY_ARCHIVE.md), and earlier archived reports. The full CSV retains the execution observations and oracle rationale for every entry.

## Complete test ROM chart — all 219 archive entries

The name and archive-relative path are recorded separately to distinguish similarly named files. All hashes are full, unabridged SHA-256 values. No entries are omitted.

| ID | Test ROM name | Archive-relative path | Raw SHA-256 | Status |
|---|---|---|---|---|
| 001 | RetroRegen-SNES-Test-v0.3.13.sfc | RetroRegen-SNES-Test-latest/RetroRegen-SNES-Test-v0.3.13/RetroRegen-SNES-Test-v0.3.13.sfc | `756d9ef96a7c13f0d515f2f512673097588195fb0f03e4a2a5d1dcf33c83827e` | FAIL |
| 002 | hvdma.sfc | snes-test-roms-master/93143-hblank-dma-vram/hvdma.sfc | `8dfeece984c292682cce6a8b02e07a32d2f304737c538fe7882a87a5ac005bfc` | UNVERIFIED |
| 003 | hvdma_max.sfc | snes-test-roms-master/93143-hblank-dma-vram/hvdma_max.sfc | `9f279b369d13dcd467abd370d063c3b341826ea88f2dde087f805920ddb63f46` | UNVERIFIED |
| 004 | demo_irqtest.smc | snes-test-roms-master/KungFuFurby-test-ROMs/demo_irqtest.smc | `791f6b40cdb21b74a7abd6213ec0f38da50378e90b0f39d14548b580673ece4c` | FAIL |
| 005 | demo_nmitest.smc | snes-test-roms-master/KungFuFurby-test-ROMs/demo_nmitest.smc | `d04cbf82f226a6cb1ab77deb59aa2641bc7501b87d3935bf68703eb17b67ea45` | PASS |
| 006 | irq.smc | snes-test-roms-master/KungFuFurby-test-ROMs/irq.smc | `d5bf1b5c7e277e5fa69a9a263b837913b25416947c9e6ba9c168df30923a4105` | FAIL |
| 007 | nmi.smc | snes-test-roms-master/KungFuFurby-test-ROMs/nmi.smc | `a1f3a82282cf893d3caf25973d277473f124cd4f8620a6110cef8bb09dbde881` | FAIL |
| 008 | snes_test_tsc.smc | snes-test-roms-master/KungFuFurby-test-ROMs/snes_test_tsc.smc | `b71585fd3cc611262d2f7cae4812f4df71cd764343b9ae260bc387daa2cb2cf4` | PASS |
| 009 | test_hdma.smc | snes-test-roms-master/KungFuFurby-test-ROMs/test_hdma.smc | `b8f5fac11db51138eebb168331255cd5b00271c74cc47d460f7fe1a8bed50576` | UNVERIFIED |
| 010 | test_hdmasync.smc | snes-test-roms-master/KungFuFurby-test-ROMs/test_hdmasync.smc | `f3cb7de7bc1161387a128aa6575a0a397b3370173aee7b019b88e7972658ddf5` | UNVERIFIED |
| 011 | test_hdmatiming.smc | snes-test-roms-master/KungFuFurby-test-ROMs/test_hdmatiming.smc | `16e688968e48637dd4f188afa06264c679baec8da9fe1b1e6e8cd9a2dc0f3c9e` | FAIL |
| 012 | test_irq.smc | snes-test-roms-master/KungFuFurby-test-ROMs/test_irq.smc | `50e34d80264eab957222fe224322e7c143ebd617049576c64a9c61fcc9a80e4b` | PASS |
| 013 | test_irq4200.smc | snes-test-roms-master/KungFuFurby-test-ROMs/test_irq4200.smc | `71ee7336cfb7ee393b4ce36d0ca01e5c5e869cf8044aa5017987cc3a166f47a1` | PASS |
| 014 | test_irq4209.smc | snes-test-roms-master/KungFuFurby-test-ROMs/test_irq4209.smc | `cbb689e387efccfbbbc526c32567f5b9a7bff0dc5618ca366608eaeff80d8ad5` | UNVERIFIED |
| 015 | test_irqb.smc | snes-test-roms-master/KungFuFurby-test-ROMs/test_irqb.smc | `184e32affb285abb85611ba6c5237ebc5df3249594c6c51858b11131a5c05ee0` | FAIL |
| 016 | test_nmi.smc | snes-test-roms-master/KungFuFurby-test-ROMs/test_nmi.smc | `ccd32ccd9e92d2a8ce9f743a726c81ad0cb9d99c4a2f98b10c7de83bb3696a02` | UNVERIFIED |
| 017 | HblankEmuTest.sfc | snes-test-roms-master/Motive-test-ROMs/HblankEmuTest.sfc | `80706521642cc6183f406f74249d18f0ff3a501e574dd5acae67fe0c04bf0fc7` | PASS |
| 018 | SplitScreen.sfc | snes-test-roms-master/Motive-test-ROMs/SplitScreen.sfc | `ec00dcc09b1ddb0c5b29511c54ed289d4f64a54ec9eb0e52db8e56585cec2a78` | UNVERIFIED |
| 019 | GSUADC.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/ADC/GSUADC.sfc | `985792cf8b4ae9781e8414e78246a0784ded72ebcdba78ed7484f5982e142946` | PASS |
| 020 | GSUADD.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/ADD/GSUADD.sfc | `1ccb785ce9de227572dc1a2e8753625d8225d4fbf37489f71d78cd06d568d460` | PASS |
| 021 | GSUAND.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/AND/GSUAND.sfc | `26379f858df03313b9268427c563e1a75d3f953b211916490f895c6bbd4d9b95` | PASS |
| 022 | GSUASR.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/ASR/GSUASR.sfc | `bb0f31f976f7757854d2e78f49b5b597dec2517978f8a56d41a42460a3a5cc30` | PASS |
| 023 | GSUBIC.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/BIC/GSUBIC.sfc | `08217e529bc8fa6aa0f3da0233458997c79b8e17d308c7fe6607bbe95b29501a` | PASS |
| 024 | GSUCACHEINJECT.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/CACHEINJECT/GSUCACHEINJECT.sfc | `d74e5619663fdf209bc4e8f4108da769dfe9f317a4f36eaa013f21562e2a75df` | PASS |
| 025 | GSUCMP.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/CMP/GSUCMP.sfc | `67c787d4a11ac58fb70adae5de9a02137faaee119fab71e05865a934ad5e614f` | PASS |
| 026 | GSUDEC.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/DEC/GSUDEC.sfc | `907e529d4f5e26fcce3fe1b709e1daa81c1e6b98a76248b2bbe212c1d46c9020` | PASS |
| 027 | GSUDIV2.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/DIV2/GSUDIV2.sfc | `d9183540cbd8c36cf621189fec1aae8b1c9580f4a6de4c8e9ce11fc68ccca27b` | PASS |
| 028 | GSUFMULT.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/FMULT/GSUFMULT.sfc | `8b82b3219dc71b9b087511f8b83dcca990571910f15e24c1258a62384a5818cc` | PASS |
| 029 | GSUHIB.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/HIB/GSUHIB.sfc | `acec35771a834ee6967f08fba0363a1740616752f92dcecf255f12c459c60665` | PASS |
| 030 | GSUIBT.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/IBT/GSUIBT.sfc | `e00a40dfb32b45e63dc892ababd935189b81bda70cd5d614abfcf92ef210bd1a` | PASS |
| 031 | GSUINC.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/INC/GSUINC.sfc | `e79a508570cbc3f6377270df43ed153dbe8dd54923a92015f5c1a40ce295cab3` | PASS |
| 032 | GSUIWT.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/IWT/GSUIWT.sfc | `bf91d835dfdb2579b72f0f57946130bfea797c4264bb93684d618b2a975279d4` | PASS |
| 033 | GSULMULT.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/LMULT/GSULMULT.sfc | `eb2c24fdd206a1b757a41da3ab2683045901c83cbbd2862f4ca09ecca1a6432f` | PASS |
| 034 | GSULOB.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/LOB/GSULOB.sfc | `8e32fa8a21a411553373dae4fa04cafbe065a8d66920e7011045cfd1e15ca906` | PASS |
| 035 | GSULSR.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/LSR/GSULSR.sfc | `d9895a519d6806e130b184c9fd4340eac24b732ef19793d28667b17f6f5d9964` | PASS |
| 036 | GSUMERGE.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/MERGE/GSUMERGE.sfc | `1c07529317c66fbed75fb3bcc2a21be050356974dfd5a2efe23e92ddad989280` | PASS |
| 037 | GSUMOVE.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/MOVE/GSUMOVE.sfc | `463398ae02bdcdaafafc7778a8892d37a52098e4f085ba0d190880f15c9eb428` | PASS |
| 038 | GSUMOVES.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/MOVES/GSUMOVES.sfc | `8af62f4bfb03d2f1a1c974c2fbcfe9443b2864aaaff78b295c9f1eddc19e749d` | PASS |
| 039 | GSUMULT.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/MULT/GSUMULT.sfc | `1f085c681e7a13166628ab9ca8c54cde915a72f8b8099d100a3cfe2c5c3bb50f` | PASS |
| 040 | GSUNOT.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/NOT/GSUNOT.sfc | `9a8db6613ba00d9544f342e68895e68378ed6ea30554fd33eacb650d1a2c1eac` | PASS |
| 041 | GSUOR.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/OR/GSUOR.sfc | `98194438bd066e3995d58ea3e673c083db4227e05e4f7ff6fceb3204201446d6` | PASS |
| 042 | GSUROL.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/ROL/GSUROL.sfc | `3a1fa14475c817a534a4ef534af8e6eab33a14314c14f3820ad6738682b0a108` | PASS |
| 043 | GSUROR.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/ROR/GSUROR.sfc | `c3e622136cdc0f549b0e23464d393521e22f5cf4a0c86b559f9b779d7a678b93` | PASS |
| 044 | GSUSBC.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/SBC/GSUSBC.sfc | `1ec152bc9747c356027027a38e4ed6604666c4a2434f1f79120182239f160b13` | PASS |
| 045 | GSUSEX.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/SEX/GSUSEX.sfc | `3a3b138316c31cf79f49a340532e93e7c9617ecd8ffcbccbc64f5313b66b2146` | PASS |
| 046 | GSUSUB.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/SUB/GSUSUB.sfc | `456d3efbb1b0e3237060cd85581e0f973e05e0d7ef19a34fc7fd85052f34ebc9` | PASS |
| 047 | GSUSWAP.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/SWAP/GSUSWAP.sfc | `2aafc101d578dfd5c292e44b99baac18ac9141f5a23b12cc40ed99f736c22c03` | PASS |
| 048 | GSUUMULT.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/UMULT/GSUUMULT.sfc | `8c6640ca1ffcf93e7d8e425812fcc36fc133a51feca4cee3c39fdb8104e02fc6` | PASS |
| 049 | GSUXOR.sfc | snes-test-roms-master/PeterLemon/SNES-CHIP-GSU-GSUTest/XOR/GSUXOR.sfc | `3898c53fac2d8fa3005405ddf8434e7feb3856e076e5e677c33dbfde65ca50b2` | PASS |
| 050 | CPUADC.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/ADC/CPUADC.sfc | `d6c4f5a284ce7842b8a3944b2bc51c8cde2f5932305f9b561334f4b7f49b5b4c` | PASS |
| 051 | CPUAND.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/AND/CPUAND.sfc | `b7438031625af35e86f2c1725a7157358525ffc83ef1f15c02e3654e52ac61c6` | PASS |
| 052 | CPUASL.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/ASL/CPUASL.sfc | `0abb736aaaf683a183355e712ccb98d170bb25e1e13db456b2c21d8be4de480f` | PASS |
| 053 | CPUBIT.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/BIT/CPUBIT.sfc | `fdfc621bcd1f9dfcc0800b331d540af69ca70dd7e075632b144b46d9583fa15e` | PASS |
| 054 | CPUBRA.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/BRA/CPUBRA.sfc | `1101903669864e5917f6d1f427ee24ca95c481fd4566125576e0f5a247f0cb25` | PASS |
| 055 | CPUCMP.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/CMP/CPUCMP.sfc | `b24c5e15301a0b68806157af642b39d4d38c5dfdc335eb44ddcec0d9e0222672` | PASS |
| 056 | CPUDEC.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/DEC/CPUDEC.sfc | `d0d50a863b2b3dc6d5c14aad134c1b47dbd29bdc9af37ce34d68b552f3a3dee9` | PASS |
| 057 | CPUEOR.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/EOR/CPUEOR.sfc | `4db10b39d39125dcb83cddd5f8ad329c95653eb1d3e266db7a58a1ad1c97a2bd` | PASS |
| 058 | CPUINC.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/INC/CPUINC.sfc | `d32d4a8128d07970e4d652d907b2fcb51ea2d79d311d5f4a452c357644167b18` | PASS |
| 059 | CPUJMP.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/JMP/CPUJMP.sfc | `8be0c153f166e11d7d384cffffe5ae27ea9c1a57eb4a1b36a85759bab2fe59a3` | PASS |
| 060 | CPULDR.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/LDR/CPULDR.sfc | `4598006dd6ec9ce03fa6622e18178ef25a6d471926ca40abb8748c10006e92da` | PASS |
| 061 | CPULSR.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/LSR/CPULSR.sfc | `01517b0bd134d93fe858d536f76ea36691b23b10462b19caef693c8b67c6b60d` | PASS |
| 062 | CPUMOV.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/MOV/CPUMOV.sfc | `98ae96bdc5035fe9074e5b7c2dc0a8da67cb94f3d9c5668f26f936d9f99b6ab5` | PASS |
| 063 | CPUMSC.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/MSC/CPUMSC.sfc | `00fa9244fe5a086042c4ca8e9f425892dbf115b135d7a14630c88dee3fd18490` | PASS |
| 064 | CPUORA.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/ORA/CPUORA.sfc | `e9e4fdd107faa16ec43c13756a465b02f72a576b79e6b00869931535e3922379` | PASS |
| 065 | CPUPHL.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/PHL/CPUPHL.sfc | `27bb4a9e21d1e1021a7287cd48c612c87888ca83b4e30323c22d24ccb0764f76` | PASS |
| 066 | CPUPSR.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/PSR/CPUPSR.sfc | `bd85187c7da1006b7c7111a8921b9b13cc73043a89eb7353f3d4fff207273067` | PASS |
| 067 | CPURET.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/RET/CPURET.sfc | `0f65834dae85684202643e648166c37c8ea7364a295992c92e99506d65c7247e` | PASS |
| 068 | CPUROL.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/ROL/CPUROL.sfc | `2b9c67c63befa2d0419c9a9f9b7fe2963fbe3cf84a0663f0bd36107c5aa0b255` | PASS |
| 069 | CPUROR.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/ROR/CPUROR.sfc | `ff73f1dd8c2dd8605f8fbc09ff4fda8312741cd382258ec09518763056792fec` | PASS |
| 070 | CPUSBC.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/SBC/CPUSBC.sfc | `b9a688dcfcf9316227de98c305a260af35c80d0a0fd48bd227a21051159634a1` | PASS |
| 071 | CPUSTR.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/STR/CPUSTR.sfc | `f8bd66164c369d956145c747d71ce59c252693a735cc644a34521a599cf6847a` | PASS |
| 072 | CPUTRN.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-CPU/TRN/CPUTRN.sfc | `60776a7bfbdf3f1f0e57885e885c66b9c0ebfa7866f18fece8f8cefd82221ad1` | PASS |
| 073 | SPC700ADC.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-SPC700/ADC/SPC700ADC.sfc | `4fa785418a109c0ef052cb9b71f55d37ee56834fca170fe1a0da784ee3df0e2e` | PASS |
| 074 | SPC700AND.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-SPC700/AND/SPC700AND.sfc | `a4e7a9d6a926f5b575b2c3006b301bf837ed36072c9617776aab527706c3242d` | PASS |
| 075 | SPC700DEC.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-SPC700/DEC/SPC700DEC.sfc | `fe9254720e62b2aa953a42f50827facc12f7549ad8ca3775c89a5b65f4b55fdf` | PASS |
| 076 | SPC700EOR.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-SPC700/EOR/SPC700EOR.sfc | `061572e2ba5599f78c3573be3b538ba2ab67703529f7518eee8e8ce3e41372f1` | PASS |
| 077 | SPC700INC.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-SPC700/INC/SPC700INC.sfc | `467376b5ab3cf83197553ec598f91645beef628dadbd43932b6e96d2fa17776b` | PASS |
| 078 | SPC700ORA.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-SPC700/ORA/SPC700ORA.sfc | `aefb416d0f681eed0975cfbee70fd3048f59154cd5502f550e48e80f789a0ab2` | PASS |
| 079 | SPC700SBC.sfc | snes-test-roms-master/PeterLemon/SNES-CPUTest-SPC700/SBC/SPC700SBC.sfc | `fcc6017db0560ce12ae029fa97947eedbd8eaf35dd32200c445281ca94cbae9b` | PASS |
| 080 | dma_irq_test.sfc | snes-test-roms-master/Sour/SnesTests/dma_irq_test/dma_irq_test.sfc | `a16d684055caa1d2b2e37b312437164ef7088fd28847e88044ee129eeaee054a` | PASS |
| 081 | op_timing_test_v2.sfc | snes-test-roms-master/Sour/SnesTests/op_timing_test/op_timing_test_v2.sfc | `6881f66d7f833fbb062aba173b3946e204c7f43fc42acbf8278c705a01964b12` | UNVERIFIED |
| 082 | test.sfc | snes-test-roms-master/Sour/SnesTests/timing_test/src/test.sfc | `59069559cbef96cc414b5655aa7903d2b98a1c07596e5038a56aa427fa98fea8` | UNVERIFIED |
| 083 | timing_test.sfc | snes-test-roms-master/Sour/SnesTests/timing_test/timing_test.sfc | `bf19b0f04eb00e65194cda722379ecaf8d1aa34f9e2280850a434ecb6a8f99ea` | UNVERIFIED |
| 084 | speed_test_v51.sfc | snes-test-roms-master/VitorVilela7/SnesSpeedTest/speed_test_v51.sfc | `21c24e4b0ec2cb32eeba25c5311aa39bd3228fc1327d2719c0b88671884c2541` | FAIL |
| 085 | SA1RamProtectionTest.sfc | snes-test-roms-master/absindx/SA1RamProtectionTest.sfc | `c6cb6433047e5573eea97a45a093f0c2d39c9d3a6f8f860f4c506c01650bc8cb` | PASS |
| 086 | SA1VersionCodeTest.sfc | snes-test-roms-master/absindx/SA1VersionCodeTest.sfc | `beca618e3979ae56fe7e5d1a291fba32597f1c7f0923dbb8515b4971c9b58faa` | FAIL |
| 087 | spc_dsp6.sfc | snes-test-roms-master/blargg-spc-6/spc_dsp6.sfc | `b12038f865536a33003c9887e6f86fcbcb526b7f1766526ab30cb74b7380aa9a` | FAIL |
| 088 | spc_mem_access_times.sfc | snes-test-roms-master/blargg-spc-6/spc_mem_access_times.sfc | `53dc8005959d54ccfc95b8d4222e1d51d21e3d9f3491058320f105edc1a4454a` | UNVERIFIED |
| 089 | spc_smp.sfc | snes-test-roms-master/blargg-spc-6/spc_smp.sfc | `2ed302c5b989675d4ab6b40001fd5166ac4c6e0188a6b1b6df878e4608999c03` | FAIL |
| 090 | spc_timer.sfc | snes-test-roms-master/blargg-spc-6/spc_timer.sfc | `f4799b994a91d78689073f4e31c3668ae46c100abd78177b9f4813506d6c9629` | PASS |
| 091 | cputest.sfc | snes-test-roms-master/gilyon/cputest.sfc | `f61de78d346a68c166d67472a414e5d207368889d37b977d1338f9221ca6400e` | PASS |
| 092 | spctest.sfc | snes-test-roms-master/gilyon/spctest.sfc | `ed6aa8fa247007cdf683f243454d1dff31a25e1977c25fc9d7e1a96e3d031e92` | PASS |
| 093 | controller strobebehavior.smc | snes-test-roms-master/jonasquinn-test-roms/blargg_2010-03-14/controller strobebehavior.smc | `8f8b835ae15339d3532ad534c41f96c1050e3e9711217edaf583373caf4acd1e` | PASS |
| 094 | 1-test_exec_from_io.smc | snes-test-roms-master/jonasquinn-test-roms/blargg_2010-03-14/exec_io_tests/1-test_exec_from_io.smc | `61aaa41c76940178e0b2980fc7a4ee37ef33a2deb0aa362a48369a83427977ef` | PASS |
| 095 | 2-test_single_instr.smc | snes-test-roms-master/jonasquinn-test-roms/blargg_2010-03-14/exec_io_tests/2-test_single_instr.smc | `9e20cfd50987a8c21d180f29525f96bfc0cedb684e637e3adc0eabdf765c7829` | PASS |
| 096 | 3-test_write_disable.smc | snes-test-roms-master/jonasquinn-test-roms/blargg_2010-03-14/exec_io_tests/3-test_write_disable.smc | `24c19157646826ab1a6cd656049613a854b94faec868d5eefe9a2a99215c6719` | PASS |
| 097 | 4-test_ram_disable.smc | snes-test-roms-master/jonasquinn-test-roms/blargg_2010-03-14/exec_io_tests/4-test_ram_disable.smc | `268af19da6637dd1fe033034bc75be99ebfe6718d1144682b659d7f92ea40d74` | PASS |
| 098 | speed_2_freezes2.smc | snes-test-roms-master/jonasquinn-test-roms/blargg_2010-03-14/speed_2_freezes2.smc | `11d1367bda49a3953af73ae5ff5f6e81243d92d700f9c03162098f78f58e08d2` | FAIL |
| 099 | test_ram_disable_ipl.smc | snes-test-roms-master/jonasquinn-test-roms/blargg_2010-03-14/test_ram_disable_ipl.smc | `4e7189e94a412962f22a640bac837c497f584691486cbfb92d880f4a10037108` | PASS |
| 100 | test_speed.smc | snes-test-roms-master/jonasquinn-test-roms/blargg_2010-03-14/test_speed.smc | `19613668744d9f79ecf47222bf6a89dc4aa47bedaf469241e12d973792fa9cbd` | UNVERIFIED |
| 101 | test_timer_speed.smc | snes-test-roms-master/jonasquinn-test-roms/blargg_2010-03-14/test_timer_speed.smc | `02fea30020515dc6f63d2fe9ab12d3be48a33868eb64241185a1c20d350627ba` | PASS |
| 102 | test_timer_speed2.smc | snes-test-roms-master/jonasquinn-test-roms/blargg_2010-03-14/test_timer_speed2.smc | `a753b76c6326160c550bde55668163f6f69a04bd44ac62ddd00d984dcdcf923a` | PASS |
| 103 | test_timer_speed3.smc | snes-test-roms-master/jonasquinn-test-roms/blargg_2010-03-14/test_timer_speed3.smc | `ebe67dda3379eb930957211ca304a435a9e9aec95d8a9d361036015cd8f01312` | UNVERIFIED |
| 104 | test_timer_speed_2.smc | snes-test-roms-master/jonasquinn-test-roms/blargg_2010-03-14/test_timer_speed_2.smc | `4f61098378ceeec70c12db6016b869ea92bb2a4fb4bc07c4051a8f4d57555ae1` | PASS |
| 105 | test_timer_stop.smc | snes-test-roms-master/jonasquinn-test-roms/blargg_2010-03-14/test_timer_stop.smc | `2801ab17a870d9c682f112b494b8652d26cb930f581a576530979cd456f1c850` | PASS |
| 106 | test_timer_stop2.smc | snes-test-roms-master/jonasquinn-test-roms/blargg_2010-03-14/test_timer_stop2.smc | `1d90ccd65ef43f442f90f99be5c9f42eed5848932587dea005f76913862cdebf` | PASS |
| 107 | timer_at_power_reset.smc | snes-test-roms-master/jonasquinn-test-roms/blargg_2010-03-14/timer_at_power_reset.smc | `49941c852bec0137f8c9924db29546961058b4d2a7fb4fd262e8b2f9b42bc241` | FAIL |
| 108 | blargg_near_cd_quality.smc | snes-test-roms-master/jonasquinn-test-roms/blargg_near_cd_quality.smc | `7588e1484137c7a582f05bdd0cb6a27ecb84aa07a062defd6b36db3290d86144` | UNVERIFIED |
| 109 | blargg_near_cd_quality2.smc | snes-test-roms-master/jonasquinn-test-roms/blargg_near_cd_quality2.smc | `e11e0a001085d9357e67ed0e34528a0172cdca6e689a8edc8e80acff26a71de6` | UNVERIFIED |
| 110 | demo_irqtest.smc | snes-test-roms-master/jonasquinn-test-roms/blobs/demo_irqtest.smc | `791f6b40cdb21b74a7abd6213ec0f38da50378e90b0f39d14548b580673ece4c` | FAIL |
| 111 | demo_nmitest.smc | snes-test-roms-master/jonasquinn-test-roms/blobs/demo_nmitest.smc | `d04cbf82f226a6cb1ab77deb59aa2641bc7501b87d3935bf68703eb17b67ea45` | PASS |
| 112 | irq.smc | snes-test-roms-master/jonasquinn-test-roms/blobs/irq.smc | `d5bf1b5c7e277e5fa69a9a263b837913b25416947c9e6ba9c168df30923a4105` | FAIL |
| 113 | memtest.smc | snes-test-roms-master/jonasquinn-test-roms/blobs/memtest.smc | `ea74fb1105d5d34e1ef17306eb9b7b74d16b3709566f6e7a0c639f0cf0310444` | UNVERIFIED |
| 114 | nmi.smc | snes-test-roms-master/jonasquinn-test-roms/blobs/nmi.smc | `a1f3a82282cf893d3caf25973d277473f124cd4f8620a6110cef8bb09dbde881` | FAIL |
| 115 | test_hdma.smc | snes-test-roms-master/jonasquinn-test-roms/blobs/test_hdma.smc | `b8f5fac11db51138eebb168331255cd5b00271c74cc47d460f7fe1a8bed50576` | UNVERIFIED |
| 116 | test_hdmasync.smc | snes-test-roms-master/jonasquinn-test-roms/blobs/test_hdmasync.smc | `f3cb7de7bc1161387a128aa6575a0a397b3370173aee7b019b88e7972658ddf5` | UNVERIFIED |
| 117 | test_hdmatiming.smc | snes-test-roms-master/jonasquinn-test-roms/blobs/test_hdmatiming.smc | `16e688968e48637dd4f188afa06264c679baec8da9fe1b1e6e8cd9a2dc0f3c9e` | FAIL |
| 118 | test_irq.smc | snes-test-roms-master/jonasquinn-test-roms/blobs/test_irq.smc | `50e34d80264eab957222fe224322e7c143ebd617049576c64a9c61fcc9a80e4b` | PASS |
| 119 | test_irq4200.smc | snes-test-roms-master/jonasquinn-test-roms/blobs/test_irq4200.smc | `71ee7336cfb7ee393b4ce36d0ca01e5c5e869cf8044aa5017987cc3a166f47a1` | PASS |
| 120 | test_irq4209.smc | snes-test-roms-master/jonasquinn-test-roms/blobs/test_irq4209.smc | `cbb689e387efccfbbbc526c32567f5b9a7bff0dc5618ca366608eaeff80d8ad5` | UNVERIFIED |
| 121 | test_irqb.smc | snes-test-roms-master/jonasquinn-test-roms/blobs/test_irqb.smc | `184e32affb285abb85611ba6c5237ebc5df3249594c6c51858b11131a5c05ee0` | FAIL |
| 122 | test_nmi.smc | snes-test-roms-master/jonasquinn-test-roms/blobs/test_nmi.smc | `ccd32ccd9e92d2a8ce9f743a726c81ad0cb9d99c4a2f98b10c7de83bb3696a02` | UNVERIFIED |
| 123 | demo.smc | snes-test-roms-master/jonasquinn-test-roms/color_halve_proof/demo.smc | `4c2430db89a6d47610806261b5ce5deb9376fd5cda1e7e4cecabc071acd904e2` | PASS |
| 124 | cx4test.sfc | snes-test-roms-master/jonasquinn-test-roms/cx4test/cx4test.sfc | `39a00b56a59f58692d862bec1c5ff90095ace383c188bb60e58e9d3516b5ff36` | PASS |
| 125 | cx4test.swc | snes-test-roms-master/jonasquinn-test-roms/cx4test/cx4test.swc | `7a794fc8d1d5ec9c1f2a78f17e5edfd1ce1f2cbb67567e54049c681668d8e7e5` | PASS |
| 126 | demo.smc | snes-test-roms-master/jonasquinn-test-roms/hdma_midframe/demo.smc | `089e163dca09f51c372fe2af331d950871f8c50e505e13737bc23cbb15fcf7aa` | UNVERIFIED |
| 127 | div_behavior.smc | snes-test-roms-master/jonasquinn-test-roms/muldiv_tests/div_behavior.smc | `f10b0127ce50e60c0377c0458f9edd1f413db8e7a7782d1257bfd152a3cceedd` | PASS |
| 128 | div_timing.smc | snes-test-roms-master/jonasquinn-test-roms/muldiv_tests/div_timing.smc | `9825a9efce48cfa1473dd185a9788123a902297cf126390cecaead3bc16c0fae` | PASS |
| 129 | mul_behavior.smc | snes-test-roms-master/jonasquinn-test-roms/muldiv_tests/mul_behavior.smc | `e31638fe4ac930386678bd58ee4513084e33493aa1536fd228e5ee8dfb2491fe` | PASS |
| 130 | mul_timing.smc | snes-test-roms-master/jonasquinn-test-roms/muldiv_tests/mul_timing.smc | `44b9088b9305ed5cabe56ab6b1dd2d63eb4c3676cbfc07c282b368d3d2da88af` | PASS |
| 131 | demo_irq.smc | snes-test-roms-master/jonasquinn-test-roms/nmi_irq/demo_irq.smc | `043dfde410ec2d07eec6dc3737373da8102a67489146c422c02f4c1961318775` | FAIL |
| 132 | demo_nmi.smc | snes-test-roms-master/jonasquinn-test-roms/nmi_irq/demo_nmi.smc | `835786f30392596bf8b2f51cedcbbba1836a7c5cc612b0eb077f8aa82d9281a3` | PASS |
| 133 | nmi.smc | snes-test-roms-master/jonasquinn-test-roms/nmi_irq/nmi.smc | `a1f3a82282cf893d3caf25973d277473f124cd4f8620a6110cef8bb09dbde881` | FAIL |
| 134 | demo_nmitest.smc | snes-test-roms-master/jonasquinn-test-roms/nmi_irq/nmi_pf/demo_nmitest.smc | `835786f30392596bf8b2f51cedcbbba1836a7c5cc612b0eb077f8aa82d9281a3` | PASS |
| 135 | test_nmi.smc | snes-test-roms-master/jonasquinn-test-roms/nmi_irq/nmi_pf/test_nmi.smc | `b79e2b1bfa65624dd0dbd426f63cc2afaab80e07e7407b52149e0d3ae263ddd6` | PASS |
| 136 | EMODE.SMC | snes-test-roms-master/jonasquinn-test-roms/old/emode/EMODE.SMC | `b38b1e6d58f6198e52a5c3dc31a45e583043dbcbe8a9e492a0b2be7b28f246c0` | UNVERIFIED |
| 137 | INTRO.FIG | snes-test-roms-master/jonasquinn-test-roms/old/intro/INTRO.FIG | `b16b9b76c968c7df031389ab797d99794d330df4bbc06c989d110389c1d22723` | UNVERIFIED |
| 138 | intro.smc | snes-test-roms-master/jonasquinn-test-roms/old/intro/intro.smc | `f76ad318529b0870f60f2e6fddfa38f06a90e408198e772111a6cb4535032fe3` | UNVERIFIED |
| 139 | RESET.FIG | snes-test-roms-master/jonasquinn-test-roms/old/reset/RESET.FIG | `d4f3e1a935dac9e32683c69f8a14e1bbd7828f1c6d6bc105f23e20164fab59bb` | UNVERIFIED |
| 140 | reset.smc | snes-test-roms-master/jonasquinn-test-roms/old/reset/reset.smc | `5f6d7735f4166720e425bb0afa7a2231c23277c44678e24b40e34f8c5fec007b` | UNVERIFIED |
| 141 | rto.smc | snes-test-roms-master/jonasquinn-test-roms/rto/rto.smc | `8c3316bf930eeb97f6644c70161a67f103f81da6584aa016a00c8dbcda8f2f51` | PASS |
| 142 | test_adc.smc | snes-test-roms-master/jonasquinn-test-roms/snes_adc_sbc/test_adc.smc | `78e0adc83ffa17ca3038e73620dd159ceb803a5ec863e17d132ec1101ed64159` | PASS |
| 143 | test_adc_16.smc | snes-test-roms-master/jonasquinn-test-roms/snes_adc_sbc/test_adc_16.smc | `1c8cda4270f828906db53fb274f078e410ca1bc4686c87c6f41946c1044ec165` | PASS |
| 144 | test_sbc.smc | snes-test-roms-master/jonasquinn-test-roms/snes_adc_sbc/test_sbc.smc | `f92e6b35c859a7227c187e29603f74348d3fa658094c7e0f8a08d1c8a6e2a8e8` | PASS |
| 145 | test_sbc_16.smc | snes-test-roms-master/jonasquinn-test-roms/snes_adc_sbc/test_sbc_16.smc | `73479a6cd61217f2b72f85b8847a78e0e3298de906bdfd4e83925f938aebddb6` | PASS |
| 146 | div_timing.smc | snes-test-roms-master/jonasquinn-test-roms/snes_mul_div_timing/div_timing.smc | `8e848b82cd46ed7f0eb8fd54dd7f78c046c15674e68fa93ef5c2bc98e3ad3e44` | PASS |
| 147 | mul_timing.smc | snes-test-roms-master/jonasquinn-test-roms/snes_mul_div_timing/mul_timing.smc | `ce813fc1bf1aeacfcd4458c89147bae8452f31a69a3b7b87b40ff2367b9e1d80` | FAIL |
| 148 | snes_test_tsc.smc | snes-test-roms-master/jonasquinn-test-roms/snes_test_tsc.smc | `b71585fd3cc611262d2f7cae4812f4df71cd764343b9ae260bc387daa2cb2cf4` | PASS |
| 149 | test.fig | snes-test-roms-master/jonasquinn-test-roms/snestest_082506/oamtest1/test.fig | `92fa644ddfda3230b1ce90910b18a4f7f9fd240d5988fa225859c8e3bd85fea2` | UNVERIFIED |
| 150 | test.fig | snes-test-roms-master/jonasquinn-test-roms/snestest_082506/oamtest2/test.fig | `dd95f47e8998af8b10c5d719d8b06235c5f660a5e4ddfe717062ed52003fd17b` | UNVERIFIED |
| 151 | test_dma.smc | snes-test-roms-master/jonasquinn-test-roms/snestest_082506/test_dma.smc | `e7fb8ed2ca1bcb43917f5e0e052b8df10023a3de003e27ec15cf722cd2eb2ffe` | PASS |
| 152 | test_dot_timing.smc | snes-test-roms-master/jonasquinn-test-roms/snestest_082506/test_dot_timing.smc | `b1d0db8031f4854ad48e8ff236b8f4af237e689ce7570d7d230b6cc24331ab92` | UNVERIFIED |
| 153 | test_hdma.smc | snes-test-roms-master/jonasquinn-test-roms/snestest_082506/test_hdma.smc | `67dd7419e2fe182db1fda26d689c9ecd300bd4b43b1aee2324431adb438d52ad` | UNVERIFIED |
| 154 | test_irq.smc | snes-test-roms-master/jonasquinn-test-roms/snestest_082506/test_irq.smc | `50e34d80264eab957222fe224322e7c143ebd617049576c64a9c61fcc9a80e4b` | PASS |
| 155 | test_nmi.smc | snes-test-roms-master/jonasquinn-test-roms/snestest_082506/test_nmi.smc | `f6416e0e8207ead3ceb3044e6505af2bc040b62e8f3724bcf1547f020df9ebcc` | PASS |
| 156 | test_oam.smc | snes-test-roms-master/jonasquinn-test-roms/snestest_082506/test_oam.smc | `25f0daa3215e122f6746fdc8f5bf83e2fd29fa79ecc8b479b45cb5d288636505` | UNVERIFIED |
| 157 | test_opt.smc | snes-test-roms-master/jonasquinn-test-roms/snestest_082506/test_opt.smc | `7c8d053aba2bd0c29d6182174e9eb3838f04b1867caa88a2a2a3f5a7fd00bcde` | UNVERIFIED |
| 158 | test_vram.smc | snes-test-roms-master/jonasquinn-test-roms/snestest_082506/test_vram.smc | `eb549901c5f9dc09c41214a7b0c5a1c8353dc289bb4c7b565bf15b649a806945` | PASS |
| 159 | test_vram_timing.smc | snes-test-roms-master/jonasquinn-test-roms/snestest_082506/test_vram_timing.smc | `eb807c730d8dba39048632fe7167a75583c95981e7994438f2d9f2a5a8cb58a7` | UNVERIFIED |
| 160 | test_adc.smc | snes-test-roms-master/jonasquinn-test-roms/test_adc_sbc/test_adc.smc | `73c29b0810b1e84b2bf6870e434fe0f1cc5459d7fa18b3a1dbf77a94b1272d7b` | PASS |
| 161 | test_sbc.smc | snes-test-roms-master/jonasquinn-test-roms/test_adc_sbc/test_sbc.smc | `5bf1be5a82fdb9c887207778314e6c590389c0c736c0ed45bc706c44b2c3a62c` | PASS |
| 162 | demo.smc | snes-test-roms-master/jonasquinn-test-roms/test_dmatiming/demo.smc | `834d84478b9a44e04a210a47d834fe05b758a310870dab56ce11b08401f829d9` | UNVERIFIED |
| 163 | test_dmavalid.smc | snes-test-roms-master/jonasquinn-test-roms/test_dmavalid_v01/test_dmavalid.smc | `ea62c731a7a11f45c4bfcb0f750bb77cb5325e9634202375a02f0d42848e56a6` | PASS |
| 164 | test_hdmasync.smc | snes-test-roms-master/jonasquinn-test-roms/test_hdma/test_hdmasync.smc | `f3cb7de7bc1161387a128aa6575a0a397b3370173aee7b019b88e7972658ddf5` | UNVERIFIED |
| 165 | test_hdmatiming.smc | snes-test-roms-master/jonasquinn-test-roms/test_hdma/test_hdmatiming.smc | `16e688968e48637dd4f188afa06264c679baec8da9fe1b1e6e8cd9a2dc0f3c9e` | FAIL |
| 166 | test_hdmadisable.smc | snes-test-roms-master/jonasquinn-test-roms/test_hdmadisable/test_hdmadisable.smc | `250dc72273582c27da301140239df25929bfb9515846910dadd2702fe0fc4daf` | PASS |
| 167 | test_hdmasync.smc | snes-test-roms-master/jonasquinn-test-roms/test_hdmasync/test_hdmasync.smc | `f3cb7de7bc1161387a128aa6575a0a397b3370173aee7b019b88e7972658ddf5` | UNVERIFIED |
| 168 | test_math.sfc | snes-test-roms-master/jonasquinn-test-roms/test_math/test_math.sfc | `62bd039bd0f8c81468b6a8d301fa4d9c9ab1c906901e3d9572e45f957fa53c1b` | FAIL |
| 169 | test_dma.smc | snes-test-roms-master/jonasquinn-test-roms/test_mdrhdma/test_dma.smc | `e7fb8ed2ca1bcb43917f5e0e052b8df10023a3de003e27ec15cf722cd2eb2ffe` | PASS |
| 170 | test_dmasync.smc | snes-test-roms-master/jonasquinn-test-roms/test_mdrhdma/test_dmasync.smc | `b62780f2063651d04684c08d16811870ddc5a85b4c39052875076e7c7ecafdc3` | PASS |
| 171 | test_dmavalid.smc | snes-test-roms-master/jonasquinn-test-roms/test_mdrhdma/test_dmavalid.smc | `9f003c13bbeffbd28054c51597e5812bb74b0b0af94eead0c9f2d7ef078a99b0` | PASS |
| 172 | test_hdma.smc | snes-test-roms-master/jonasquinn-test-roms/test_mdrhdma/test_hdma.smc | `b8f5fac11db51138eebb168331255cd5b00271c74cc47d460f7fe1a8bed50576` | UNVERIFIED |
| 173 | test_hdmasync.smc | snes-test-roms-master/jonasquinn-test-roms/test_mdrhdma/test_hdmasync.smc | `f3cb7de7bc1161387a128aa6575a0a397b3370173aee7b019b88e7972658ddf5` | UNVERIFIED |
| 174 | test_hdmatiming.smc | snes-test-roms-master/jonasquinn-test-roms/test_mdrhdma/test_hdmatiming.smc | `16e688968e48637dd4f188afa06264c679baec8da9fe1b1e6e8cd9a2dc0f3c9e` | FAIL |
| 175 | test_mdrhdma.sfc | snes-test-roms-master/jonasquinn-test-roms/test_mdrhdma/test_mdrhdma.sfc | `64235f02f506ae46c32b8cd36f9d56e2c3cbeef7b8944c15a0899008c4b3933f` | UNVERIFIED |
| 176 | test_mdrhdma.sfc | snes-test-roms-master/jonasquinn-test-roms/test_mdrhdma2/test_mdrhdma.sfc | `781a1ba0d1b0a277332d25f446407f36697b3861bcaa643be0f48c825fd5644f` | FAIL |
| 177 | test_mul.sfc | snes-test-roms-master/jonasquinn-test-roms/test_mul/test_mul.sfc | `045821d4c83e1484bdeedfbf11f349143897eb2615c4454594461c98e57e3e31` | FAIL |
| 178 | test_oam.smc | snes-test-roms-master/jonasquinn-test-roms/test_oam/test_oam.smc | `25f0daa3215e122f6746fdc8f5bf83e2fd29fa79ecc8b479b45cb5d288636505` | UNVERIFIED |
| 179 | test_hello.sfc | snes-test-roms-master/jonasquinn-test-roms/test_ppu/test_hello.sfc | `e3ecf11058c74b912114b6f6ac7e00980459176ed74602e8e635588f8fc2a9ca` | UNVERIFIED |
| 180 | test_noise.sfc | snes-test-roms-master/jonasquinn-test-roms/test_ppu/test_noise.sfc | `57b90ecb0e78d23ff409aedd32a4e0d1d1478fac5e5e6f04c8cc4b709c581ebd` | UNVERIFIED |
| 181 | Ladida_lol.sfc | snes-test-roms-master/ladida-lol/Ladida_lol.sfc | `e573d37168bd30f43ce758204d163d72a2638bfc3069eb8fac5e06bac746dbaf` | UNVERIFIED |
| 182 | ppubusact.sfc | snes-test-roms-master/lidnariq-ppu-bus-activity/ppubusact.sfc | `08fdb7580b7d7d9a6d07ddf9ec46e426ac940f581e41f84890aebf2d5d38887c` | UNVERIFIED |
| 183 | smpspeed.sfc | snes-test-roms-master/lidnariq-smp-clock-speed-measurement/smpspeed.sfc | `78c7ca086f717ec3ea87eb935c68761492a059ad2457467c07591a28a94dd56e` | UNVERIFIED |
| 184 | tellinglys.sfc | snes-test-roms-master/tepples-tellinglys/tellinglys.sfc | `a204e05181351a1ce8775976fd509f274fbc9a647607bdad70b847349941c85d` | PASS |
| 185 | demo_irqtest.smc | snes-test-roms-master/tukuyomi-bsnes-tests/demo_irqtest.smc | `043dfde410ec2d07eec6dc3737373da8102a67489146c422c02f4c1961318775` | FAIL |
| 186 | demo_mode3.smc | snes-test-roms-master/tukuyomi-bsnes-tests/demo_mode3.smc | `452f7c2b1af59127317ad392ba5b5f357f80001951aa035a28f1373b1611d79b` | UNVERIFIED |
| 187 | demo_nmitest.smc | snes-test-roms-master/tukuyomi-bsnes-tests/demo_nmitest.smc | `835786f30392596bf8b2f51cedcbbba1836a7c5cc612b0eb077f8aa82d9281a3` | PASS |
| 188 | test_irq.smc | snes-test-roms-master/tukuyomi-bsnes-tests/test_irq.smc | `50e34d80264eab957222fe224322e7c143ebd617049576c64a9c61fcc9a80e4b` | PASS |
| 189 | test_irq4200.smc | snes-test-roms-master/tukuyomi-bsnes-tests/test_irq4200.smc | `71ee7336cfb7ee393b4ce36d0ca01e5c5e869cf8044aa5017987cc3a166f47a1` | PASS |
| 190 | test_nmi.smc | snes-test-roms-master/tukuyomi-bsnes-tests/test_nmi.smc | `f6416e0e8207ead3ceb3044e6505af2bc040b62e8f3724bcf1547f020df9ebcc` | PASS |
| 191 | hdma-2100-glitch-2ch-0a.sfc | snes-test-roms-master/undisbeliever-inidisp/hdma-2100-glitch-2ch-0a.sfc | `f017025218801ca4bd1ee4369c88921a48678130ef3bf54e15788bd2814f1074` | PASS |
| 192 | hdma-2100-glitch-2ch-81.sfc | snes-test-roms-master/undisbeliever-inidisp/hdma-2100-glitch-2ch-81.sfc | `3c9636f8443b4754488487bf60bd209240268d7d9450b7644170ac150fc3bc52` | UNVERIFIED |
| 193 | hdma-2100-glitch.sfc | snes-test-roms-master/undisbeliever-inidisp/hdma-2100-glitch.sfc | `f9d889e52607a6eddddb1b8507e255cea076a212dbb826ebdf9ca4df492260d1` | UNVERIFIED |
| 194 | hdma-21ff-2100-0f-glitch.sfc | snes-test-roms-master/undisbeliever-inidisp/hdma-21ff-2100-0f-glitch.sfc | `bed2af8e64d12a0b93cca396515612f8a9ef46cb24a13b01dad144937d45e0ca` | UNVERIFIED |
| 195 | hdma-21ff-2100-glitch.sfc | snes-test-roms-master/undisbeliever-inidisp/hdma-21ff-2100-glitch.sfc | `ecc9d7aa558cbf34989698179d28cad4510e17905324fed5e27e673253f4d69e` | UNVERIFIED |
| 196 | hdma-21ff-glitch.sfc | snes-test-roms-master/undisbeliever-inidisp/hdma-21ff-glitch.sfc | `d9b6111d66e7ad5b6475417d203240b47fc14248f0a16c51d472426aff8e787a` | PASS |
| 197 | hdmaen_latch_test.sfc | snes-test-roms-master/undisbeliever-inidisp/hdmaen_latch_test.sfc | `196a9ba7885073c9ce7210bc3de35fc82c824554c94742ff6c66816e5ff9ee2b` | UNVERIFIED |
| 198 | hdmaen_latch_test_2.sfc | snes-test-roms-master/undisbeliever-inidisp/hdmaen_latch_test_2.sfc | `047cda002127b3770a3915ebd7c1779ea0b68365d4afc0d555ca533674b73121` | UNVERIFIED |
| 199 | inidisp_brightness_delay.sfc | snes-test-roms-master/undisbeliever-inidisp/inidisp_brightness_delay.sfc | `3b396f4979f01ac68ffc9ea24c7417fdbd9406b49fccc6d35bf95353fc587a55` | UNVERIFIED |
| 200 | inidisp_d7_glitch_test.sfc | snes-test-roms-master/undisbeliever-inidisp/inidisp_d7_glitch_test.sfc | `bfa2eab7ac8d7bb9792028f6a4b4520f668944ec35dd9f7940df6fc37fb77766` | FAIL |
| 201 | inidisp_enable_display_mid_frame.sfc | snes-test-roms-master/undisbeliever-inidisp/inidisp_enable_display_mid_frame.sfc | `c8568e7f7ac13f94503cf0b3d67f623fbc216f7ae9c25c6169ee56219bc1e747` | UNVERIFIED |
| 202 | inidisp_forgot_to_force_blank.sfc | snes-test-roms-master/undisbeliever-inidisp/inidisp_forgot_to_force_blank.sfc | `140223df9a1ea7558cadafbd1d4ca48acefc1112b82998624f681c82b33d55d0` | UNVERIFIED |
| 203 | inidisp_hammer_0f.sfc | snes-test-roms-master/undisbeliever-inidisp/inidisp_hammer_0f.sfc | `10991b6449606140d1715443c3d6d388d98a137723b0267a696c188710ed4e89` | FAIL |
| 204 | inidisp_hammer_0f00.sfc | snes-test-roms-master/undisbeliever-inidisp/inidisp_hammer_0f00.sfc | `316745d7fc1474b32f4e0eab7e85f4ca1d35b357df6d24356365ab00d5de3f6b` | FAIL |
| 205 | inidisp_hammer_0f0f.sfc | snes-test-roms-master/undisbeliever-inidisp/inidisp_hammer_0f0f.sfc | `8a997ac38bf43273d4794901aa1c9799dd5bce8021db242356884b02a37bb7f8` | PASS |
| 206 | inidisp_hammer_0f8f.sfc | snes-test-roms-master/undisbeliever-inidisp/inidisp_hammer_0f8f.sfc | `42b2307b15271bb581cc8bc8926db1f0d3b71f07517304a61d2fda7450d46911` | FAIL |
| 207 | inidisp_hammer_0f8f_fast.sfc | snes-test-roms-master/undisbeliever-inidisp/inidisp_hammer_0f8f_fast.sfc | `7a11766b4023eb9531c728dffd68e7a452d9962c5bdb33339c6b68778d45f4b4` | UNVERIFIED |
| 208 | inidisp_hammer_0f_long.sfc | snes-test-roms-master/undisbeliever-inidisp/inidisp_hammer_0f_long.sfc | `41b4cecbdb5e08cd55dad26343029edd815c49a9a8cec792ecbab3ae2cc715a8` | FAIL |
| 209 | inidisp_hammer_8f0f.sfc | snes-test-roms-master/undisbeliever-inidisp/inidisp_hammer_8f0f.sfc | `1c5c3c43aa6677c9163249b7df12ee665186eb53732b9d49c4814ea8b63bdd2b` | FAIL |
| 210 | scpu-a-dma-bug-1.sfc | snes-test-roms-master/undisbeliever-inidisp/scpu-a-dma-bug-1.sfc | `e9ca995e598625fdb3183969e260b048663b080d9fc3eeafeae83da244e507ba` | UNVERIFIED |
| 211 | scpu-a-dma-bug-2.sfc | snes-test-roms-master/undisbeliever-inidisp/scpu-a-dma-bug-2.sfc | `e8a1a38239219f3dc2f93b9f30d08da0afd8bd8f4436d9c7e784d5ee8a3fe57f` | UNVERIFIED |
| 212 | scpu-a-dma-bug-3.sfc | snes-test-roms-master/undisbeliever-inidisp/scpu-a-dma-bug-3.sfc | `77b6bf4c0b227a3de847c9f3894352ab34833226cbee0164989b87f1e66f3981` | UNVERIFIED |
| 213 | scpu-a-dma-bug-5.sfc | snes-test-roms-master/undisbeliever-inidisp/scpu-a-dma-bug-5.sfc | `c98e282371a4f8f511f2da7acb1439cc665549d70e3d48c62252c6748a18738a` | UNVERIFIED |
| 214 | scpu-a-dma-bug-ch0.sfc | snes-test-roms-master/undisbeliever-inidisp/scpu-a-dma-bug-ch0.sfc | `021ba6ca3ce3fafa0971f5be53a3aa101e980774a6cabfcf922ce357eea9c4c3` | UNVERIFIED |
| 215 | scpu-a-dma-bug-fix.sfc | snes-test-roms-master/undisbeliever-inidisp/scpu-a-dma-bug-fix.sfc | `5f0d455f3eb949b7f346a7982a2a8f6b70fdc86c0d2c79d6a6b32c5725cdcb8a` | UNVERIFIED |
| 216 | scpu-a-dma-bug-fix2.sfc | snes-test-roms-master/undisbeliever-inidisp/scpu-a-dma-bug-fix2.sfc | `c96d21f22189527cfe44bdf6d0c1f26813044cab359a30f69396997775e78d26` | UNVERIFIED |
| 217 | scpu-a-dma-bug-r2.sfc | snes-test-roms-master/undisbeliever-inidisp/scpu-a-dma-bug-r2.sfc | `d40e29d683524e90fbb49681665216cced3b8acf684886998fe906def5d86523` | UNVERIFIED |
| 218 | scpu-a-dma-bug-strange.sfc | snes-test-roms-master/undisbeliever-inidisp/scpu-a-dma-bug-strange.sfc | `a11117c99363f5fec3339bce225340d5441a901bdcb2252fa2ede94c810f675e` | UNVERIFIED |
| 219 | scpu-a-dma-bug-two-regs.sfc | snes-test-roms-master/undisbeliever-inidisp/scpu-a-dma-bug-two-regs.sfc | `4d1968cfd14acf253e24114b857ca0855749f493e1ebe2169ac04f528f1082eb` | UNVERIFIED |
