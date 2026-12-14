#!/usr/bin/env bash
set -euo pipefail
build=${1:?build directory required}
root=$(mktemp -d)
trap 'rm -rf "$root"' EXIT
chmod 0755 "$root"
mkdir -p dist "$root/DEBIAN" "$root/usr/share/doc/ciphersnes"
DESTDIR="$root" cmake --install "$build" --prefix /usr
rm -rf "$root/usr/include" "$root/usr/lib" "$root/usr/lib64"
rm -f "$root/usr/bin/CipherSNES-X11" "$root/usr/bin/CipherSNES-NativePicker" "$root/usr/bin/CipherSNES-GTK"
install -m644 LICENSE "$root/usr/share/doc/ciphersnes/copyright"
install -m644 THIRD_PARTY_NOTICES.md "$root/usr/share/doc/ciphersnes/THIRD_PARTY_NOTICES.md"
for component in ciphernes_ui ciphersms_ui; do
  install -m644 "third_party/$component/LICENSE" "$root/usr/share/doc/ciphersnes/LICENSE-$component"
done
install -m644 docs/RELEASE_NOTES_v0.3.2.md "$root/usr/share/doc/ciphersnes/README.md"
cat > "$root/DEBIAN/control" <<CONTROL
Package: ciphersnes
Version: 0.3.2
Architecture: amd64
Maintainer: HodgkinsStudios
Depends: libc6, libstdc++6, libgcc-s1, libarchive13t64, libsdl2-2.0-0, libgtk-3-0t64
Section: games
Priority: optional
Description: CipherSNES Super Nintendo emulator (v0.3.2 prerelease)
 Native Linux SDL2 desktop emulator. Cartridge ROMs and firmware not included.
CONTROL
test "$(dpkg --print-architecture)" = amd64
test -x "$root/usr/bin/CipherSNES"
dpkg-deb --root-owner-group --build "$root" dist/CipherSNES-0.3.2-ubuntu24.04-amd64.deb
dpkg-deb --info dist/CipherSNES-0.3.2-ubuntu24.04-amd64.deb
