#!/usr/bin/env python3
"""Runs every ```demo of the docs and checks that the program really prints what the page shows, in that order.
Then checks that dimostrazioni.md lists every demo and, if materiale/ is there, every example of the teacher."""
from pathlib import Path
import re
import subprocess
import unicodedata

root = Path(__file__).resolve().parents[1]
index = (root / 'docs/content/corso/dimostrazioni.md').read_text()
count = 0


def slug(title):  # the same as slug() in docs/src/render.ts
    plain = re.sub('[\u0300-\u036f]', '', unicodedata.normalize('NFKD', title))
    return re.sub(r'[-\s]+', '-', re.sub(r'[^\w\s-]', '', plain, flags=re.A).strip().lower())


for md in sorted((root / 'docs/content/corso').glob('*.md')):
    for title, spec, body in re.findall(r'^### ([^\n]*)\n\n```demo ?(\S*)\n(.*?)^```$', md.read_text(), re.M | re.S):
        command = re.search(r'^\$ (.+)$', body, re.M)
        command = command[1] if command else 'build/' + re.sub(r'(\.c)?(:.*)?$', '', spec)
        subprocess.run(['make', '-s', command.split()[0]], cwd=root, check=True)
        printed = subprocess.run(command.split(), cwd=root, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                 text=True, timeout=60).stdout.splitlines()
        lines = iter(printed)
        for shown in re.findall(r'^> ?(.*)$', body, re.M):
            # {braces} mark what changes from run to run: addresses, process numbers, times.
            wanted = ''.join('.+' if p.startswith('{') else re.escape(p) for p in re.split(r'(\{[^}]*\})', shown))
            assert any(re.fullmatch(wanted, line.rstrip()) for line in lines), (
                f'{md.name}: {command}\n  shown:   {shown}\n  printed: ' + '\n           '.join(printed))
        assert f']({md.name}#{slug(title)})' in index, f'{md.name}: "{title}" is not in dimostrazioni.md'
        count += 1
    assert md.read_text().count('\n```demo') == len(re.findall(r'^### .*\n\n```demo', md.read_text(), re.M)), (
        f'{md.name}: a demo must come right after its ### title')
listed = {f'{folder}/{name}' for folder, table in re.findall(r'^### (\S+)\n(.*?)(?=^#|\Z)', index, re.M | re.S)
          for name in re.findall(r'`([^`]+)`', table)}
for source in sorted((root / 'materiale').rglob('*')):
    if source.suffix in ('.c', '.S', '.cpp') and source.stem != 'helper' and not source.name.startswith('._'):
        name = str(source.relative_to(root / 'materiale').with_suffix(''))
        assert name in listed, f'{name} is not in dimostrazioni.md'
print(f'Demos OK: {count}')
