# Verification evidence and distribution policy

The v0.3.2 candidate is based on CP046 core behavior. Current reports and CSV ledgers list 986 game entries (965/3/18) and 219 diagnostic entries (130/24/65). They retain earlier observations, exact SHA-256 identities and scope of targeted tests; they are not a fresh full post-fix sweep. The twenty-two ROM-free CTests are separate from the diagnostic register.

The complete development checkpoint preserves frozen reports, historical evidence, original traces and intermediate ledgers. The clean release tree retains the current/frozen name/hash/status reports, current CSV/queues, selected text replay schedules and summaries, and all source needed to build and exercise the regression suite. Historical references to omitted raw logs/captures describe original private archive paths. The private archive is not the public release tree.

No commercial game ROMs, external diagnostic binaries, firmware, saves, game captures or development build products are distributed. User-authorized firmware and test collections are supplied separately. See [release checklist](RELEASE_CHECKLIST.md) and [verification history](VERIFICATION_HISTORY.md).

[CP035 verification record](cp035_verification/VERIFICATION.txt) documents the fresh local Release build, eleven CTests, desktop event smoke and package staging. Ubuntu workflow and physical testing remain distinct gates.

[CP036 frontend verification record](cp036_verification/VERIFICATION.txt) documents the new desktop tests and exact hardware-core hash preservation. No new game or diagnostic verdicts.

[CP047 release preparation](CP047_SUMMARY.md) records the current clean export and local validation. The current exact CSV ledgers are in `cp046_verification/`; the commercial unresolved queues retain CP034 identities.
