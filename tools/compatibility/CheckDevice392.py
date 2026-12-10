"""Create/round-trip a shader in an owned hidden DXVK device, without drawing.

Reuses the qualified388 device helper. Explicit DLL paths and caller-supplied
hashes pin the graphics chain. All config/log/cache output stays in a new helper
directory; game settings and files are read only. This is not a gameplay test.
"""
from pathlib import Path
import argparse
import hashlib
import json
import os
import shutil
import subprocess


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    p = argparse.ArgumentParser(description=__doc__)
    for key in ('helper', 'proxy', 'dxvk', 'shader', 'output'):
        p.add_argument('--' + key, type=Path, required=True)
    for key in ('helper', 'proxy', 'dxvk', 'shader'):
        p.add_argument('--expected-' + key + '-sha256', required=True)
    p.add_argument('--required-slots', required=True, type=int)
    a = p.parse_args()
    if a.output.exists() or not 0 < a.required_slots <= 32768:
        raise ValueError('New output directory and explicit valid slot budget required')
    pins = {}
    for key in ('helper', 'proxy', 'dxvk', 'shader'):
        path = getattr(a, key).resolve(strict=True)
        expected = getattr(a, 'expected_' + key + '_sha256').lower()
        if len(expected) != 64 or sha(path) != expected:
            raise ValueError('Input hash mismatch: ' + key)
        pins[path] = expected
        setattr(a, key, path)
    out = a.output.resolve()
    out.mkdir(parents=True)
    helper = out / 'AcceptShaderDevice392.exe'
    shutil.copyfile(a.helper, helper)
    if sha(helper) != pins[a.helper]:
        raise ValueError('Copied helper differs')
    (out / 'd3d9.cfg').write_text('[MAIN]\nAPI = 1\n', encoding='ascii')
    config = out / 'dxvk-probe.conf'
    config.write_text('# Owned helper only.\nd3d9.maxFrameLatency = 1\n', encoding='ascii')
    env = os.environ.copy()
    env.update(DXVK_LOG_PATH=str(out), DXVK_LOG_LEVEL='info', DXVK_CONFIG_FILE=str(config),
        DXVK_CONFIG='d3d9.maxFrameLatency = 1', DXVK_SHADER_CACHE='0',
        DXVK_SHADER_CACHE_PATH=str(out), DXVK_STATE_CACHE='0', DXVK_STATE_CACHE_PATH=str(out))
    result = dict(draws=0, presents=0, gameplay_verified=False,
        input_hashes={str(k): v for k, v in pins.items()}, required_slots=a.required_slots)
    try:
        run = subprocess.run([str(helper), str(a.shader), str(a.proxy), str(a.dxvk)],
            cwd=out, env=env, capture_output=True, text=True, timeout=25,
            creationflags=subprocess.CREATE_NO_WINDOW | subprocess.BELOW_NORMAL_PRIORITY_CLASS)
        (out / 'stdout.txt').write_text(run.stdout, encoding='utf-8')
        (out / 'stderr.txt').write_text(run.stderr, encoding='utf-8')
        result['exit'] = run.returncode
        api = json.loads(run.stdout)
        result['api'] = api
        if run.returncode != 0 or not api.get('exact_loaded_modules') or not api.get('bytecode_roundtrip_exact'):
            raise ValueError('Owned device shader admission/identity test failed')
        if api['max_ps30_slots'] < a.required_slots:
            raise ValueError('Actual device instruction budget insufficient')
        result['device_bytecode_admission_verified'] = True
    except Exception as e:
        result['refused'] = str(e)
    finally:
        result['inputs_unchanged'] = all(sha(k) == v for k, v in pins.items())
        if not result['inputs_unchanged']:
            result['refused'] = 'Input changed during test'
        (out / 'RESULT.json').write_text(json.dumps(result, indent=2) + '\n', encoding='utf-8')
    print(json.dumps({k: v for k, v in result.items() if k not in ('input_hashes', 'api')}, indent=2))
    return int('refused' in result)


if __name__ == '__main__':
    raise SystemExit(main())
