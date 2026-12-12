# CP001 — Ubuntu-only source and initial baseline

- New NEXT numbering begins at CP001; the legacy `checkpoint.num` remains unmodified as provenance. Source version remains 0.1.0.
- Removed Windows temporary file implementation, Windows resources, macOS bundle configuration/assets, AppImage/Flatpak manifests and packaging scripts, alternate platform release/portability workflows and active support claims. Retained Linux CI, X11, native picker, GTK/SDL2 optional, Make, CMake, Code::Blocks, Linux desktop metadata and artwork.
- Build and synthetic smoke passed on Debian Linux 13; native staged install and branding check passed. GTK configure blocked by missing development dependencies. No interactive desktop verification. Backend and public headers unchanged (recursive diff empty). No GitHub calls or commercial ROM testing.
- Full initial 219-entry baseline plus targeted reruns. 82 PASS / 8 FAIL / 129 UNVERIFIED (190 unique hashes). Test ROMs, raw memory dumps and firmware are not packaged; evidence PNGs and marker extracts are included. Historical counts kept separate.
- Timestamped folder created: https://drive.google.com/drive/folders/1yzJIleiE6yZi79jo9jLKLCaTxD2LsI15. External manifest identifies final archive SHA-256; no self-referential archive hash inside the archive.
