"""Append one isolated headlight receiver; preserve every original375 program.

Offline artifact preparation only. No game access or installation. Attribution
and GPL terms remain those of Liberty's Shadows and its original shader input.
"""
from pathlib import Path
import hashlib
import json
import struct
import sys

sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / 'shader/tools'))
from inspect_fxc18 import Fxc

BASE_HASH = '9fa6332834162f8655d6dbb647b54e0f1146db3a25ebb2fc8a872d3bc4816a59'
TITLE = 'lightVolumeShadowTexPointHeadlight388'
BINDING = dict(kind=5, index=67, name='dShadowParam4567')

def sha(data):
    return hashlib.sha256(data).hexdigest()

def parse(data):
    reader = object.__new__(Fxc)
    reader.path, reader.data, reader.offset = Path('<memory>'), data, 0
    return reader.read()

def name(text):
    raw = text.encode('ascii') + b'\0'
    assert 0 < len(raw) < 256
    return bytes([len(raw)]) + raw

def technique(record):
    passes = record['passes']
    return name(record['name']) + bytes([len(passes)]) + b''.join(
        bytes([p['vs'], p['ps'], len(p['states'])]) + b''.join(
            struct.pack('<II', s['state'], s['value']) for s in p['states'])
        for p in passes)

def semantic(record):
    return record['name'], [(p['vs'], p['ps'], [(s['state'], s['value'])
            for s in p['states']]) for p in record['passes']]

def append(original, shader):
    assert sha(original) == BASE_HASH, 'Only exact375 is a supported input'
    assert len(shader) % 4 == 0 and 8 <= len(shader) < 65536
    assert shader[:4] == bytes.fromhex('0003ffff') and shader[-4:] == bytes.fromhex('ffff0000')
    meta = parse(original)
    assert len(meta['pixel']) == 41 and len(meta['techniques']) == 19
    source = meta['pixel'][16]
    assert not any(t['name'] == TITLE for t in meta['techniques'])
    assert all(b['name'] != BINDING['name'] for b in source['bindings'])
    for binding in source['bindings']:
        if binding['kind'] in (2, 4, 5, 9):
            assert not binding['index'] <= 67 < binding['index'] + (4 if binding['kind'] == 9 else 1)
    assert any(v['name'] == BINDING['name'] and v['kind'] == 5 and v['count'] == 0
               for v in meta['locals'] + meta['globals'])
    parent, = [t for t in meta['techniques'] if t['name'] == 'lightVolumeShadowTexPoint']
    assert [(p['vs'], p['ps']) for p in parent['passes']] == [(3, 17), (6, 17)]
    bindings = source['bindings'] + [BINDING]
    fragment = bytes([len(bindings)]) + b''.join(
        struct.pack('<HH', b['kind'], b['index']) + name(b['name']) for b in bindings)
    fragment += struct.pack('<HH', len(shader), len(shader)) + shader
    extra = dict(name=TITLE, passes=[dict(p, ps=len(meta['pixel']) + 1) for p in parent['passes']])
    old_tech = bytes([len(meta['techniques'])]) + b''.join(technique(t) for t in meta['techniques'])
    assert old_tech == original[meta['techniques_offset']:meta['names_offset']]
    new_tech = bytes([len(meta['techniques']) + 1]) + old_tech[1:] + technique(extra)
    head = bytearray(original[:meta['variables_offset']])
    head[meta['pixel_header_offset']] += 1
    names = original[meta['names_offset']:]
    if names:
        names += name('OnyxOakHeadlightReceiver388')
    output = bytes(head) + fragment + original[meta['variables_offset']:meta['techniques_offset']] + new_tech + names
    changed = parse(output)
    assert changed['globals'] == meta['globals'] and changed['locals'] == meta['locals']
    assert len(changed['pixel']) == 42 and len(changed['techniques']) == 20
    records = 0
    for kind in ('vertex', 'pixel'):
        for before, after in zip(meta[kind], changed[kind]):
            assert original[before['record_start']:before['record_end']] == output[after['record_start']:after['record_end']]
            assert before.get('name') == after.get('name')
            records += 1
    assert list(map(semantic, meta['techniques'])) == list(map(semantic, changed['techniques'][:19]))
    assert semantic(extra) == semantic(changed['techniques'][-1])
    assert changed['pixel'][-1]['bindings'] == bindings
    assert changed['pixel'][-1]['sha256'] == sha(shader)
    return output, dict(baseline_sha256=BASE_HASH, shader_sha256=sha(shader),
                        output_sha256=sha(output), original_fragment_records_preserved=records,
                        original_techniques_preserved=19, original_parameters_preserved=True,
                        new_technique=TITLE, new_technique_zero_based=19,
                        native_technique_handle=20, new_pixel_id=42,
                        new_passes=[dict(vs=3, ps=42), dict(vs=6, ps=42)],
                        changed_existing_programs=0, new_binding=BINDING,
                        installed=False, gameplay_proved=False)
