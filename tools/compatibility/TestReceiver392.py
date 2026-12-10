"""Differential CPU execution of the actual assembled receiver programs.

Synthetic textures exercise complete instruction and sample traces. They are
not native hardware-comparison sampling, rendered pixels, or temporal AA tests.
"""
from pathlib import Path
import argparse
import json
import math
import random
import struct
import subprocess
import sys
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'shader'))
from ShaderMath278 import Program, seed_state, compare
from PrototypeReceiver392 import adapt, assemble
from disassemble_fxc18 import listing


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--modern', type=Path, required=True)
    p.add_argument('--candidate', type=Path, required=True)
    p.add_argument('--output', type=Path, required=True)
    p.add_argument('--donor', type=Path)
    p.add_argument('--packer', type=Path)
    a = p.parse_args()
    if a.output.exists():
        raise ValueError('Preserve previous test result')
    native = Program(a.modern.read_text())
    candidate_text = a.candidate.read_text()
    candidate = Program(candidate_text)
    broken_text = candidate_text.replace('      mov r12, c130\n', '      mov r12, c131\n', 1)
    if broken_text == candidate_text:
        raise ValueError('Mutation boundary missing')
    broken = Program(broken_text)
    rng = random.Random(392)
    result = dict(cases=0, nonzero_native_rgb=0, software_filter_cases=0,
        mutation_detected=False, runtime_verified=False,
        synthetic_texture_model=True, native_comparison_sampler_verified=False)
    try:
        for i in range(192):
            seed = seed_state(rng)
            # Keep finite visible illumination rather than randomly placing
            # every receiver outside its attenuation radius or spotlight cone.
            seed['c15'] = [0.0, 0.0, 0.0, 0.0]
            seed['c79'] = [-3.0, -3.0, -10.0, 0.0]
            seed['c80'] = [0.0, 0.0, 1.0, 0.0]
            seed['c81'] = [0.0, 1.0, 0.0, 0.0]
            seed['c82'] = [0.0, 0.0, 0.0, 0.0]
            seed['c83'] = [-0.5, 0.0, 0.0, 0.0]
            seed['c84'] = [1.0, 0.0, 0.0, 0.0]
            seed['c85'] = [1.0, 0.8, 0.5, 1.0]
            seed['c86'] = [2560.0, 1440.0, 1.0 / 2560.0, 1.0 / 1440.0]
            seed['c209'] = [1.0, 1.0, 0.5, 2.0]
            seed['c150'] = [0.0] * 4
            seed['c180'] = [0.0] * 4
            seed['c221'][0] = 0.0 if i % 2 else 1.0
            seed['c205'] = [(0.0, 0.4, 1.0)[i % 3], float((i // 3) % 2), 0.0, 0.0]
            kw = dict(fused=bool(i % 2), texture_mode=i % 3)
            regs, trace = compare(native, candidate, seed,
                                 [('oC0', 'xyzw'), ('oDepth', 'x')], **kw)
            result['cases'] += 1
            result['nonzero_native_rgb'] += int(any(math.isfinite(x) and abs(x) > 1e-8
                                                  for x in regs['oC0'][:3]))
            result['software_filter_cases'] += int(seed['c221'][0] == 0.0)
            if not result['mutation_detected']:
                try:
                    compare(native, broken, seed, [('oC0', 'xyzw'), ('oDepth', 'x')], **kw)
                except AssertionError:
                    result['mutation_detected'] = True
        if not result['mutation_detected']:
            raise ValueError('Changed sample order was not detected')
        if not result['nonzero_native_rgb']:
            raise ValueError('All tested native RGB was zero; insufficient evidence')
        result['neutral_fallback_equivalence_verified'] = True
        if a.donor and a.packer:
            reference_text, _ = adapt(a.modern.read_text(), a.donor.read_text(), share=False)
            reference = Program(listing(assemble(reference_text)))
            result['active_fallback_cases'] = 0
            result['active_fallback_changed_rgb_cases'] = 0
            for i in range(96):
                seed = seed_state(rng)
                seed['c15'] = [0.0, 0.0, 10.0, 0.0]
                seed['c79'] = [-3.0, -3.0, 0.0, 0.0]
                seed['c82'] = [0.0] * 4
                seed['c83'] = [-0.5, 0.0, 0.0, 0.0]
                seed['c84'] = [1.0, 0.0, 0.0, 0.0]
                seed['c85'] = [1.0, 0.8, 0.5, 1.0]
                seed['c86'] = [2560.0, 1440.0, 1.0 / 2560.0, 1.0 / 1440.0]
                seed['c209'] = [1.0, 1.0, 0.5, 2.0]
                seed['c205'] = [(0.0, 0.4, 1.0)[i % 3], float(i % 2), 0.0, 0.0]
                seed['c221'][0] = float(i % 2)
                # Exercise the actual qualified upload packer for each logical
                # shape bank; do not duplicate its lane/auxiliary encoding here.
                rows = []
                for j in range(12):
                    rows += [-1.5, -1.5, 4.0, 3.0, 1.0, 0.0, 3.0, 5.0]
                reply = subprocess.run([str(a.packer), '--pack-bank278'],
                    input=struct.pack('<I96f', 12, *rows), capture_output=True,
                    timeout=5, check=True).stdout
                if len(reply) != 388 or struct.unpack_from('<I', reply)[0] != 1:
                    raise ValueError('Qualified shape packer refused finite bank')
                packed = struct.unpack_from('<96f', reply, 4)
                seed.update({f'c{156 + j}': list(packed[j * 4:j * 4 + 4]) for j in range(24)})
                aux = subprocess.run([str(a.packer), '--pack-aux278'],
                    input=struct.pack('<f', seed['c149'][1]), capture_output=True,
                    timeout=5, check=True).stdout
                if len(aux) != 8:
                    raise ValueError('Qualified auxiliary packer returned invalid record')
                seed['c155'][2:] = struct.unpack('<2f', aux)
                seed['c149'][1] = seed['c155'][2]
                if i % 3 == 0:
                    seed['c150'] = [0.0] * 4
                elif i % 3 == 1:
                    seed['c180'] = [0.0] * 4
                kw = dict(fused=bool(i % 2), texture_mode=i % 3)
                active, _ = compare(reference, candidate, seed,
                    [('oC0', 'xyzw'), ('oDepth', 'x')], **kw)
                neutral_seed = dict(seed, c150=[0.0] * 4, c180=[0.0] * 4)
                neutral, _ = candidate.run(neutral_seed, **kw)
                result['active_fallback_changed_rgb_cases'] += int(
                    any(x != y for x, y in zip(active['oC0'][:3], neutral['oC0'][:3])))
                result['active_fallback_cases'] += 1
            if not result['active_fallback_changed_rgb_cases']:
                raise ValueError('No active fallback changed RGB; insufficient active-path evidence')
            result['active_fallback_equivalence_verified'] = True
    except Exception as e:
        result['refused'] = str(e)[:1200]
    a.output.write_text(json.dumps(result, indent=2) + '\n', encoding='utf-8')
    print(json.dumps(result, indent=2))
    return int('refused' in result)


if __name__ == '__main__':
    raise SystemExit(main())
