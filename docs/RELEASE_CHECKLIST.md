# Native Ubuntu v0.2 prerelease checklist

- Verify branding, current ledgers and release version.
- Build primary SDL2 and optional X11/GTK3 launchers and static/shared core on Ubuntu 24.04.
- Run all six synthetic CTest regressions and SDL event smoke in Xvfb with dummy audio.
- Stage native installation, generate a Linux x86-64 `.deb`, source archive and SHA-256 manifest.
- Publish only a GitHub **prerelease** after successful workflow validation. Do not replace an existing tag or release.
- No ROMs, firmware, private saves, screenshots or development build products in release assets.
- Real Ubuntu desktop/audio/gamepad validation and a full post-fix ROM sweep remain outstanding. Current verdicts are targeted retests plus carry-forward evidence.
