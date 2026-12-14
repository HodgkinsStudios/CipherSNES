#!/usr/bin/env python3
"""Verify the exact release ledgers, report rows, unresolved queues and version."""
import collections
import csv
import json
import pathlib
import re
import xml.etree.ElementTree as ET

root = pathlib.Path(__file__).resolve().parents[1]
ledger_dir = root / 'docs/cp046_verification'
queue_dir = root / 'docs/cp034_verification'
expected_suites = {
    'ACCURACY': (219, {'PASS': 130, 'FAIL': 24, 'UNVERIFIED': 65}, 'id', 'name'),
    'COMPATIBILITY': (986, {'PASS': 965, 'FAIL': 3, 'UNVERIFIED': 18}, 'index', 'filename'),
}
for name, (total, expected, ident, filename) in expected_suites.items():
    with (ledger_dir / f'{name}_CURRENT.csv').open(newline='', encoding='utf-8') as f:
        rows = list(csv.DictReader(f))
    assert len(rows) == total and collections.Counter(r['status'] for r in rows) == expected, f'{name}: counts'
    assert len({r[ident] for r in rows}) == total, f'{name}: duplicate entry ID'
    assert all(re.fullmatch(r'[0-9a-f]{64}', r['sha256']) for r in rows), f'{name}: invalid SHA-256'
    report = (root / 'docs' / f'{name}_CURRENT.md').read_text()
    assert 'Version 0.3.2 release candidate' in report and 'through CP046' in report
    # Compare every table identity, original filename, previous and current verdict, not just hash presence.
    parsed = re.findall(r'^\| (\d+) \| (.*?) \| `([0-9a-f]{64})` \| (\w+) \| (\w+) \|', report, re.M)
    assert len(parsed) == total, f'{name}: report row count {len(parsed)}'
    for got, row in zip(parsed, rows):
        assert got == (row[ident], row[filename].replace('|', '&#124;'), row['sha256'], row['previous_status'], row['status']), (name, got, row[ident])
    for status, count in expected.items():
        assert f'| {status} | {count} | {count/total*100:.2f}% |' in report, f'{name}: headline {status}'
    if name == 'ACCURACY':
        assert len({r['sha256'] for r in rows if r['status'] == 'FAIL'}) == 18
    if name == 'COMPATIBILITY':
        for status, queue in [('FAIL', 'FAIL_QUEUE.json'), ('UNVERIFIED', 'RETEST_UNRESOLVED.json')]:
            assert set(json.loads((queue_dir / queue).read_text())) == {r[ident] for r in rows if r['status'] == status}
        by_id = {r[ident]: r for r in rows}
        for ident in ('592', '593'):
            assert by_id[ident]['status'] == 'PASS' and 'PASS only with all four' in by_id[ident]['evidence']
        problem = (root / 'docs/PROBLEM_ROMS.md').read_text()
        for row in rows:
            if row['status'] != 'PASS':
                assert f"| {row['index']} | {row['filename'].replace('|', '&#124;')} |" in problem
    print(name, dict(collections.Counter(r['status'] for r in rows)), f'({total} exact rows match)')

readme = (root / 'README.md').read_text()
assert '965 of 986' in readme and '97.87%' in readme and '130 / 219' in readme and '22 / 22' in readme
notes = (root / 'docs/RELEASE_NOTES_v0.3.2.md').read_text()
assert '| Games | 965 | 3 | 18 | 986 |' in notes and '| Diagnostic ROMs | 130 | 24 | 65 | 219 |' in notes
assert 'VERSION 0.3.2' in (root / 'CMakeLists.txt').read_text()
for file, marker in [('src/desktop/main.cpp','Version 0.3.2'), ('src/frontend_x11.cpp','v0.3.2'), ('src/frontend/MainWindow.cpp','"0.3.2"'), ('packaging/package-release.sh','Version: 0.3.2')]:
    assert marker in (root / file).read_text(), file
assert ET.parse(root / 'packaging/io.github.HodgkinsStudios.CipherSNES.metainfo.xml').find('./releases/release').attrib['version'] == '0.3.2'
workflow = (root / '.github/workflows/release-0.3.2.yml').read_text()
assert 'workflow_dispatch:' in workflow and 'gh release create v0.3.2' in workflow
assert '  push:' in workflow and 'paths: [\'.github/workflows/release-0.3.2.yml\']' in workflow
assert "github.event.head_commit.message == 'Release CipherSNES v0.3.2 (CP047)'" in workflow
assert "github.ref == 'refs/heads/main'" in workflow
assert 'default: false' in workflow and 'inputs.publish == true' in workflow
assert '--prerelease' in workflow and 'git ls-remote --exit-code --tags' in workflow
assert workflow.index('ctest --test-dir') < workflow.index('gh release create v0.3.2')
assert not (root / '.github/workflows/release-0.2.yml').exists()
print('Release documentation, queues, version and authorized publication gate: PASS')
