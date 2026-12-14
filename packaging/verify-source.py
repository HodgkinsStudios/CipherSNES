#!/usr/bin/env python3
"""Audit the public release tree. Run on the clean export, or on Git-tracked paths in CI."""
import argparse
import pathlib
import re
import subprocess
from urllib.parse import unquote

ROOT = pathlib.Path(__file__).resolve().parents[1]
ROOT_FILES = {'.gitignore', 'CHANGELOG.md', 'CMakeLists.txt', 'CONTRIBUTING.md',
              'CipherSNES.cbp', 'LICENSE', 'Makefile', 'README.md',
              'RUN_CipherSNES.sh', 'THIRD_PARTY_NOTICES.md'}
PUBLIC_DOCS = {'ACCURACY_CURRENT.md', 'ACCURACY_STATUS.md', 'COMPATIBILITY_CURRENT.md',
               'COMPATIBILITY_STATUS.md', 'DEVELOPER_GUIDE.md', 'HISTORICAL_ACCURACY_CP70.md',
               'PLATFORMS.md', 'POWERFEST_BOARD.md', 'ST010_BOARD.md', 'XBAND_BOARD.md',
               'RELEASE_CHECKLIST.md', 'RELEASE_EVIDENCE.md', 'RELEASE_NOTES_v0.2.md',
               'RELEASE_NOTES_v0.3.md', 'RELEASE_NOTES_v0.3.1.md', 'RELEASE_NOTES_v0.3.2.md', 'HARDWARE_COMPLETENESS.md', 'UI_UPGRADE_CP036.md', 'UI_UPGRADE_CP010.md', 'README.md', 'USER_GUIDE.md',
               'VERIFICATION_HISTORY.md', 'PROBLEM_ROMS.md'}
PUBLIC_EVIDENCE = {
    'docs/baseline/TEST_ROM_BASELINE.csv', 'docs/baseline/TEST_ROM_BASELINE.json',
    'docs/baseline/SUMMARY.json', 'docs/baseline/evidence/ORACLE_OBSERVATIONS.json',
    'docs/game_sweep/GAME_COMPATIBILITY_PROGRESS.csv', 'docs/game_sweep/GAME_ROMSET_INVENTORY.csv',
    'docs/game_sweep/CP009_FROZEN_GAME_COMPATIBILITY_BASELINE.csv',
    'docs/cp032_verification/powerfest_input_2142.txt', 'docs/cp032_verification/powerfest_comparison.txt',
    'docs/cp034_verification/ACCURACY_CURRENT.csv', 'docs/cp034_verification/COMPATIBILITY_CURRENT.csv',
    'docs/cp034_verification/FAIL_QUEUE.json', 'docs/cp034_verification/RETEST_UNRESOLVED.json',
    'docs/cp034_verification/RUN_SCOPE.txt',
    'docs/cp046_verification/ACCURACY_CURRENT.csv', 'docs/cp046_verification/COMPATIBILITY_CURRENT.csv',
    'docs/cp047_verification/VERIFICATION.txt',
    'docs/cp035_verification/VERIFICATION.txt', 'docs/cp036_verification/VERIFICATION.txt',
}

UI_ASSETS = {
    "assets/screenshots/preferences-light.png",
    "assets/screenshots/preferences-dark.png",
    "assets/screenshots/controller-small.png",
}

def allowed(path):
    p = pathlib.PurePosixPath(path)
    if path in ROOT_FILES or path in PUBLIC_EVIDENCE or path in UI_ASSETS:
        return True
    if len(p.parts) == 2 and p.parts[0] == 'docs':
        return p.name in PUBLIC_DOCS or bool(re.fullmatch(r'CP\d{3}_(?:ACCURACY_ARCHIVE|COMPATIBILITY_ARCHIVE|SUMMARY|CX4|CONTROLLER_ST010)\.md', p.name)) and p.name not in {'CP035_SUMMARY.md','CP036_SUMMARY.md'}
    if p.parts[0] in ('src', 'include', 'tests'):
        return p.suffix in {'.cpp', '.hpp', '.h', '.py'}
    if p.parts[0] == 'tools':
        return p.name in {'diagnostic_probe.cpp'}
    if p.parts[0] == 'packaging':
        return p.suffix in {'.py', '.sh', '.xml', '.desktop'}
    if p.parts[0] == 'assets':
        return p.name in {'CipherSNES_icon.png', 'CipherSNES_icon_256.png', 'CipherSNES_about.ppm', 'README.md'}
    if p.parts[0] == 'third_party':
        return p.name == 'LICENSE' and p.parts[1] in {'ciphernes_ui', 'ciphersms_ui'}
    if p.parts[:2] == ('.github', 'workflows'):
        return p.name in {'linux-ci.yml', 'release-0.3.2.yml'}
    return False


def audit(root, paths):
    paths = set(paths)
    extra = sorted(p for p in paths if not allowed(p))
    assert not extra, f'Non-release files: {extra}'
    required = ROOT_FILES | PUBLIC_EVIDENCE | UI_ASSETS | {f'docs/{x}' for x in PUBLIC_DOCS} | {
        '.github/workflows/linux-ci.yml', '.github/workflows/release-0.3.2.yml',
        'assets/CipherSNES_icon.png', 'assets/CipherSNES_icon_256.png', 'assets/CipherSNES_about.ppm',
        'tools/diagnostic_probe.cpp', 'packaging/package-release.sh', 'packaging/verify-release.py',
        'third_party/ciphernes_ui/LICENSE', 'third_party/ciphersms_ui/LICENSE',
    }
    assert required <= paths, f'Missing release files: {sorted(required - paths)}'
    for name in paths:
        p = root / name
        assert p.is_file() and not p.is_symlink(), f'Not a regular file: {name}'
        with p.open('rb') as f:
            magic = f.read(8)
        assert not magic.startswith((b'\x7fELF', b'!<arch>\n', b'!<thin>\n', b'PK\x03\x04')), f'Unexpected binary/archive: {name}'
    # All active Markdown local links must resolve. Historic archive paths can refer to private evidence.
    active = ['README.md', 'CONTRIBUTING.md', 'THIRD_PARTY_NOTICES.md'] + [f'docs/{x}' for x in PUBLIC_DOCS]
    for name in active:
        # Frozen baseline and original historical UI reports retain original archive references.
        if name.endswith(('ACCURACY_STATUS.md', 'COMPATIBILITY_STATUS.md', 'HISTORICAL_ACCURACY_CP70.md', 'UI_UPGRADE_CP010.md')):
            continue
        p = root / name
        for target in re.findall(r'\]\(([^)]+)\)', p.read_text()):
            if '://' in target or target.startswith(('#', 'mailto:')):
                continue
            rel = unquote(target.split('#', 1)[0])
            assert (p.parent / rel).exists(), f'Broken active documentation link: {name}: {target}'
    print(f'Public source audit: PASS ({len(paths)} files, no raw captures, builds, ROMs, firmware or internal checkpoint files)')

if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--tracked', action='store_true', help='audit Git-tracked paths (CI)')
    args = parser.parse_args()
    if args.tracked:
        paths = subprocess.check_output(['git', 'ls-files', '-z'], cwd=ROOT).decode().strip('\0').split('\0')
    else:
        paths = [p.relative_to(ROOT).as_posix() for p in ROOT.rglob('*') if p.is_file() and '.git' not in p.parts]
    audit(ROOT, paths)
