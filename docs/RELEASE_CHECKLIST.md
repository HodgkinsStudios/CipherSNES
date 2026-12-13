# Native Ubuntu v0.3.1 release-candidate checklist

- Verify CP035 parent and CP036 source archive, current 986-entry game and 219-entry diagnostic ledgers, branding and version 0.3.1. Keep frozen reports unchanged.
- Build primary SDL2 and optional X11/GTK3 launchers and static/shared core on Ubuntu 24.04.
- Run all twelve ROM-free CTest regressions and SDL event smoke in Xvfb with dummy audio.
- Stage native installation, generate the Ubuntu amd64 `.deb`, clean source archive and SHA-256 manifest. Verify package metadata, license notices and checksums.
- Publish only after explicit user authorization and successful validation. The v0.3.1 workflow runs for the explicit maintainer-authorized release commit `Release CipherSNES v0.3.1 (CP037)` on main when its workflow file changes. Manual dispatch remains available with `publish` defaulting to false; select true only to authorize publication. It never replaces an existing tag or release. The prepared choice is a prerelease because unresolved hardware and testing remain.
- Clean release tree must exclude raw checkpoint captures/logs, internal handoff files, ROMs, firmware, private saves and build products. Keep complete private evidence in Drive checkpoints, and current/frozen ledgers in public source.
- Real Ubuntu desktop/audio/gamepad validation and full post-fix game/diagnostic sweeps remain outstanding. Current verdicts are targeted retests plus carry-forward evidence.
