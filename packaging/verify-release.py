#!/usr/bin/env python3
import csv, collections, pathlib, re
root=pathlib.Path(__file__).resolve().parents[1]
for name,total,expected in [('ACCURACY',219,{'PASS':122,'FAIL':31,'UNVERIFIED':66}),('COMPATIBILITY',986,{'PASS':778,'FAIL':2,'UNVERIFIED':206})]:
    p=root/'docs/cp014_verification'/f'{name}_CURRENT.csv'
    rows=list(csv.DictReader(p.open(newline='')))
    assert len(rows)==total and collections.Counter(r['status'] for r in rows)==expected
    assert all(re.fullmatch(r'[0-9a-f]{64}',r['sha256']) for r in rows)
    report=(root/'docs'/f'{name}_CURRENT.md').read_text()
    assert 'Version 0.2.0 prerelease' in report
    for r in rows: assert r['sha256'] in report
    print(name, expected)
assert 'VERSION 0.2.0' in (root/'CMakeLists.txt').read_text()
