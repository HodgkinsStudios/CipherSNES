#!/usr/bin/env python3
"""Fail CI if any required CipherSNES v0.3 artwork or release markers are stale."""
import pathlib
import re
import struct

ROOT = pathlib.Path(__file__).resolve().parent.parent
ASSETS = ROOT / 'assets'
master = (ASSETS / 'CipherSNES_icon.png').read_bytes()
assert master[:8] == b'\x89PNG\r\n\x1a\n', 'Missing new main PNG'
w, h = struct.unpack('>II', master[16:24])
assert w == h and w >= 512, 'Invalid master artwork dimensions'
scaled = (ASSETS / 'CipherSNES_icon_256.png').read_bytes()
assert scaled[:8] == master[:8] and struct.unpack('>II', scaled[16:24]) == (256, 256)
ppm = (ASSETS / 'CipherSNES_about.ppm').read_bytes()
assert ppm.startswith(b'P6\n176 176\n255\n') and len(ppm) > 92000
assert not (ASSETS / 'CipherSNES_about_screen.png').exists(), 'Stale old-brand screenshot retained'
cmake = (ROOT / 'CMakeLists.txt').read_text()
assert 'project(CipherSNES VERSION 0.3.1 ' in cmake
assert 'assets/CipherSNES_icon_256.png' in (ROOT / 'README.md').read_text()
print('CipherSNES Linux branding resources: PASS')
