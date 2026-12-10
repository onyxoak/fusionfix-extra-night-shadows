"""Read-only comparison of upstream and Liberty's Shadows FXC programs.

Uses the existing bounded format reader. Equal program counts do not establish
temporal compatibility; bytecode, bindings and technique states are compared.
"""
from pathlib import Path
import argparse
import hashlib
import json
import sys
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'shader/tools'))
from inspect_fxc18 import Fxc


def semantics(techniques):
    return [(t['name'], [(p['vs'], p['ps'], [(s['state'], s['value'])
             for s in p['states']]) for p in t['passes']]) for t in techniques]


def compare(upstream, candidate):
    a, b = Fxc(upstream), Fxc(candidate)
    am, bm = a.read(), b.read()
    rows = {}
    for stage in ('vertex', 'pixel'):
        left, right = am[stage], bm[stage]
        rows[stage] = dict(upstream_count=len(left), candidate_count=len(right),
            identical_programs_at_same_index=sum(x['sha256'] == y['sha256'] and
                x['bindings'] == y['bindings'] for x, y in zip(left, right)),
            changed_indices=[i for i, (x, y) in enumerate(zip(left, right))
                if x['sha256'] != y['sha256'] or x['bindings'] != y['bindings']])
    rows.update(upstream_sha256=am['sha256'], candidate_sha256=bm['sha256'],
        upstream_techniques=[t['name'] for t in am['techniques']],
        additional_candidate_techniques=[t['name'] for t in bm['techniques']
            if t['name'] not in {t['name'] for t in am['techniques']}],
        technique_semantics_equal=semantics(am['techniques']) == semantics(bm['techniques']),
        declarations_equal=am['globals'] == bm['globals'] and am['locals'] == bm['locals'])
    return rows


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--upstream', type=Path, required=True)
    parser.add_argument('--candidate', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    result = dict(schema=1, mode='offline-read-only', runtime_verified=False, files=[])
    for candidate in sorted(args.candidate.glob('*.fxc')):
        upstream = args.upstream / candidate.name
        if upstream.is_file():
            result['files'].append(dict(file=candidate.name, **compare(upstream, candidate)))
    if not result['files']:
        raise ValueError('No common FXC files; refusing an empty compatibility report')
    args.output.write_text(json.dumps(result, indent=2) + '\n', encoding='utf-8')
    print(json.dumps(dict(files=len(result['files']), different_files=sum(
        f['upstream_sha256'] != f['candidate_sha256'] for f in result['files']),
        runtime_verified=False)))


if __name__ == '__main__':
    main()
