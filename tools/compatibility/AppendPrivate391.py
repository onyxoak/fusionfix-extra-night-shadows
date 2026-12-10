"""Append qualified rigid local-shadow techniques to current upstream materials.

Preserves all upstream programs, bindings, parameters and techniques byte for
byte. Never replaces deferred material programs (including temporal outputs).
The resulting artifacts still require a compatible runtime and visual tests.
Shader attribution remains in shader-source/world-local/licenses and licenses.
"""
from pathlib import Path
import argparse
import hashlib
import json
import struct
import sys
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'shader/tools'))
from inspect_fxc18 import Fxc
from AuditShader391 import semantics

TECHNIQUES = ('wd_local_draw', 'wd_local_masked_draw')


def require(condition, reason):
    if not condition:
        raise ValueError(reason)


def parse(data):
    reader = object.__new__(Fxc)
    reader.path, reader.data, reader.offset = Path('<memory>'), data, 0
    return reader.read()


def name(text):
    data = text.encode('ascii') + b'\0'
    require(0 < len(data) < 256, 'Name length exceeds FXC limit')
    return bytes([len(data)]) + data


def record(data, item):
    return data[item['record_start']:item['record_end']]


def technique(item):
    return name(item['name']) + bytes([len(item['passes'])]) + b''.join(
        bytes([p['vs'], p['ps'], len(p['states'])]) + b''.join(
            struct.pack('<II', s['state'], s['value']) for s in p['states'])
        for p in item['passes'])


def append(upstream, donor):
    current, source = parse(upstream), parse(donor)
    require(not any(t['name'] in TECHNIQUES for t in current['techniques']),
            'Input already contains private techniques')
    selected = [t for t in source['techniques'] if t['name'] in TECHNIQUES]
    require({t['name'] for t in selected} == set(TECHNIQUES) and len(selected) == 2,
            'Donor must contain exactly the two qualified rigid techniques')
    declarations = {}
    donor_declarations = {}
    for meta, dest in ((current, declarations), (source, donor_declarations)):
        for item in meta['globals'] + meta['locals']:
            require(item['name'] not in dest, 'Ambiguous variable declaration')
            dest[item['name']] = (item['kind'], item['count'])
    extra = {'vertex': [], 'pixel': []}
    mapped = {'vertex': {}, 'pixel': {}}
    added = []
    for item in selected:
        require(len(item['passes']) == 1, 'Unsupported private multipass material')
        passes = []
        for p in item['passes']:
            indices = {}
            for stage, field, offset in (('vertex', 'vs', 0), ('pixel', 'ps', 1)):
                old = p[field] - offset
                require(0 <= old < len(source[stage]), 'Invalid donor fragment index')
                fragment = source[stage][old]
                for binding in fragment['bindings']:
                    key = binding['name']
                    require(key in declarations and key in donor_declarations and
                            declarations[key] == donor_declarations[key],
                            'Private shader binding declaration mismatch: ' + key)
                if old not in mapped[stage]:
                    mapped[stage][old] = len(current[stage]) + len(extra[stage]) + offset
                    extra[stage].append(fragment)
                indices[field] = mapped[stage][old]
            passes.append(dict(p, **indices))
        added.append(dict(name=item['name'], passes=passes))
    require(len(current['vertex']) + len(extra['vertex']) <= 255 and
            len(current['pixel']) + len(extra['pixel']) + 1 <= 255 and
            len(current['techniques']) + len(added) <= 255, 'FXC count overflow')
    old_vertex = upstream[5:current['pixel_header_offset']]
    old_pixel = upstream[current['pixel_header_offset'] + 1:current['variables_offset']]
    parameters = upstream[current['variables_offset']:current['techniques_offset']]
    old_techniques = upstream[current['techniques_offset'] + 1:current['names_offset']]
    output = upstream[:4] + bytes([len(current['vertex']) + len(extra['vertex'])])
    output += old_vertex + b''.join(record(donor, f) for f in extra['vertex'])
    output += bytes([len(current['pixel']) + len(extra['pixel']) + 1])
    output += old_pixel + b''.join(record(donor, f) for f in extra['pixel']) + parameters
    output += bytes([len(current['techniques']) + len(added)]) + old_techniques
    output += b''.join(technique(t) for t in added)
    # Optional debug names must follow all vertex programs, then all pixels.
    if current['names_offset'] != len(upstream):
        for stage in ('vertex', 'pixel'):
            for i, f in enumerate(current[stage]):
                output += name(f.get('name', stage + str(i)))
            for i, f in enumerate(extra[stage]):
                output += name(f.get('name', 'LibertyPrivate391_' + stage + str(i)))
    result = parse(output)
    for stage in ('vertex', 'pixel'):
        for before, after in zip(current[stage], result[stage]):
            require(record(upstream, before) == record(output, after),
                    'An upstream fragment or binding changed')
    require(parameters == output[result['variables_offset']:result['techniques_offset']],
            'Upstream parameter bytes changed')
    require(old_techniques == output[result['techniques_offset'] + 1:
            result['techniques_offset'] + 1 + len(old_techniques)],
            'Upstream technique bytes changed')
    require(semantics(result['techniques'][:len(current['techniques'])]) ==
            semantics(current['techniques']), 'Upstream technique mapping changed')
    return output, dict(upstream_sha256=hashlib.sha256(upstream).hexdigest(),
        donor_sha256=hashlib.sha256(donor).hexdigest(),
        output_sha256=hashlib.sha256(output).hexdigest(),
        upstream_vertex_preserved=len(current['vertex']),
        upstream_pixel_preserved=len(current['pixel']),
        upstream_techniques_preserved=len(current['techniques']),
        upstream_parameters_byte_identical=True, added_techniques=list(TECHNIQUES),
        runtime_verified=False, projection_binding_verified=False, installed=False)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for option in ('upstream', 'donor', 'output'):
        parser.add_argument('--' + option, required=True, type=Path)
    args = parser.parse_args()
    require(not args.output.exists(), 'Output exists; preserve previous artifacts')
    prepared = []
    for donor in sorted(args.donor.glob('*.fxc')):
        upstream = args.upstream / donor.name
        require(upstream.is_file(), 'Missing upstream material: ' + donor.name)
        data, receipt = append(upstream.read_bytes(), donor.read_bytes())
        prepared.append((donor.name, data, dict(file=donor.name, **receipt)))
    require(bool(prepared), 'No donor materials')
    args.output.mkdir(parents=True)
    for filename, data, _ in prepared:
        (args.output / filename).write_bytes(data)
    (args.output / 'manifest.json').write_text(json.dumps(dict(schema=1,
        files=[r for _, _, r in prepared], runtime_verified=False), indent=2) + '\n', encoding='utf-8')
    print(json.dumps(dict(materials=len(prepared), upstream_programs_preserved=True,
        runtime_verified=False, output=str(args.output))))


if __name__ == '__main__':
    main()
