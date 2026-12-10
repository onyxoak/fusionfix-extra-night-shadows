"""Disassemble deferred techniques to inventory the modern motion contract.

This records instructions, not a rendered motion-vector or temporal-AA pass.
"""
from pathlib import Path
import argparse
import json
import re
import sys
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'shader/tools'))
from inspect_fxc18 import Fxc
from disassemble_fxc18 import listing


def inventory(path):
    f = Fxc(path)
    meta = f.read()
    result = []
    for t in meta['techniques']:
        if not t['name'].startswith(('deferred', 'imposterdeferred')):
            continue
        for p in t['passes']:
            if not 0 < p['ps'] <= len(meta['pixel']) or not 0 <= p['vs'] < len(meta['vertex']):
                raise ValueError('Invalid deferred program reference')
            texts = []
            for stage, index in (('vertex', p['vs']), ('pixel', p['ps'] - 1)):
                frag = meta[stage][index]
                texts.append(listing(f.data[frag['offset']:frag['offset'] + frag['size']]))
            vs, ps = texts
            writes = [line.strip() for line in ps.splitlines()
                if re.match(r'\s*(?:\w+\s+)?\w+\s+oC3(?:\.[xyzw]+)?\s*,', line)]
            result.append(dict(technique=t['name'], vs=p['vs'], ps=p['ps'],
                vs_previous_constant_registers=sorted(set(re.findall(r'\bc24[0-6]\b', vs))),
                ps_motion_constant_registers=sorted(set(re.findall(r'\bc20[01]\b', ps))),
                color3_writes=writes))
    return dict(sha256=meta['sha256'], deferred_passes=result)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--upstream', required=True, type=Path)
    parser.add_argument('--candidate', required=True, type=Path)
    parser.add_argument('--output', required=True, type=Path)
    a = parser.parse_args()
    report = dict(upstream=inventory(a.upstream), candidate=inventory(a.candidate),
        runtime_verified=False, rendered_motion_verified=False)
    a.output.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    for name in ('upstream', 'candidate'):
        rows = report[name]['deferred_passes']
        print(json.dumps(dict(input=name, deferred_passes=len(rows),
            passes_reading_motion_constants=sum(bool(r['ps_motion_constant_registers']) for r in rows),
            passes_reading_previous_transform=sum(bool(r['vs_previous_constant_registers']) for r in rows))))


if __name__ == '__main__':
    main()
