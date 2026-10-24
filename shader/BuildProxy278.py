"""Constant-only adaptation of MrBulkinAleksey's GPL-3.0 proxy shadows.

Run only on the authorized sealed offline worker. Investigates equivalent
shared native/scenery/car math; numerical and compatibility gates are separate.
"""
from pathlib import Path
import base64, ctypes as c, hashlib, json, os, re, struct, sys

ROOT = Path(__file__).resolve().parent
BASE = '86db809154f3b1249bb4bb6ea3adaa388ff40ae5c91bb232cedc215eb09e1ba4'
REFERENCE_RECIPE = '2bcc14ead64ccd019773c7cd6e9c6e9374d6f5f9b345ec3757a581eeb52d5db7'
SELECTED = (5, 6, 7, 8, 9, 10, 11, 13, 14, 15, 16)

def added(name):
    patch = (ROOT.parent/'source/vendor/MrBulkinAleksey/proxy278'/name).read_text()
    section = patch.split('diff --git ')[1]
    return '\n'.join(s[1:].split('//')[0].rstrip() for s in section.splitlines()
                     if s.startswith('+') and not s.startswith('+++'))

def adapt(text):
    from ProxyReference278 import adapt as reference_adapt
    from SharedMath278 import rewrite
    return rewrite(reference_adapt(text))


def instruction_slots(text):
    # Microsoft ps_3_0 slot costs. D3DDisassemble's approximate total counts
    # LRP as one slot although Microsoft's instruction table requires two.
    # The compatibility gate uses the documented, more conservative count.
    costs = dict(ps_3_0=0,defi=0,defb=0,**{'def':0},label=0,
                 call=2,callnz=3,dp2add=2,texldl=2,pow=3,nrm=3,sincos=8,
                 rep=3,endrep=2,loop=3,endloop=2,lrp=2)
    total=0
    for line in text.splitlines():
        line=line.split('//')[0].strip()
        if not line:continue
        if line.startswith('('):
            predicate,line=line.split(') ',1)
            assert re.fullmatch(r'\(!?p0(?:\.[xyzw])?',predicate)
            total+=1
        op=line.split()[0]
        if op.startswith('dcl'):continue
        total += 3 if op.startswith(('if_', 'break_')) else costs.get(op,1)
    return total


def static_ps3_constraints(text):
    """Audit read ports and bounded call/repeat nesting in assembled output.

    Microsoft ps_3_0 registers: one distinct float-constant/input read port,
    three distinct temporary read ports; relative float constants forbidden.
    These checks supplement assembly and the separate 512-slot gate. They
    neither create a device nor establish GPU/runtime compatibility.
    """
    functions = {'main':[]}
    current = 'main'
    for line in text.splitlines():
        line = line.split('//')[0].strip()
        if not line:
            continue
        if line.startswith('('):
            predicate,line=line.split(') ',1)
            assert re.fullmatch(r'\(!?p0(?:\.[xyzw])?',predicate)
        op,_,operands = line.partition(' ')
        args = [a.strip() for a in operands.split(',') if a.strip()]
        if op == 'label':
            current = args[0]
            assert current not in functions
            functions[current] = []
            continue
        if op in ('ps_3_0','def','defi','defb') or op.startswith('dcl'):
            continue
        assert not re.search(r'\bc\[',line), line
        for reg in re.findall(r'\br(\d+)(?:_abs)?\b',line):
            assert int(reg) < 32, line
        for reg in re.findall(r'\bc(\d+)(?:_abs)?\b',line):
            assert int(reg) < 224, line
        flow = op.startswith(('if_','break_')) or op in (
            'call','callnz','rep','loop','ret','else','endif','endrep','endloop','break')
        sources = args if flow else args[1:]
        reads = ','.join(sources)
        for kind,limit in (('c',1),('v',1),('r',3)):
            assert len(set(re.findall(r'\b'+kind+r'(\d+)(?:_abs)?\b',reads))) <= limit, line
        functions[current].append((op,args))
    order = list(functions)
    max_read_ports = dict(constant_float=1,input=1,temporary=3)
    peaks = {}
    for name in reversed(order):
        repeats = 0
        peak = 0
        for op,args in functions[name]:
            if op in ('rep','loop'):
                repeats += 1
                peak = max(peak,repeats)
            elif op in ('endrep','endloop'):
                repeats -= 1
                assert repeats >= 0
            elif op in ('call','callnz'):
                target = args[0]
                assert target in peaks, ('Backward/recursive PS3 call',name,target)
                peak = max(peak,repeats+1+peaks[target])
        assert repeats == 0
        peaks[name] = peak
    assert peaks['main'] <= 4, ('PS3 static flow nesting exceeded',peaks)
    return dict(read_ports_verified=max_read_ports,static_flow_nesting=peaks['main'],
                ps3_static_flow_minimum=4,forward_acyclic_calls=True,
                gpu_device_validation=False)

def build(output):
    assert (os.environ.get('COMPUTERNAME', '').upper() == 'AUSTIN-SERVER'
            or os.environ.get('LS_BACKGROUND_LOCAL278') == '1'), 'Use an authorized offline build worker'
    assert hashlib.sha256((ROOT/'ProxyReference278.py').read_bytes()).hexdigest() == REFERENCE_RECIPE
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
        from ProxyReference278 import adapt as reference_adapt
        reference = reference_adapt(before)
        reference_data = reference.encode('ascii')
        reference_buffer = c.create_string_buffer(reference_data)
        reference_code = c.c_void_p(); reference_error = c.c_void_p()
        reference_status = assemble(reference_buffer,len(reference_data),b'proxy278-batchtwo-reference',None,None,0,c.byref(reference_code),c.byref(reference_error))
        reference_message = blob(reference_error).decode(errors='replace') if reference_error else ''
        assert reference_status >= 0, f'pixel{index} reference: {reference_message}'
        reference_raw = blob(reference_code)
        reference_listing = listing(reference_raw)
        (output/f'pixel{index}-reference.bin').write_bytes(reference_raw)
        (output/f'pixel{index}-reference-assembled.asm').write_text(reference_listing)
        text, rewrite_receipt = adapt(before)
        data = text.encode('ascii'); buffer = c.create_string_buffer(data)
        code = c.c_void_p(); error = c.c_void_p()
        status = assemble(buffer,len(data),b'OnyxOak-MrBulkinAleksey-proxy278',None,None,0,c.byref(code),c.byref(error))
        message = blob(error).decode(errors='replace') if error else ''
        assert status >= 0, f'pixel{index}: {message}'
        raw2 = blob(code); assert len(raw2) < 65536
        after = listing(raw2)
        static_constraints = static_ps3_constraints(after)
        assert 'c180' in after and 'c181' in after and 's7' not in after
        assert all(re.search(r'\blabel l'+str(label)+r'\b',after) for label in (2,3,4,5,8,9))
        (output/f'pixel{index}.asm').write_text(text)
        (output/f'pixel{index}-assembled.asm').write_text(after)
        replacement[index] = raw2
        match=re.search(r'approximately (\d+) instruction slots',after);assert match, after[-200:]
        disassembler_slots=int(match[1])
        slots=instruction_slots(text)
        lrp_count=len(re.findall(r'^\s*lrp\s',text,flags=re.M))
        assert slots==disassembler_slots+lrp_count, (index,slots,disassembler_slots,lrp_count)
        native_slots=instruction_slots(before)
        # These ranges describe this prototype only. Shared leaf costs now live
        # outside the proxy-only range, so the old dispatch lower-bound metric
        # is inapplicable to the equivalent-rewrite investigation.
        routines=text[text.index('    label l5\n'):text.index('    label l4\n')]
        proxy_body_slots=instruction_slots(routines)
        sections = re.split(r'^    label (l\d+)\n',text,flags=re.M)
        section_slots = {'main':instruction_slots(sections[0])}
        section_slots.update({sections[n]:instruction_slots(sections[n+1])
                              for n in range(1,len(sections),2)})
        assert sum(section_slots.values()) == slots
        details.append(dict(index=index,sha256=hashlib.sha256(raw2).hexdigest(),bytes=len(raw2),slots=slots,
                            disassembler_approximate_slots=disassembler_slots,
                            documented_lrp_slot_correction=lrp_count,
                            native_slots=native_slots,proxy_body_slots=proxy_body_slots,
                            routine_instruction_slots=section_slots,
                            static_ps3_constraints=static_constraints,
                            reference_listing_sha256=hashlib.sha256(reference_listing.encode()).hexdigest(),
                            reference_bytecode_sha256=hashlib.sha256(reference_raw).hexdigest(),
                            generated_listing_sha256=hashlib.sha256(after.encode()).hexdigest(),
                            rewrite=rewrite_receipt))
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
    (output/'verification.json').write_text(json.dumps(dict(sha256=digest,base=BASE,patched=details,untouched_fragments_bindings_techniques=True,accepted_native_scenery_car_instructions_unchanged=False,semantic_validation_required=True,no_new_sampler=True,required_instruction_slots=maximum,baseline_ps3_minimum=512,compatible_instruction_budget=maximum<=512,runtime_integration_requires_paired_asi=True,runtime_activation_verified=False,gameplay_tested=False),indent=2))
    print('Proxy278 shader:',digest,flush=True)

if __name__ == '__main__':
    if sys.argv[1]=='--build': build(Path(sys.argv[2]))
    elif sys.argv[1]=='--verify':
        output=Path(sys.argv[2]);data=(output/'deferred_lighting.fxc').read_bytes()
        verification=json.loads((output/'verification.json').read_text()); assert hashlib.sha256(data).hexdigest()==verification['sha256']
        assert len(verification['patched'])==len(SELECTED)
        print(json.dumps(verification,indent=2))
        print('PAIRED_SHADER_BASE64='+base64.b64encode(data).decode())
    elif sys.argv[1]=='--math':
        from ShaderMath278 import verify
        verify(Path(sys.argv[2]),Path(sys.argv[3]))
    elif sys.argv[1]=='--accept':
        verification=json.loads((Path(sys.argv[2])/'verification.json').read_text())
        maximum=verification['required_instruction_slots']
        assert maximum <= 512, f'Incompatible prototype: {maximum} slots exceeds retained 512-slot ceiling; runtime disabled'
    else: raise SystemExit('Expected --build, --verify, --math or --accept')
