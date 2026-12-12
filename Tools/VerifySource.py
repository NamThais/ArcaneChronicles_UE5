"""Offline source/data validation. Does NOT run UnrealBuildTool, UHT or the game."""
import csv
import itertools
import json
import re
from pathlib import Path

root = Path(__file__).resolve().parents[1]
source = root / 'Source' / 'ArcaneChronicles'
project = json.loads((root / 'ArcaneChronicles.uproject').read_text())
assert project['Modules'][0]['Name'] == 'ArcaneChronicles'
assert project['EngineAssociation'] == '5.5'
assert {p['Name'] for p in project['Plugins']} >= {'Niagara', 'EnhancedInput'}
with (root / 'Tools' / 'ElementalReactions.csv').open(encoding='utf-8-sig', newline='') as f:
    rows = list(csv.DictReader(f))
assert len(rows) == 120
assert [int(r['id']) for r in rows] == list(range(1, 121))
elements = 'FIRE ICE WOODEN WATER LIGHTNING WIND EARTH LIGHT DARKNESS'.split()
expected = {sum(1 << i for i in group) for n in (2, 3) for group in itertools.combinations(range(9), n)}
actual = {int(r['mask']) for r in rows}
assert actual == expected and len(actual) == len(rows)
assert sum(int(r['tier']) == 2 for r in rows) == 36
assert sum(int(r['tier']) == 3 for r in rows) == 84
for r in rows:
    mask = sum(1 << elements.index(e.strip()) for e in r['elements'].split('+'))
    assert mask == int(r['mask']) and mask.bit_count() == int(r['tier'])
    assert r['name_en'] and r['name_vi']
inl = (source / 'Private' / 'ArcaneReactionTable.inl').read_text()
parsed = {int(m): json.loads(name) for m, name in re.findall(r'\{\s*(\d+),\s*TEXT\(("(?:[^"\\]|\\.)*")\)\s*\}', inl)}
assert parsed == {int(r['mask']):r['name_en'] for r in rows}
headers = {p.name for p in (source / 'Public').glob('*.h')}
for header in (source / 'Public').glob('*.h'):
    text = header.read_text()
    includes = re.findall(r'^#include\s+"([^"]+)"', text, re.M)
    assert includes[-1] == header.stem + '.generated.h', header.name
    assert 'GENERATED_BODY()' in text, header.name
for file in source.rglob('*.cpp'):
    for include in re.findall(r'^#include\s+"(Arcane[^"/]+\.h)"', file.read_text(), re.M):
        assert include in headers, (file.name, include)
# Check 9 rows of four skill identifiers from the fallback C++ table.
rules = (source / 'Private' / 'ArcaneRules.cpp').read_text()
block = rules.split('SkillNames[9][4] = {',1)[1].split('};',1)[0]
assert len(re.findall(r'TEXT\("[^"\n]+"\)',block)) == 36
print('PASS: project descriptor, 120 exact mask/name mappings, 36 skill names, header/include structure.')
print('NOTE: This is source/data validation only; Unreal compilation and gameplay are NOT verified.')
