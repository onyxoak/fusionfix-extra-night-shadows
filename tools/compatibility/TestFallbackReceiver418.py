"""Execute real assembled receivers with neutral/active supplemental uploads.

Synthetic texture/CPU evidence only. Separate native colour/depth execution and
the accepted donor suffix provide the reference. Scratch-poisoning detects a
missing reconstruction input even when two generated variants share the bug.
"""
from pathlib import Path
import argparse
import json
import math
import random
import re
import struct
import subprocess
import sys
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'shader'))
from ShaderMath278 import Program, seed_state, compare, equal
from PairFallbackReceiver418 import ANCHOR
from AppendPrivate391 import parse


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--receivers', type=Path, required=True)
    parser.add_argument('--upstream', type=Path, required=True)
    parser.add_argument('--packer', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    if args.output.exists():
        raise ValueError('Preserve previous test evidence')
    manifest = json.loads((args.receivers / 'RESULT.json').read_text())
    metadata = parse(args.upstream.read_bytes())
    result = dict(programs=[], runtime_verified=False, gpu_pixels_verified=False,
                  synthetic_texture_model=True)
    rng = random.Random(418)
    try:
        # A vertical occluder crosses the light-to-receiver segment without
        # containing either endpoint. Twelve overlaps exercise union behavior.
        rows = [-2.2, -2.5, .2, .35, -2.2, -2.5, 2.5, -1.] * 12
        packed = subprocess.run([str(args.packer), '--pack-bank278'],
                    input=struct.pack('<I96f', 12, *rows), capture_output=True,
                    timeout=5, check=True).stdout
        assert len(packed) == 388 and struct.unpack_from('<I', packed)[0] == 1
        bank = struct.unpack_from('<96f', packed, 4)
        aux = subprocess.run([str(args.packer), '--pack-aux278'],
                    input=struct.pack('<f', .1), capture_output=True, timeout=5, check=True).stdout
        assert len(aux) == 8
        auxiliary = struct.unpack('<2f', aux)
        for row in manifest['programs']:
            i = row['index']
            native = Program((args.receivers / f'pixel{i}.native.asm').read_text())
            text = (args.receivers / f'pixel{i}.assembled.asm').read_text()
            candidate = Program(text)
            donor = (args.receivers / f'pixel{i}.donor.asm').read_text().split('// approximately')[0]
            # Independent extraction: execute the accepted suffix directly,
            # including every original leaf, with the current native colour.
            definitions = '\n'.join(s for s in donor.splitlines() if s.strip().startswith(('def ', 'defi '))) + '\n'
            suffix = Program(definitions + donor[donor.index(ANCHOR):])
            mutant_text = text.replace('    rcp r31.z, v0.w\n', '', 1)
            assert mutant_text != text
            mutant = Program(mutant_text)
            counts = dict(index=i, neutral_cases=0, active_cases=0, nonzero_native_rgb=0,
                          supplemental_rgb_changes=0, car_only_rgb_changes=0,
                          proxy_only_rgb_changes=0, reconstruction_mutation_detected=False)
            for case in range(96):
                seed = seed_state(rng)
                seed['c15'] = [0., 0., 10., 0.]
                # Registers differ between the point/textured/shadowed native
                # programs. Seed by authenticated parameter name, not a shared
                # guessed register layout that makes whole families unlit.
                values = dict(gDeferredLightPosition=[-3., -3., 0., 0.],
                    gDeferredLightDirection=[0., 0., 1., 0.],
                    gDeferredLightTangent=[0., 1., 0., 0.],
                    gDeferredLightInvSqrRadius=[0.] * 4,
                    gDeferredLightConeOffset=[-.5, 0., 0., 0.],
                    gDeferredLightConeScale=[1., 0., 0., 0.],
                    gDeferredLightType=[0.] * 4,
                    gDeferredLightColourAndIntensity=[1., .8, .5, 1.],
                    gooDeferredLightScreenSize=[2560., 1440., 1./2560., 1./1440.])
                for binding in metadata['pixel'][i]['bindings']:
                    if binding['name'] in values:
                        seed['c'+str(binding['index'])] = values[binding['name']]
                seed['c209'] = [1., 1., .5, 10.]
                seed['c205'] = [(0., .4, 1.)[case % 3], float((case // 3) % 2), 0., 0.]
                seed['c221'][0] = float(case % 2)
                seed.update({f'c{156+j}': list(bank[j*4:j*4+4]) for j in range(24)})
                seed['c155'][2:] = auxiliary
                seed['c149'][1] = auxiliary[0]
                for car in range(3):
                    seed[f'c{143+2*car}'] = [-2.2, -2.5, .3, 241.2]
                    seed[f'c{144+2*car}'] = [1., 0., .6, .6]
                kw = dict(fused=bool(case % 2), texture_mode=case % 3)
                mask_sampler = 's5' if i in (6,7,8,13) else 's4' if i in (10,11) else None
                if mask_sampler:
                    # Sweep valid material-layer encodings. Different native
                    # passes intentionally select opposite subsets of layers.
                    flag = (0.,7./255.,8./255.,9./255.,15./255.,.2,.5,128./255.)[case%8]
                    kw['texture_values'] = {mask_sampler:[flag, .3, .4, .8]}
                neutral = dict(seed, c150=[0.] * 4, c180=[0.] * 4)
                original, trace = compare(native, candidate, neutral,
                                         [('oC0', 'xyzw'), ('oDepth', 'x')], **kw)
                counts['neutral_cases'] += 1
                counts['nonzero_native_rgb'] += int(any(math.isfinite(v) and abs(v) > 1e-8 for v in original['oC0'][:3]))
                # Independently run the accepted suffix after the native pass.
                source, source_samples = native.run(seed, **kw)
                prepared = {k:list(v) for k,v in source.items()}
                prepared['r28'] = list(source['oC0'])
                prepared['r31'][2] = 1. / seed['v0'][3]
                expected, extra_samples = suffix.run(prepared, **kw)
                actual, samples = candidate.run(seed, **kw)
                assert samples == source_samples + extra_samples
                for before, after in zip(original['oC0'][:3], actual['oC0'][:3]):
                    if math.isfinite(before):
                        assert math.isfinite(after), ('Nonfinite supplemental colour',i,case,before,after)
                        if before>=0:
                            assert -1e-6<=after<=before+1e-6, ('Supplemental pass brightened light',i,case,before,after)
                for name, lanes in [('oC0', range(4)), ('oDepth', range(1))]:
                    for lane in lanes:
                        assert equal(actual[name][lane], expected[name][lane]), (i, case, name, lane)
                # No uninitialized scratch lane may affect the position used
                # by either car or proxy fallback. The faulty392 transplant
                # omitted the donor's r31.z initialization before this suffix.
                poison = dict(seed, r31=[-97., 123., -11., 51.])
                poisoned, poison_samples = candidate.run(poison, **kw)
                assert poison_samples == samples
                assert all(equal(x,y) for x,y in zip(actual['oC0'], poisoned['oC0']))
                broken, broken_samples = mutant.run(poison, **kw)
                if broken_samples != samples or any(not equal(x,y) for x,y in zip(actual['oC0'], broken['oC0'])):
                    counts['reconstruction_mutation_detected'] = True
                counts['supplemental_rgb_changes'] += int(any(not equal(x,y) for x,y in zip(actual['oC0'][:3], original['oC0'][:3])))
                for marker, counter in [('c180','car_only_rgb_changes'),('c150','proxy_only_rgb_changes')]:
                    isolated_seed = dict(seed, **{marker:[0.] * 4})
                    isolated, _ = candidate.run(isolated_seed, **kw)
                    counts[counter] += int(any(not equal(x,y) for x,y in zip(isolated['oC0'][:3], original['oC0'][:3])))
                counts['active_cases'] += 1
            assert counts['nonzero_native_rgb'], ('Insufficient illuminated native cases', i)
            assert counts['supplemental_rgb_changes'], ('No active supplemental RGB evidence', i)
            assert counts['car_only_rgb_changes'], ('Car fallback never changed RGB', i)
            assert counts['proxy_only_rgb_changes'], ('Proxy fallback never changed RGB', i)
            assert counts['reconstruction_mutation_detected'], ('Reconstruction mutation not detected', i)
            result['programs'].append(counts)
        result['passed'] = True
    except Exception as error:
        result['refused'] = repr(error)[:1800]
    args.output.write_text(json.dumps(result, indent=2) + '\n', encoding='utf-8')
    print(json.dumps(result, indent=2))
    return int(not result.get('passed'))


if __name__ == '__main__':
    raise SystemExit(main())
