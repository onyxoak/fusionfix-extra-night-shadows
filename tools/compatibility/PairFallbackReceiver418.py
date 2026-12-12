"""Pair every established fallback light program with the pinned modern native pass.

Keep FusionFix's native lighting, depth, projection and fade instructions before
the GPL-3.0 supplemental receiver tail from the accepted LS package. No new light,
technique, sampler, render state or native shadow map is introduced. Generated
programs still require numerical, device and actual gameplay qualification.
"""
from pathlib import Path
import argparse
import hashlib
import json
import re
import struct
from PrototypeReceiver392 import assemble, instruction_slots, static_ps3_constraints
from AppendPrivate391 import parse, record, require
from disassemble_fxc18 import listing
from SharedMath278 import shared_filter

UPSTREAM = '5a17d6fa332f2729dede09934f16520326544e50315c3c5ff31d7decd2a38472'
DONOR = 'acb300b0d83c34731101ef882a73520ec0604997612b1b34517fad8b8c1e45f7'
FAMILIES = ('lightVolumePoint', 'fillerVolumePoint', 'lightVolumeShadowPoint',
            'fillerVolumeShadowPoint', 'lightVolumeTexPoint', 'lightVolumeShadowTexPoint')
ANCHOR = '    mov r17.xw, c138.y\n    max r31.x, r28_abs.x, r28_abs.y\n'


def adapt(modern, donor, share=True):
    modern = modern.split('// approximately')[0]
    donor = donor.split('// approximately')[0]
    require(donor.count(ANCHOR) == 1, 'Qualified fallback boundary changed')
    require(not re.search(r'^\s*(label|ret)\b', modern, re.M), 'Native flow changed')
    require('    rcp r31.z, v0.w\n' in donor[:donor.index(ANCHOR)],
            'Donor position reconstruction dependency changed')
    require(not re.search(r'^\s*\w+ r31(?:[., ]|$)', modern, re.M),
            'Native program uses private reconstruction register')
    tail = donor[donor.index(ANCHOR):]
    parts = re.split(r'(?m)^    label (l\d+)\n', tail)
    functions = {parts[i]: '    label ' + parts[i] + '\n' + parts[i + 1]
                 for i in range(1, len(parts), 2)}
    reachable, pending = set(), re.findall(r'\bcall (l\d+)\b', parts[0])
    while pending:
        label = pending.pop()
        if label in reachable:
            continue
        require(label in functions, 'Unresolved supplemental call')
        reachable.add(label)
        pending.extend(re.findall(r'\bcall (l\d+)\b', functions[label]))
    tail = parts[0] + ''.join(body for label, body in functions.items() if label in reachable)
    require(all(s in tail for s in ('c150', 'c180', 'label l3', 'label l5')),
            'Both established fallback families are mandatory')
    additions = []
    for match in re.finditer(r'^\s*(defi?\s+([ci]\d+),[^\n]+)\n', donor, re.M):
        line, register = match.groups()
        if not re.search(r'\b' + register + r'\b', tail):
            continue
        existing = re.search(r'^\s*(defi?\s+' + register + r',[^\n]+)$', modern, re.M)
        if existing:
            require(existing[1] == line, 'Conflicting native constant ' + register)
        else:
            require(not re.search(r'\b' + register + r'\b', modern),
                    'Supplemental definition overrides native input ' + register)
            additions.append('    ' + line + '\n')
    native, sharing = shared_filter(modern) if share else (modern, {'native_filter_shared': False})
    redirected, count = re.subn(r'(?m)^(    \w+ )oC0(\.[xyzw]+)?(,)', r'\1r28\2\3', native)
    require(count in (1, 2), 'Unexpected native colour output shape')
    # Check each changed instruction individually. Native perspective code can
    # itself use r28 before the final colour output; never rewrite that scratch.
    for before, after in zip(native.splitlines(), redirected.splitlines()):
        if before != after:
            require(re.sub(r'^(    \w+ )oC0(\.[xyzw]+)?(,)', r'\1r28\2\3', before) == after,
                    'Changed native instruction outside the final colour destination')
    entry = '    rcp r31.z, v0.w\n'
    output = redirected.replace('    ps_3_0\n', '    ps_3_0\n' + ''.join(additions), 1) + entry + tail
    return output, dict(native_output_writes_redirected=count,
                        reconstruction_entry=entry.strip(),
                        native_filter_shared=sharing['native_filter_shared'],
                        reachable_donor_tail_identical=output.endswith(tail),
                        fallback_tail_sha256=hashlib.sha256(tail.encode()).hexdigest())


def build(upstream, donor, output):
    require(not output.exists(), 'Preserve earlier experiment outputs')
    require(hashlib.sha256(upstream).hexdigest() == UPSTREAM, 'Unsupported modern receiver')
    require(hashlib.sha256(donor).hexdigest() == DONOR, 'Unsupported qualified fallback donor')
    original, accepted = parse(upstream), parse(donor)
    selected = {}
    for name in FAMILIES:
        first = [t for t in original['techniques'] if t['name'] == name]
        second = [t for t in accepted['techniques'] if t['name'] == name]
        require(len(first) == len(second) == 1, 'Missing/ambiguous light family ' + name)
        require(len(first[0]['passes']) == len(second[0]['passes']), 'Light pass count changed')
        for current, old in zip(first[0]['passes'], second[0]['passes']):
            i, j = current['ps'] - 1, old['ps'] - 1
            require(i >= 0 and j >= 0 and original['pixel'][i]['bindings'] == accepted['pixel'][j]['bindings'],
                    'Receiver binding changed')
            require(i not in selected or selected[i] == j, 'Aliased receiver has differing donors')
            selected[i] = j
    require(len(selected) == 11, 'Established fallback coverage changed')
    output.mkdir(parents=True)
    replacements, receipts = {}, []
    for index, donor_index in sorted(selected.items()):
        native_record, old_record = original['pixel'][index], accepted['pixel'][donor_index]
        native = listing(upstream[native_record['offset']:native_record['offset'] + native_record['size']])
        old = listing(donor[old_record['offset']:old_record['offset'] + old_record['size']])
        text, receipt = adapt(native, old)
        bytecode = assemble(text)
        assembled = listing(bytecode)
        require('c150' in assembled and 'c180' in assembled and 'rcp r31.z, v0.w' in assembled,
                'Supplemental path or its position reconstruction was lost')
        for suffix, data in [('native.asm', native.encode()), ('donor.asm', old.encode()),
                             ('asm', text.encode()), ('assembled.asm', assembled.encode()), ('bin', bytecode)]:
            (output / f'pixel{index}.{suffix}').write_bytes(data)
        receipt.update(index=index, donor_index=donor_index, sha256=hashlib.sha256(bytecode).hexdigest(),
                       instruction_slots=instruction_slots(text), constraints=static_ps3_constraints(assembled))
        receipts.append(receipt)
        replacements[index] = bytecode
    pieces, position = [], 0
    for index, bytecode in sorted(replacements.items()):
        fragment = original['pixel'][index]
        require(len(bytecode) < 65536, 'Bytecode exceeds container field')
        pieces.extend((upstream[position:fragment['offset'] - 4], struct.pack('<HH', len(bytecode), len(bytecode)), bytecode))
        position = fragment['record_end']
    result = b''.join(pieces) + upstream[position:]
    after = parse(result)
    for stage in ('vertex', 'pixel'):
        require(len(original[stage]) == len(after[stage]), 'Native program count changed')
        for index, (before, current) in enumerate(zip(original[stage], after[stage])):
            if stage == 'pixel' and index in replacements:
                require(before['bindings'] == current['bindings'], 'Changed native bindings')
            else:
                require(record(upstream, before) == record(result, current), 'Changed unrelated native program')
    require(upstream[original['variables_offset']:] == result[after['variables_offset']:],
            'Changed native parameters, techniques, passes or render states')
    (output / 'deferred_lighting.fxc').write_bytes(result)
    receipt = dict(upstream_sha256=UPSTREAM, donor_sha256=DONOR, output_sha256=hashlib.sha256(result).hexdigest(),
                   programs=receipts, maximum_instruction_slots=max(r['instruction_slots'] for r in receipts),
                   other_programs_preserved=len(original['vertex']) + len(original['pixel']) - len(replacements),
                   parameters_and_techniques_identical=True, numerical_verified=False,
                   device_verified=False, runtime_verified=False)
    (output / 'RESULT.json').write_text(json.dumps(receipt, indent=2) + '\n', encoding='utf-8')
    return receipt


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('upstream', 'donor', 'output'):
        parser.add_argument('--' + name, type=Path, required=True)
    args = parser.parse_args()
    report = build(args.upstream.read_bytes(), args.donor.read_bytes(), args.output)
    print(json.dumps({k: v for k, v in report.items() if k != 'programs'}, indent=2))
