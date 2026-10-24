"""Constant-only adaptation of MrBulkinAleksey's GPL-3.0 proxy shadows.

Run on the sealed server worker, never on the gaming PC. Keeps accepted native,
scenery and car instructions intact and changes only the final proxy factor.
"""
from pathlib import Path
import base64, ctypes as c, hashlib, json, os, re, struct, sys

ROOT = Path(__file__).resolve().parent
BASE = '86db809154f3b1249bb4bb6ea3adaa388ff40ae5c91bb232cedc215eb09e1ba4'
SELECTED = (5, 6, 7, 8, 9, 10, 11, 13, 14, 15, 16)

def added(name):
    patch = (ROOT.parent/'source/vendor/MrBulkinAleksey/proxy278'/name).read_text()
    section = patch.split('diff --git ')[1]
    return '\n'.join(s[1:].split('//')[0].rstrip() for s in section.splitlines()
                     if s.startswith('+') and not s.startswith('+++'))

def adapt(text):
    accepted = text.split('// approximately')[0]
    # All added constants and r31 are genuinely unused by the accepted fragment.
    for reg in (*range(151, 185), 139, 140):
        assert not re.search(r'\bc'+str(reg)+r'\b', text), reg
    assert not re.search(r'\br31\b|\bi3\b|\baL\b', text)
    ped = added('ped_capsule_shadows.patch')
    ped = ped[ped.index('    label l5'):]+ '\n'
    ped = re.sub(r'\bc154\b', 'c155', ped)
    # Test each record in the shared callee rather than duplicating four IFs.
    ped = ped.replace('    label l5\n', '    label l5\n    if_lt c138.x, r18.w\n', 1)
    ped = ped.rstrip().removesuffix('    ret')+'    endif\n    ret\n'
    prop = added('prop_shape_shadows.patch')
    prop = prop[prop.index('    label l6'):]+ '\n'
    # A union of analytic occluders must not darken overlapping proxies twice.
    ped = ped.replace('mul r17.w, r17.w, r24.y', 'min r17.w, r17.w, r24.y')
    prop = prop.replace('mul r17.w, r17.w, r24.y', 'min r17.w, r17.w, r24.y')
    # Guard zero length before rsq: rsq(0) then rcp can vary across drivers.
    for register in ('r20.w', 'r25.w'):
        for target in ('ped', 'prop'):
            value = locals()[target]
            value = value.replace(f'    rsq {register}, {register}',
                                  f'    max {register}, {register}, c140.y\n    rsq {register}, {register}')
            if target == 'ped': ped = value
            else: prop = value
    defs = '''    def c181, 278, -278, 4, 12
    def c139, 0, 0.1, 0, 0
    def c140, 0, 0.0001, 0.15, 0.25
'''
    # Reuse the exact position/depth reconstruction for this selected fragment.
    start = text.index('          add r13.xy, vPos, c138.z')
    end = text.index('          mul r16.xy', start)
    reconstruct = text[start:end]
    proxy = '''    mov r31.w, r17.w
    mov r29, c180
    if_eq r29.x, c181.x
      if_eq r29.y, c181.y
        if_ge r29.z, c138.x
          if_le r29.z, c181.z
            if_ge r29.w, c138.x
              if_le r29.w, c181.w
                max r13.x, r28_abs.x, r28_abs.y
                max r13.x, r13.x, r28_abs.z
                if_lt c138.x, r13.x
'''+reconstruct+'''                  mov r12.x, c138.z
                  mov r17.xw, c138.y
'''
    for n in range(4):
        proxy += f'''                  mov r18, c{151+n}
                  call l5
'''
    # PS3 float constants cannot be relatively addressed. This fixed-register
    # prototype measures the true slot requirement; it is not runtime enabled.
    proxy += '                  mov r13.x, c138.x\n'
    for n in range(12):
        proxy += f'''                  mov r18, c{156+2*n}
                  mov r19, c{157+2*n}
                  call l9
'''
    proxy += '''
                  min r31.w, r31.w, r17.w
                endif
              endif
            endif
          endif
        endif
      endif
    endif
'''
    marker = '    mul oC0.xyz, r28, r17.w'
    assert text.count(marker) == 1
    text = text.split('// approximately')[0]
    text = text.replace('    ps_3_0\n', '    ps_3_0\n'+defs, 1)
    text = text.replace(marker, proxy+'    mul oC0.xyz, r28, r31.w')
    # Callees must follow all their callers in ps_3_0 label order. l5/6/7 call
    # l4, l7 calls l8; the original l3 also calls l2 and l4.
    begin = text.index('    label l4\n')
    middle = text.index('    label l2\n', begin)
    l4 = text[begin:middle]
    l2 = text[middle:]
    text = text[:begin]
    l8 = prop[prop.index('    label l8'):]
    prop = prop[:prop.index('    label l8')]
    shape_dispatch = '''    label l9
    if_lt r13.x, r29.w
      if_lt r19.w, c138.x
        call l6
      else
        call l7
      endif
    endif
    add r13.x, r13.x, c138.y
    ret
'''
    # Recover every accepted instruction, including the exact native lighting,
    # scenery and car bodies, after removing only our inserted definitions and
    # main-call block. Reordering the unchanged leaf subroutines is required by
    # PS3 call ordering; it must never turn into an unreviewed native rewrite.
    recovered = (text+l4+l2).replace(defs, '', 1)
    recovered = recovered.replace(proxy+'    mul oC0.xyz, r28, r31.w', marker, 1)
    assert recovered == accepted, 'Accepted shader instructions changed'
    return text+ped+shape_dispatch+prop+l8+l4+l2

def instruction_slots(text):
    # Microsoft ps_3_0 slot costs, cross-checked against every D3DDisassemble
    # total below. Definitions and labels occupy no instruction slots.
    costs = dict(ps_3_0=0,defi=0,defb=0,**{'def':0},label=0,
                 call=2,callnz=3,dp2add=2,texldl=2,pow=3,nrm=3,sincos=8,
                 rep=3,endrep=2,loop=3,endloop=2)
    total=0
    for line in text.splitlines():
        line=line.split('//')[0].strip()
        if not line:continue
        op=line.split()[0]
        if op.startswith('dcl'):continue
        total += 3 if op.startswith(('if_', 'break_')) else costs.get(op,1)
    return total

def build(output):
    assert os.environ.get('COMPUTERNAME', '').upper() == 'AUSTIN-SERVER', 'Server-only shader assembly'
    sys.path.insert(0, str(ROOT/'tools'))
    from inspect_fxc18 import Fxc
    from disassemble_fxc18 import listing
    fx = Fxc(ROOT/'deferred_lighting-base.fxc'); meta = fx.read()
    assert hashlib.sha256(fx.data).hexdigest() == BASE
    dll = c.WinDLL('d3dcompiler_47.dll'); assemble = dll.D3DAssemble
    assemble.argtypes = [c.c_void_p,c.c_size_t,c.c_char_p,c.c_void_p,c.c_void_p,c.c_uint,c.POINTER(c.c_void_p),c.POINTER(c.c_void_p)]
    assemble.restype = c.c_long
    def blob(p):
        v = c.cast(p,c.POINTER(c.POINTER(c.c_void_p))).contents
        address = c.WINFUNCTYPE(c.c_void_p,c.c_void_p)(v[3])(p)
        size = c.WINFUNCTYPE(c.c_size_t,c.c_void_p)(v[4])(p)
        data = c.string_at(address,size);c.WINFUNCTYPE(c.c_ulong,c.c_void_p)(v[2])(p)
        return data
    output.mkdir(parents=True, exist_ok=True)
    replacement = {}; details = []
    for index in SELECTED:
        frag = meta['pixel'][index]; raw = fx.data[frag['offset']:frag['offset']+frag['size']]
        before = listing(raw)
        # Authenticate the supplied listings against the actual accepted blob.
        assert before == (ROOT/f'base-pixel{index}.asm').read_text()
        text = adapt(before); data = text.encode('ascii'); buffer = c.create_string_buffer(data)
        code = c.c_void_p(); error = c.c_void_p()
        status = assemble(buffer,len(data),b'OnyxOak-MrBulkinAleksey-proxy278',None,None,0,c.byref(code),c.byref(error))
        message = blob(error).decode(errors='replace') if error else ''
        assert status >= 0, f'pixel{index}: {message}'
        raw2 = blob(code); assert len(raw2) < 65536
        after = listing(raw2)
        assert 'c180' in after and 'c181' in after and 's7' not in after
        assert all(re.search(r'\blabel l'+str(label)+r'\b',after) for label in (2,3,4,5,6,7,8))
        (output/f'pixel{index}.asm').write_text(text)
        (output/f'pixel{index}-assembled.asm').write_text(after)
        replacement[index] = raw2
        match=re.search(r'approximately (\d+) instruction slots',after);assert match, after[-200:]
        slots=int(match[1])
        assert instruction_slots(text)==slots, (index,instruction_slots(text),slots)
        native_slots=instruction_slots(before)
        # Even a hypothetical zero-cost dispatch still contains these analytic
        # bodies. This is a limit of this preserved-body design, not a proof
        # against every possible shader algorithm or architecture.
        routines=text[text.index('    label l5\n'):text.index('    label l4\n')]
        proxy_body_slots=instruction_slots(routines)
        details.append(dict(index=index,sha256=hashlib.sha256(raw2).hexdigest(),bytes=len(raw2),slots=slots,
                            native_slots=native_slots,proxy_body_slots=proxy_body_slots,
                            native_plus_proxy_bodies=native_slots+proxy_body_slots))
        print(f'pixel{index}: {slots} instruction slots',flush=True)
    parts=[]; position=0
    for index, raw in sorted(replacement.items()):
        f=meta['pixel'][index]
        parts.extend((fx.data[position:f['offset']-4],struct.pack('<HH',len(raw),len(raw)),raw));position=f['offset']+f['size']
    parts.append(fx.data[position:]); path=output/'deferred_lighting.fxc';path.write_bytes(b''.join(parts))
    changed=Fxc(path); other=changed.read()
    for field in ('globals','locals','reserved_byte','reserved_word'):
        assert other[field] == meta[field]
    def techniques(m):
        return [(t['name'],[(p['vs'],p['ps'],[(s['state'],s['value']) for s in p['states']]) for p in t['passes']]) for t in m['techniques']]
    assert techniques(other)==techniques(meta)
    for kind in ('vertex','pixel'):
        assert len(meta[kind])==len(other[kind])
        for index,(a,b) in enumerate(zip(meta[kind],other[kind])):
            assert a['bindings']==b['bindings'] and a.get('name')==b.get('name')
            if kind=='vertex' or index not in replacement:
                assert fx.data[a['offset']:a['offset']+a['size']]==changed.data[b['offset']:b['offset']+b['size']]
    digest=hashlib.sha256(path.read_bytes()).hexdigest()
    (output/'ProxyShader278Identity.hpp').write_text('#pragma once\ninline constexpr char PROXY278_SHADER_HASH[]="'+digest+'";\n')
    maximum=max(x['slots'] for x in details)
    (output/'verification.json').write_text(json.dumps(dict(sha256=digest,base=BASE,patched=details,untouched_fragments_bindings_techniques=True,accepted_native_scenery_car_instructions_unchanged=True,no_new_sampler=True,required_instruction_slots=maximum,baseline_ps3_minimum=512,compatible_instruction_budget=maximum<=512,runtime_enabled=False,gameplay_tested=False),indent=2))
    print('Proxy278 shader:',digest,flush=True)

if __name__ == '__main__':
    if sys.argv[1]=='--build': build(Path(sys.argv[2]))
    elif sys.argv[1]=='--verify':
        output=Path(sys.argv[2]);data=(output/'deferred_lighting.fxc').read_bytes()
        verification=json.loads((output/'verification.json').read_text()); assert hashlib.sha256(data).hexdigest()==verification['sha256']
        assert len(verification['patched'])==len(SELECTED)
        print(json.dumps(verification,indent=2))
        print('PAIRED_SHADER_BASE64='+base64.b64encode(data).decode())
    else: raise SystemExit('Expected --build or --verify')
