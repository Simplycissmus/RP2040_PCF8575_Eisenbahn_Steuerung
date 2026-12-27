"""Check the public V2.4 wiring guide and component list against the KiCad fixture."""
from pathlib import Path
import hashlib
import json
import re
import runpy
import sys

# Reuse the installed board's verified firmware mapping, but never rewrite it here.
write = sys.argv[1:] == ['--write-wiring']
assert write or len(sys.argv) == 1
sys.argv = [sys.argv[0]]
rom = runpy.run_path('test/layout.py')
study = runpy.run_path('test/v24.py')
folder = Path('hardware/v2.4')
for path, sha in json.loads((folder / 'validation.json').read_text())['sha256'].items():
    assert hashlib.sha256((folder / path).read_bytes()).hexdigest() == sha, path

signals = {}
for s in rom['config']['signals']:
    net = s['name'].replace('R_W', 'W').replace('↑', '_UP').replace('→', '_STR')
    mode = ('key' if s['direction'] == 'input' else 'light') if s['activeLow'] else 'drive'
    assert mode != 'drive' or s['direction'] == 'output'
    signals[net] = f"{mode} · {rom['targets'][net]}"
other = {'+3V3': 'output only', 'GND': 'return', 'J2A_RAW': '5 V input only',
         'W11_UP': 'reserve · U3 · GPIO14', 'W11_STR': 'reserve · U3 · GPIO21',
         'NC': 'leave open'}

lines = ['# V2.4 cable map', '',
         '**Unbuilt.** [Read the limits first](BUILD.md). [Back to the study](README.md).', '',
         'Look down on the component side with USB-C to the right and the antenna notch at the bottom. '
         'Each table follows the holes from top to bottom. On double sockets pin 1 is at the top right. '
         'J7 is turned around. A detached cable viewed from its wire side can be mirrored. '
         'Check continuity to the numbered pads with all power removed.', '',
         '![Component-side orientation](../../webapp/carrier-v24-bare.png)', '',
         '- **key** — active low, dry contact to common ground. Never inject a voltage.',
         '- **light** — active low. Use a verified external indicator circuit with current limiting.',
         '- **drive** — active high logic into an external fail-safe driver only.',
         '- **reserve** — unused by the application. Leave open.',
         '- **return** — shared logic ground. Wire the J4 return to J5 pad 2. Reference J3 receivers to J2 pad 4.', '']
seen = []
for ref, title in [('J1','Reserve and mode lights'), ('J2','J2a · Power, socket omitted. Solder a fixed lead'), ('J3','J3b · Relay logic'),
                   ('J4','Stop keys'), ('J5','Stop lights and keys'), ('J6','Turnout logic'),
                   ('J7','J_BRK · Auxiliary')]:
    at, layer, pads = study['new'][ref]
    assert layer == 'F.Cu'
    angle = float(at.split()[2]) if len(at.split()) == 3 else 0
    assert angle in (0, 180)
    rows = {}
    for pin, geometry, raw in pads:
        x, y = map(float, geometry[1].split()[:2])
        if angle == 180:
            x, y = -x, -y
        assert geometry[3] == '1'
        net = 'NC' if raw.startswith('unconnected-') else raw.lstrip('/')
        if net in signals:
            seen.append(net)
        description = signals[net] if net in signals else other[net]
        rows.setdefault(y, []).append((x, int(pin), f'**{pin}** `{net}` · {description}'))
    double = ref in {'J1','J4','J5','J6'}
    lines += [f'## {ref} · {title}', '',
              '| Left | Right |' if double else '| Single row |',
              '| --- | --- |' if double else '| --- |']
    for i, y in enumerate(sorted(rows)):
        row = sorted(rows[y])
        order = [2*i+2, 2*i+1] if double else [3-i if ref == 'J7' else i+1]
        assert [n for x, n, label in row] == order
        lines.append('| ' + ' | '.join(label for x, n, label in row) + ' |')
    lines.append('')
assert sorted(seen) == sorted(signals)
target = folder / 'WIRING.md'
guide = '\n'.join(lines)
if write:
    target.write_text(guide)
assert target.read_text() == guide, 'Run python3 test/rebuild_guide.py --write-wiring'
print('Checked all 79 J1–J7 contacts against the board and all 61 firmware signals.')

# The Markdown list is a selection guide, not an assembly upload.
parts = {}
for fp in study['pcb'].split('\n\t(footprint "')[1:]:
    props = dict(re.findall(r'\(property "([^"]+)" "([^"]*)"', fp.split('\n\t)')[0]))
    parts[props['Reference']] = props
found = set()
for row in (folder / 'BUILD.md').read_text().splitlines():
    if not re.match(r'^\| [0-9]+ \|', row):
        continue
    qty, refs, value, side, candidate = (c.strip() for c in row.split('|')[1:6])
    assert int(qty) == len(refs.split()), row
    for ref in refs.split():
        assert ref not in found
        found.add(ref)
        assert ' '.join(parts[ref]['Value'].split()) == value, ref
        assert (side == 'back') == (study['new'][ref][1] == 'B.Cu'), ref
        assert candidate and candidate == parts[ref]['MPN'], ref
assert found == set(parts) - {'JP1','MH1','MH2','MH3',*(f'TP{i}' for i in range(1,11))}
assert len(found) == 63
print('Checked 63 component positions including vacant J2, side, values and existing manufacturer codes.')
