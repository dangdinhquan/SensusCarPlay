"""Prepares a GitHub release for the current version in spappstore.json.

usage: release_notes.py <notes file>
Prints version, package and prerelease as key=value lines, for GITHUB_OUTPUT.
Stops when README.md has no section for the version, or the package is not the one in the index.
"""
import hashlib
import json
import re
import sys
from pathlib import Path

app = json.loads(Path('spappstore.json').read_text(encoding='utf-8'))['apps'][0]
version, package = app['version'], Path(app['url'])
if not re.fullmatch(r'\d+\.\d+(?:\.\d+)?(-[a-z0-9.]+)?', version):
    sys.exit(f'unexpected version: {version!r}')
if not re.fullmatch(r'packages/[\w.-]+\.zip', app['url']):
    sys.exit(f'unexpected package: {app["url"]!r}')
if hashlib.sha256(package.read_bytes()).hexdigest() != app['sha256']:
    sys.exit(f'{package} does not match its sha256 in spappstore.json')

section = re.search(rf'^## {re.escape(version)}(?: • ([^\n]+))?\n(.*?)(?=^## |^Source code: |\Z)',
                    Path('README.md').read_text(encoding='utf-8'), re.M | re.S)
if not section or not section[2].strip():
    sys.exit(f'README.md has no notes for {version}')
title, body = section[1], section[2].strip()
notes = (f'## {title}\n\n' if title else '') + body + (
    '\n\n## Install\n\nIn Homebrew on the car, add `klusekP/SensusCarPlay`. The attached package is the same one. '
    'For Volvo Sensus IHU 3.2 only.\n')
Path(sys.argv[1]).write_text(notes, encoding='utf-8')
print(f'version={version}\npackage={package}\nprerelease={str("-" in version).lower()}')
