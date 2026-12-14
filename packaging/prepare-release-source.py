#!/usr/bin/env python3
"""Export the allowlisted public tree from a full development checkpoint into an empty directory."""
import argparse
import importlib.util
import pathlib
import shutil
import sys
sys.dont_write_bytecode = True
root = pathlib.Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location('audit', root / 'packaging/verify-source.py')
audit = importlib.util.module_from_spec(spec)
spec.loader.exec_module(audit)
parser = argparse.ArgumentParser()
parser.add_argument('destination', type=pathlib.Path)
args = parser.parse_args()
dest = args.destination.resolve()
if dest == root or root in dest.parents:
    parser.error('destination must be outside the development source')
if dest.exists() and (not dest.is_dir() or any(dest.iterdir())):
    parser.error('destination must be empty')
dest.mkdir(parents=True, exist_ok=True)
paths = []
for src in sorted(root.rglob('*')):
    if not src.is_file() or src.is_symlink():
        continue
    rel = src.relative_to(root).as_posix()
    if not audit.allowed(rel):
        continue
    target = dest / rel
    target.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(src, target)
    paths.append(rel)
# Private checkpoint originals remain untouched; convert omitted historical image links in public derivatives to archive references.
import re
for p in dest.glob('docs/CP*.md'):
    before = p.read_text()
    def replace(m):
        label, target = m.group(1), m.group(2)
        if '://' in target or target.startswith('#') or (p.parent / target.split('#', 1)[0]).exists():
            return m.group(0)
        return f'{label} (private archive: `{target}`)'
    after = re.sub(r'\[([^\]]+)\]\(([^)]+)\)', replace, before)
    if before != after:
        p.write_text(after)
# Avoid exposing private Drive file/folder identifiers in public derivatives; originals remain frozen.
for p in dest.glob('docs/*.md'):
    before = p.read_text()
    after = re.sub(r'\[([^\]]+)\]\(https://drive\.google\.com/[^)]+\)', r'\1 (private checkpoint)', before)
    after = re.sub(r'https://drive\.google\.com/[^\s<>)]+', '[private Drive reference]', after)
    if after != before:
        p.write_text(after)
audit.audit(dest, paths)
