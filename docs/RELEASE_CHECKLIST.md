# Native Ubuntu v0.3.2 release-candidate checklist

- Verify CP046 parent, clean CP047 source, exact 986-entry game and 219-entry diagnostic ledgers, branding and version 0.3.2; retain frozen historical reports.
- Run the 22 ROM-free CTests, desktop Xvfb smoke, native installation/package staging and source audit. See [CP047 summary](CP047_SUMMARY.md) for actual local coverage.
- On Ubuntu 24.04 CI, build primary SDL2 and optional X11/GTK3 frontends and static/shared core, run CTests and desktop smoke, validate package metadata, source archive and SHA-256 manifest.
- Main-only workflow: manual dispatch with `publish` defaulting to false, or the explicitly authorized CP047 release commit changing the release workflow with the exact message `Release CipherSNES v0.3.2 (CP047)`. Ordinary pushes cannot publish. Explicit user authorization is required before any GitHub modification or publication. The workflow refuses to replace existing tags/releases. Prerelease remains the conservative distribution choice because unresolved hardware and verification remain.
- Publish only the clean release export, never the private checkpoint. Exclude ROMs, firmware, private saves, raw captures, internal handoffs and build products. Keep current/frozen ledgers and historical summaries public; full historical evidence private.
- Physical Ubuntu desktop/audio/controller testing, optional local GTK build (if dependencies unavailable), and full ROM sweeps remain separate gates.
