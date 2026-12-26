#!/usr/bin/env python3
"""Offline structural sanity check; does not replace make test."""
from pathlib import Path
import re

root = Path(__file__).resolve().parents[1]
SECTIONS = ['1-1', '1-2', '1-3', '2-1', '2-2', '2-3', '3-1', '3-2', '4-1', '4-2', '4-3', '4-4',
            '5-1', '6-1', '6-2', '6-3', '7-1', '7-2', '8-1', '9-1']
pages = sorted(p.stem for p in (root / 'docs/content/corso').glob('[0-9]-[0-9].md'))
assert pages == sorted(SECTIONS), f'section pages: expected {SECTIONS}, found {pages}'
summary = (root / 'docs/content/SUMMARY.md').read_text()
for s in SECTIONS:
    assert f'corso/{s}.md' in summary, f'{s} missing from SUMMARY.md'
    page = (root / f'docs/content/corso/{s}.md').read_text()
    assert page.count('!!! note "Che cosa serve sapere"') == 1, f'{s}: no prerequisites box'
    assert '\n## In breve\n' in page.split('\n## Esercizi\n')[0], f'{s}: no recap before the exercises'
labs = [d for d in (root / 'labs').iterdir() if d.is_dir()]
for d in labs:
    assert (d / 'README.md').exists() and list(d.glob('*.c')) and list(d.glob('windows/*.c')) or d.name == 'c-basics', d
# Every `--8<-- "file:name"` include in the docs must point to an existing snippet.
for md in (root / 'docs/content').rglob('*.md'):
    for path, name in re.findall(r'--8<-- "([^":]+)(?::([\w-]+))?"', md.read_text()):
        src = root / path
        assert src.exists(), f'{md.name}: {path} does not exist'
        if name:
            assert f'--8<-- [start:{name}]' in src.read_text(), f'{md.name}: no snippet {name} in {path}'
# House style: headers use #pragma once and every typedef ends in _t.
for src in [p for d in ('lib', 'labs', 'tests', 'tools') for p in (root / d).rglob('*.[ch]')]:
    code = src.read_text()
    assert src.suffix == '.c' or '#pragma once' in code, f'{src}: no #pragma once'
    for name in re.findall(r'^typedef\b(?:[^;{]|\{[^}]*\})*?(\w+);', code, re.M):
        assert name.endswith('_t'), f'{src}: typedef {name} does not end in _t'
# An indented `!!!`/`???` box renders only inside another box: inside a list item it would show as plain text.
box = re.compile(r'^( *)(!!!|\?\?\?)')
for md in (root / 'docs/content').rglob('*.md'):
    lines, fence = md.read_text().split('\n'), False
    for i, line in enumerate(lines):
        if line.lstrip().startswith('```'):
            fence = not fence
        m = None if fence else box.match(line)
        if m and m.group(1):
            depth = len(m.group(1))
            parent = next(l for l in reversed(lines[:i]) if l.strip() and len(l) - len(l.lstrip()) < depth)
            assert box.match(parent), f'{md.name}:{i + 1}: box nested in a non-box line: {parent.strip()[:40]}'
print(f'Structure OK: {len(SECTIONS)} sections, {len(labs)} labs')
