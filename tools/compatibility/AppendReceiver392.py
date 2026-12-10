"""Append one experimental point-light receiver without replacing upstream code.

Requires the separately compiled prototype. No game access, install or runtime
activation. A runtime adapter must discover/bind the new technique explicitly.
"""
from pathlib import Path
import argparse
import hashlib
import json
import struct
from AppendPrivate391 import parse, name, technique, record, require

TITLE = 'lightVolumeShadowTexPointLiberty392'


def append(original, shader):
    meta = parse(original)
    require(len(shader) % 4 == 0 and 8 <= len(shader) < 65536 and
            shader[:4] == bytes.fromhex('0003ffff') and shader[-4:] == bytes.fromhex('ffff0000'),
            'Invalid PS3 bytecode')
    require(not any(t['name'] == TITLE for t in meta['techniques']), 'Receiver already appended')
    parents = [t for t in meta['techniques'] if t['name'] == 'lightVolumeShadowTexPoint']
    require(len(parents) == 1, 'Missing or ambiguous parent receiver')
    parent = parents[0]
    indices = {p['ps'] for p in parent['passes']}
    require(len(indices) == 1, 'Parent receiver uses differing pixel programs')
    source_index = next(iter(indices)) - 1
    require(0 <= source_index < len(meta['pixel']), 'Parent pixel index out of range')
    source = meta['pixel'][source_index]
    require(len(meta['pixel']) + 2 <= 255 and len(meta['techniques']) + 1 <= 255,
            'FXC count overflow')
    fragment = bytes([len(source['bindings'])]) + b''.join(
        struct.pack('<HH', b['kind'], b['index']) + name(b['name']) for b in source['bindings'])
    fragment += struct.pack('<HH', len(shader), len(shader)) + shader
    extra = dict(name=TITLE, passes=[dict(p, ps=len(meta['pixel']) + 1) for p in parent['passes']])
    head = bytearray(original[:meta['variables_offset']])
    head[meta['pixel_header_offset']] += 1
    parameters = original[meta['variables_offset']:meta['techniques_offset']]
    techniques = original[meta['techniques_offset'] + 1:meta['names_offset']]
    names = original[meta['names_offset']:]
    if names:
        names += name('LibertyReceiver392')
    output = bytes(head) + fragment + parameters
    output += bytes([len(meta['techniques']) + 1]) + techniques + technique(extra) + names
    changed = parse(output)
    for stage in ('vertex', 'pixel'):
        for before, after in zip(meta[stage], changed[stage]):
            require(record(original, before) == record(output, after), 'Upstream fragment changed')
    require(parameters == output[changed['variables_offset']:changed['techniques_offset']],
            'Upstream parameter bytes changed')
    require(techniques == output[changed['techniques_offset'] + 1:
            changed['techniques_offset'] + 1 + len(techniques)], 'Upstream technique bytes changed')
    require(changed['pixel'][-1]['sha256'] == hashlib.sha256(shader).hexdigest(),
            'Appended program mismatch')
    return output, dict(upstream_sha256=hashlib.sha256(original).hexdigest(),
        shader_sha256=hashlib.sha256(shader).hexdigest(), output_sha256=hashlib.sha256(output).hexdigest(),
        upstream_vertex_records_preserved=len(meta['vertex']),
        upstream_pixel_records_preserved=len(meta['pixel']),
        upstream_techniques_preserved=len(meta['techniques']),
        native_technique_handle=len(meta['techniques']) + 1, new_technique=TITLE,
        private_pixel_id=len(meta['pixel']) + 1, runtime_adapter_ready=False,
        installed=False, runtime_verified=False)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    for arg in ('upstream', 'shader', 'output'):
        p.add_argument('--' + arg, type=Path, required=True)
    a = p.parse_args()
    require(not a.output.exists(), 'Preserve previous artifacts')
    data, receipt = append(a.upstream.read_bytes(), a.shader.read_bytes())
    a.output.mkdir(parents=True)
    (a.output / 'deferred_lighting.fxc').write_bytes(data)
    (a.output / 'RESULT.json').write_text(json.dumps(receipt, indent=2) + '\n', encoding='utf-8')
    print(json.dumps(receipt, indent=2))


if __name__ == '__main__':
    main()
