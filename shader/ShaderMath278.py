"""CPU differential checks of actual D3D-disassembled production assembly.

This is an instruction interpreter, not a second hand-written shadow formula.
It checks float32 operation order, control flow and texture-coordinate traces.
Synthetic textures exercise math/filtering; they are not GPU/visual acceptance.
Only an authorized sealed offline worker executes this harness.
"""
import ctypes, functools, hashlib, json, math, os, random, re, struct, subprocess, time
from pathlib import Path


def f32(x):
    return ctypes.c_float(x).value


def inv(x):
    return 1.0/x if x else math.copysign(math.inf, x)


def equal(a, b):
    if math.isnan(a) or math.isnan(b):
        return math.isnan(a) and math.isnan(b)
    return a == b


@functools.lru_cache(maxsize=None)
def operand(s):
    """Cache syntax only; every read still uses the current register values."""
    inverted=s.startswith('!')
    raw=s[1:] if inverted else s
    match=re.fullmatch(r'(-?)([A-Za-z][A-Za-z0-9]*)(_abs)?(?:\.([xyzw]+))?',raw)
    assert match,s
    neg,name,absolute,swizzle=match.groups()
    if swizzle:
        if len(swizzle)==1:swizzle*=4
        assert len(swizzle)==4,s
        swizzle=tuple('xyzw'.index(k) for k in swizzle)
    if inverted:assert name=='p0'
    return neg,name,absolute,swizzle,inverted


class Program:
    def __init__(self, text):
        self.code = []
        self.constants = {}
        self.labels = {}
        self.ends = {}
        self.otherwise = {}
        self.predicates = {}
        stack = []
        for line in text.splitlines():
            line = line.split('//')[0].strip()
            if not line:
                continue
            predicate=None
            if line.startswith('('):
                predicate,line=line.split(') ',1)
                predicate=predicate[1:]
                assert re.fullmatch(r'!?p0(?:\.[xyzw])?',predicate)
            op, _, args = line.partition(' ')
            args = [s.strip() for s in args.split(',') if s.strip()]
            if op in ('ps_3_0',) or op.startswith('dcl'):
                continue
            if op in ('def', 'defi'):
                self.constants[args[0]] = [f32(float(s)) for s in args[1:]]
                continue
            if op == 'label':
                self.labels[args[0]] = len(self.code)
                continue
            i = len(self.code)
            if predicate is not None:
                self.predicates[i]=predicate
                assert op not in ('texld','texldl'), 'No predicated texture model is claimed'
            self.code.append((op, args))
            if op.startswith('if_') or op == 'rep':
                stack.append(i)
            elif op == 'else':
                self.otherwise[stack[-1]] = i
            elif op in ('endif', 'endrep'):
                start = stack.pop()
                self.ends[start] = i
                self.ends[i] = start
                if start in self.otherwise:
                    self.ends[self.otherwise[start]] = i
        assert not stack
        self.kernel_entries = {position:name for name,position in self.labels.items()
                               if name in ('l6','l7')}
        if 'l9' in self.labels and 'l6' not in self.labels:
            branches = [i for i,(op,args) in enumerate(self.code)
                        if i>=self.labels['l9'] and op=='if_lt' and args==['r19.w','c138.x']]
            if branches:
                assert len(branches)==1
                branch = branches[0]
                self.kernel_entries.update({branch+1:'l6',self.otherwise[branch]+1:'l7'})

    def run(self, seed, entry=None, fused=False, texture_mode=0,nan_minmax_mode=0,texture_values=None):
        # Shader registers already contain binary32 values. In particular an
        # extracted guard entry has no preceding MOV to round a Python fixture
        # literal; its copied/clamped value must subtract the same binary32
        # input, rather than an artificial unrounded Python double.
        regs = {k:[f32(x) for x in v] for k,v in seed.items()}
        regs.update({k:list(v) for k,v in self.constants.items()})
        samples = []
        called = []
        shape_records = []
        selected_kernels = []
        published_kernels = []
        current_kernel = None
        predicate_mask = [True]*4

        def read(s):
            neg,name,absolute,swizzle,inverted=operand(s)
            v = regs.get(name, (0.0,)*4)
            if swizzle:
                v = [v[k] for k in swizzle]
            if absolute:
                v = [abs(x) for x in v]
            if neg:
                v = [-x for x in v]
            if inverted:
                assert name == 'p0'
                v = [float(not x) for x in v]
            return v

        def write(s, value, saturated=False):
            name, _, mask = s.partition('.')
            mask = mask or 'xyzw'
            v = regs.setdefault(name, [0.0]*4)
            for k in mask:
                j = 'xyzw'.index(k)
                if not predicate_mask[j]:
                    continue
                x = value[j]
                if saturated:
                    x = min(1.0, max(0.0, x))
                v[j] = f32(x)

        pc = self.labels[entry] if entry else 0
        calls = []
        repeats = []
        steps = 0
        while pc < len(self.code):
            steps += 1
            assert steps < 30000, 'Unbounded generated control flow'
            if pc in self.kernel_entries:
                current_kernel = self.kernel_entries[pc]
                selected_kernels.append(current_kernel)
            op, args = self.code[pc]
            predicate_mask = (read(self.predicates[pc]) if pc in self.predicates else [True]*4)
            if (op=='min' and args==['r31.w','r31.w','r24.y']
                    and pc in self.predicates and self.predicates[pc] in ('p0.y','!p0.y')
                    and predicate_mask[3]):
                assert current_kernel in ('l6','l7')
                published_kernels.append(current_kernel)
            if op.startswith('if_'):
                a, b = read(args[0])[0], read(args[1])[0]
                good = {'eq':a == b, 'ne':a != b, 'lt':a < b,
                        'le':a <= b, 'gt':a > b, 'ge':a >= b}[op[3:]]
                if not good:
                    pc = self.otherwise.get(pc, self.ends[pc])
            elif op == 'else':
                pc = self.ends[pc]
            elif op == 'rep':
                count = int(read(args[0])[0])
                assert 0 <= count <= 16
                if count:
                    repeats.append([pc, count])
                else:
                    pc = self.ends[pc]
            elif op == 'endrep':
                repeats[-1][1] -= 1
                if repeats[-1][1]:
                    pc = repeats[-1][0]
                else:
                    repeats.pop()
            elif op in ('call','callnz'):
                if op == 'call' or read(args[1])[0] != 0:
                    called.append(args[0])
                    if args[0] == 'l9':
                        shape_records.append(tuple(regs['r18']+regs['r19']))
                    calls.append(pc)
                    assert len(calls) <= 4, 'PS3 static call nesting exceeded'
                    pc = self.labels[args[0]]-1
            elif op == 'ret':
                if not calls:
                    break
                pc = calls.pop()
            elif op != 'endif':
                saturated = op.endswith('_sat')
                op = op.removesuffix('_sat')
                src = [read(s) for s in args[1:] if not s.startswith('s')]
                if op.startswith('setp_'):
                    a,b = src
                    fn = {'eq':lambda x,y:x==y, 'ne':lambda x,y:x!=y,
                          'lt':lambda x,y:x<y, 'le':lambda x,y:x<=y,
                          'gt':lambda x,y:x>y, 'ge':lambda x,y:x>=y}[op[5:]]
                    value = [float(fn(x,y)) for x,y in zip(a,b)]
                elif op in ('texld', 'texldl'):
                    coord = read(args[1]); sampler = args[2]
                    samples.append((sampler, tuple(coord)))
                    x, y = coord[:2]
                    # Include constant, sloped and discontinuous depth maps.
                    if texture_values is not None and sampler in texture_values:
                        fixture = texture_values[sampler]
                        assert len(fixture)==4 and all(math.isfinite(v) for v in fixture)
                        value = [f32(v) for v in fixture]
                    elif not math.isfinite(x+y):
                        value = [math.nan]*4
                    elif texture_mode == 0:
                        value = [0.2, 0.3, 0.4, 0.8]
                    elif texture_mode == 1:
                        value = [f32(0.5+0.4*math.sin(x*13+y*7)), 0.2, 0.7, 0.8]
                    else:
                        value = [0.1 if (math.floor(x*97)+math.floor(y*71)) % 2 else 0.9, 0.4, 0.6, 0.8]
                elif op in ('mov', 'abs'):
                    value = src[0] if op == 'mov' else [abs(x) for x in src[0]]
                elif op in ('add', 'mul', 'min', 'max', 'slt', 'sge'):
                    a,b = src
                    fn = {'add':lambda x,y:x+y, 'mul':lambda x,y:x*y,
                          'min':min, 'max':max, 'slt':lambda x,y:float(x<y),
                          'sge':lambda x,y:float(x>=y)}[op]
                    value = [fn(x,y) for x,y in zip(a,b)]
                    if op in ('min','max') and nan_minmax_mode==3:
                        # Microsoft's PS3 pseudocode uses < for MIN and >=
                        # for MAX. Unordered comparisons select src1; MIN
                        # equality does too. Keep every original mode as well.
                        value = [(x if (x<y if op=='min' else x>=y) else y)
                                 for x,y in zip(a,b)]
                    elif op in ('min','max') and nan_minmax_mode:
                        for lane,(x,y) in enumerate(zip(a,b)):
                            if math.isnan(x) or math.isnan(y):
                                value[lane] = (math.nan if nan_minmax_mode==2 else
                                               (y if math.isnan(x) else x))
                elif op in ('mad', 'lrp', 'cmp'):
                    a,b,d = src
                    if op == 'mad':
                        value = [x*y+z if fused else f32(x*y)+z for x,y,z in zip(a,b,d)]
                    elif op == 'lrp':
                        value = [f32(x*y)+f32(f32(1.0-x)*z) for x,y,z in zip(a,b,d)]
                    else:
                        value = [y if x >= 0 else z for x,y,z in zip(a,b,d)]
                elif op.startswith('dp'):
                    n = {'dp2add':2, 'dp3':3, 'dp4':4}[op]
                    a,b = src[:2]
                    products = [f32(a[j]*b[j]) for j in range(n)]
                    v = products[0]
                    for x in products[1:]:
                        v = f32(v+x)
                    if op == 'dp2add':
                        v = f32(v+src[2][0])
                    value = [v]*4
                elif op in ('rcp', 'rsq', 'frc', 'log', 'exp', 'pow'):
                    x = src[0][0]
                    if op == 'rcp':
                        v = inv(x)
                    elif op == 'rsq':
                        v = inv(math.sqrt(abs(x)))
                    elif op == 'frc':
                        value = [x-math.floor(x) if math.isfinite(x) else math.nan for x in src[0]]
                    elif op == 'log':
                        v = math.log2(abs(x)) if x else -math.inf
                    elif op == 'exp':
                        v = 2.0**x
                    else:
                        try:
                            v = abs(x)**src[1][0]
                        except (OverflowError, ZeroDivisionError):
                            v = math.inf
                    if op != 'frc':
                        value = [v]*4
                elif op == 'nrm':
                    a = src[0]
                    norm = math.sqrt(sum(x*x for x in a[:3]))
                    value = [x*inv(norm) for x in a]
                elif op == 'sincos':
                    x = src[0][0]
                    value = [math.cos(x), math.sin(x), 0.0, 0.0]
                else:
                    raise AssertionError(('Unhandled production instruction',op))
                write(args[0], value, saturated)
            pc += 1
        assert not calls and not repeats
        self.last_steps = steps
        self.last_calls = called
        self.last_shape_records = shape_records
        self.last_selected_kernels = selected_kernels
        self.last_published_kernels = published_kernels
        return regs, samples


def compare(a, b, seed, outputs, signed_zero=False, **kw):
    ra, ta = a.run(seed, **kw)
    rb, tb = b.run(seed, **kw)
    assert len(ta) == len(tb), ('Sample count changed', len(ta), len(tb),kw,
                              'proxy marker',seed.get('c180'),
                              'car marker',seed.get('c150'))
    for left,right in zip(ta,tb):
        assert left[0] == right[0] and all(equal(x,y) for x,y in zip(left[1],right[1])), ('Sample trace changed',left,right,kw)
    for name,mask in outputs:
        for k in mask:
            j = 'xyzw'.index(k)
            x,y = ra.get(name,[0.0]*4)[j],rb.get(name,[0.0]*4)[j]
            assert equal(x,y), ('Production math changed',name,k,x,y,kw,seed)
            if signed_zero and x==0 and y==0:
                assert math.copysign(1,x)==math.copysign(1,y), (
                    'Production zero sign changed',name,k,x,y,kw,seed)
    return ra, ta


def seed_state(rng):
    s = {f'r{j}':[f32(rng.uniform(-2,2)) for _ in range(4)] for j in range(32)}
    s.update({f'c{j}':[f32(rng.uniform(0.1,1.0)) for _ in range(4)] for j in range(224)})
    s['vPos'] = [f32(rng.uniform(0,1920)), f32(rng.uniform(0,1080)), 0.0, 0.0]
    s['v0'] = [0.1, 0.2, 1.0, 1.0]
    s['v9'] = [0.0, -1.0, 0.5, 1.0]
    s['c209'] = [1.0, 1.0, 0.5, 10.0]
    s['c149'] = [0.5, 0.1, 1.0, 1.0]
    s['c150'] = [216.0, -216.0, 1.0, 1.0]
    s['c180'] = [278.0, -278.0, 4.0, 12.0]
    s['c155'] = [0.3, -0.6, 0.0, 0.0]
    for j in range(4):
        s[f'c{151+j}'] = [float(j), 0.0, 0.0, 1.8]
    for j in range(12):
        s[f'c{156+2*j}'] = [float(j-5), 0.0, 0.0, 0.4]
        s[f'c{157+2*j}'] = [1.0, 0.0, 0.6, 0.8] if j%2 else [float(j-5), 0.0, 2.0, -1.0]
    for j in range(3):
        s[f'c{143+2*j}'] = [float(j-1), 0.0, 0.5, 242.0]
        s[f'c{144+2*j}'] = [1.0, 0.0, 0.7, 0.6]
    return {k:[f32(x) for x in v] for k,v in s.items()}


def bank_key(seed):
    return struct.pack('<96f',*(x for j in range(24) for x in seed[f'c{156+j}']))


class PackedProgram(Program):
    """Use the actual compiled production upload for every complete shader run."""
    banks = {}
    auxiliary = {}
    def __init__(self,text):
        super().__init__(text)
        # These are immutable instruction-shape facts, formerly rescanned for
        # every direct probe. No register values or numeric results are cached.
        self.direct_car_header344=('mov r12.y, c155.z' not in text and
                                   'mul oC0, r28, r17.wwwx' in text)
        self.maps_taper=any(op=='mad' and args==['r20.x','r25.z','c155.w','r20_abs.x']
                            for op,args in self.code)
        self.maps_proxy=any(op=='min' and args==['r31.w','r31.w','r24.y']
                            for op,args in self.code)
    def run(self, seed, **kw):
        packed = self.banks[bank_key(seed)]
        converted = dict(seed)
        converted.update({f'c{156+j}':packed[4*j:4*j+4] for j in range(24)})
        if self.auxiliary:
            converted['c155']=list(seed['c155'][:2])+self.auxiliary[struct.pack('<f',seed['c149'][1])]
            if self.direct_car_header344:
                converted['c149']=list(seed['c149'])
                converted['c149'][1]=converted['c155'][2]
        if kw.get('entry')=='l3' and self.maps_taper:
            # Direct L3 probes supply the logical taper parameter that the
            # original caller placed in r13.W. Its production caller now
            # exposes that same value through c155.W; full runs use the real
            # compiled upload without this direct-entry parameter mapping.
            converted['c155']=list(converted['c155'])
            converted['c155'][3]=seed['r13'][3]
        # Direct-entry probes address the logical primitive accumulator. Full
        # shaders execute their actual caller initialization and need no map.
        renamed=kw.get('entry') in ('l5','l6','l7','l9') and self.maps_proxy
        if renamed:
            converted['r31']=list(seed['r31'])
            converted['r31'][3]=seed['r17'][3]
        result,trace=super().run(converted,**kw)
        if renamed:
            assert equal(result['r17'][3],f32(seed['r17'][3])), 'Proxy overwrote retained car factor'
            if result['r17'][3]==0 and seed['r17'][3]==0:
                assert math.copysign(1,result['r17'][3])==math.copysign(1,seed['r17'][3])
            result['r17']=list(result['r17'])
            result['r17'][3]=result['r31'][3]
        return result,trace


def production_kernel(text,label):
    """Direct tests execute actual assembled bodies, including inlined kernels."""
    if label not in ('l6','l7') or f'    label {label}\n' in text:
        return PackedProgram(text)
    program = Program(text)
    branch = next(i for i,(op,args) in enumerate(program.code)
                  if i>=program.labels['l9'] and op=='if_lt' and args==['r19.w','c138.x'])
    start,finish = ((branch+1,program.otherwise[branch]) if label=='l6' else
                    (program.otherwise[branch]+1,program.ends[branch]))
    def instructions(begin,end):
        # Preserve instruction predicates when extracting an actual body.
        return ''.join('    '+('('+program.predicates[i]+') ' if i in program.predicates else '')+
                       program.code[i][0]+' '+', '.join(program.code[i][1])+'\n'
                       for i in range(begin,end))
    body = instructions(start,finish)
    # A justified branch convergence keeps its actual common assembled tail
    # outside both bodies. Direct-entry tests execute that tail too, while
    # still excluding the enclosing count gate and ordinal increment.
    count_branches = [i for i,(op,args) in enumerate(program.code)
                      if program.labels['l9']<=i<branch and op=='if_lt'
                      and args==['r13.x','r29.w']]
    if count_branches:
        assert len(count_branches)==1
        shared_end=program.ends[count_branches[0]]
    else:
        # These direct primitive entries have always excluded the dispatcher
        # count gate. Supply its admitted precondition for the retained store
        # predicate. Complete L9 probes below execute the actual varying gate.
        admission=[i for i,(op,args) in enumerate(program.code)
                   if program.labels['l9']<=i<branch and op=='setp_lt'
                   and args==['p0.y','r13.x','r29.w']]
        assert len(admission)==1
        shared_end=next(i for i,(op,args) in enumerate(program.code)
                        if i>program.ends[branch] and op=='add'
                        and args==['r13.x','r13.x','c138.y'])
        body='    setp_lt p0.y, c138.x, c138.y\n'+body
    shared_start=program.ends[branch]+1
    assert shared_start<=shared_end
    body += instructions(shared_start,shared_end)
    defs = '\n'.join(line for line in text.splitlines() if line.strip().startswith(('def ','defi ')))+'\n'
    leaves = text[min(text.index('    label '+name+'\n') for name in ('l2','l4','l8','l10','l11','l12','l14')):]
    return PackedProgram(defs+f'    label {label}\n'+body+'    ret\n'+leaves)


def compiled_banks(executable):
    rng = random.Random(2780619)
    base = seed_state(rng)
    packets = [bank_key(base)]
    # Distinct records and rows, signed zeros, subnormals, extremes and finite
    # random values detect both a wrong bank and a wrong matrix/swizzle lane.
    edges = [0.0,-0.0,1e-40,-1e-40,1e-30,-1e-30,1.0,-1.0,
             f32(3.4028234e38),f32(-3.4028234e38),1e-4,-1e-4]
    for case in range(96):
        values = [f32(rng.uniform(-20,20)) if case%2 else edges[(case+j)%len(edges)]
                  for j in range(96)]
        packets.append(struct.pack('<96f',*values))
    for case in range(32):
        values = []
        for record in range(12):
            x = f32(rng.uniform(-3,3))
            zero = -0.0 if (record+case)%2 else 0.0
            radius = (0.0,0.0001,0.25,0.4)[(record+case)%4]
            values += [x,zero,zero,radius]
            values += ([x,zero,(zero,0.0001,2.0)[case%3],-1.0]
                       if record%2 else [1.0,zero,radius,radius])
        packets.append(struct.pack('<96f',*values))
    requests = [(12,p) for p in packets]
    requests += [(n,packets[0][:n*32]) for n in range(12)]
    requests += [(13,packets[0]+bytes(32))]
    # Every lane, including the last/inactive record, must reject nonfinites.
    for lane in range(96):
        for value in (math.nan,math.inf,-math.inf):
            values = list(struct.unpack('<96f',packets[0]));values[lane] = value
            requests.append((12,struct.pack('<96f',*values)))
    data = b''.join(struct.pack('<I',n)+p for n,p in requests)
    run = subprocess.run([str(executable),'--pack-bank278'],input=data,
                         stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True,timeout=30)
    width = 4+24*16
    assert len(run.stdout) == len(requests)*width
    accepted = 0
    for index,(n,packet) in enumerate(requests):
        reply = run.stdout[index*width:(index+1)*width]
        ok = struct.unpack('<I',reply[:4])[0]
        values = struct.unpack('<'+str(n*8)+'f',packet)
        expected_ok = n<=12 and all(math.isfinite(x) for x in values)
        assert ok == expected_ok, ('Production packer validation',index,n,ok)
        expected = bytearray(384)
        if expected_ok:
            for record in range(n):
                for lane in range(8):
                    target = ((record%3)*8+lane)*4+record//3
                    expected[target*4:target*4+4] = packet[(record*8+lane)*4:(record*8+lane+1)*4]
            accepted += 1
        assert reply[4:] == expected, ('Production packer changed lane bits',index)
        if n==12 and ok:
            PackedProgram.banks[packet] = list(struct.unpack('<96f',reply[4:]))
    return packets,dict(requests=len(requests),accepted=accepted,
                        nonfinite_rejections=96*3,bit_exact_packing=True)


def verify(output,packer):
    started=time.perf_counter()
    assert (os.environ.get('COMPUTERNAME','').upper() == 'AUSTIN-SERVER'
            or os.environ.get('LS_BACKGROUND_LOCAL278') == '1')
    output = Path(output)
    receipt = json.loads((output/'verification.json').read_text())
    import sys
    sys.path.insert(0,str(Path(__file__).resolve().parent/'tools'))
    from inspect_fxc18 import Fxc
    from disassemble_fxc18 import listing
    container = Fxc(output/'deferred_lighting.fxc')
    metadata = container.read()
    assert hashlib.sha256(container.data).hexdigest() == receipt['sha256']
    # Check the interpreter's masks, swizzles, branches, bounded repeats and
    # scalar broadcast against small independent arithmetic expectations.
    sanity = Program('''def c0, 1, 2, 3, 4
defi i0, 2, 0, 0, 0
mov r0, c0.wzyx
rep i0
add r0.xy, r0, c0.x
endrep
if_eq r0.x, r0.y
mov r0.z, c0.x
else
mul r0.z, r0.x, r0.y
endif
ret
''')
    actual,_ = sanity.run({})
    assert actual['r0'] == [6.0,5.0,30.0,1.0]
    predicates = Program('''def c0, 0, 1, 0, 0
setp_lt p0, r0, c0.x
callnz l0, p0.x
callnz l1, !p0.y
callnz l0, p0.z
callnz l1, !p0.z
ret
label l0
add r1.x, r1.x, c0.y
ret
label l1
add r1.y, r1.y, c0.y
ret
''')
    actual,_ = predicates.run({'r0':[-1.0,0.0,math.nan,3.0]})
    assert actual['p0'] == [1.0,0.0,0.0,0.0]
    assert actual['r1'] == [1.0,2.0,0.0,0.0]
    assert predicates.last_calls == ['l0','l1','l1']
    masked=Program('''def c0, 0, 1, 2, 3
setp_lt p0, r0, c0.x
(p0) mov r1, c0.y
(!p0.x) add r2, r2, c0.z
ret
''')
    masked_result,_=masked.run({'r0':[-1.0,0.0,math.nan,-0.1],
                               'r1':[4.0,5.0,6.0,7.0],'r2':[8.0]*4})
    assert masked_result['r1']==[1.0,5.0,6.0,1.0]
    assert masked_result['r2']==[8.0]*4
    policies=Program('min r0, r1, r2\nmax r3, r1, r2\nret\n')
    actual,_=policies.run({'r1':[math.nan,-0.0,0.0,1.0],
                           'r2':[2.0,0.0,-0.0,math.nan]},nan_minmax_mode=3)
    assert actual['r0'][0]==2 and actual['r3'][0]==2
    assert math.isnan(actual['r0'][3]) and math.isnan(actual['r3'][3])
    assert math.copysign(1,actual['r0'][1])==1 and math.copysign(1,actual['r0'][2])==-1
    assert math.copysign(1,actual['r3'][1])==-1 and math.copysign(1,actual['r3'][2])==1
    bank_packets,bank_receipt = compiled_banks(packer)
    auxiliary_inputs=[]
    if any(r['rewrite'].get('uniform_car_auxiliary') for r in receipt['patched']):
        aux_rng=random.Random(2781019)
        auxiliary_inputs=[f32(x) for x in (0.1,0.0,-0.0,1e-40,-1e-40,1e-30,-1e-30,
                          0.001,-0.001,0.05,0.5,1.0,1.999,2.0,2.001,-2.0,
                          31.999,32.0,32.001,1e30,-1e30,math.nan,math.inf,-math.inf)]
        auxiliary_inputs += [f32(aux_rng.uniform(-100,100)) for _ in range(128)]
        request=b''.join(struct.pack('<f',v) for v in auxiliary_inputs)
        response=subprocess.run([str(packer),'--pack-aux278'],input=request,
                    stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True,timeout=30).stdout
        assert len(response)==len(auxiliary_inputs)*8
        for n,value in enumerate(auxiliary_inputs):
            PackedProgram.auxiliary[struct.pack('<f',value)]=list(struct.unpack('<2f',response[n*8:n*8+8]))
    rng = random.Random(2780319)
    edge_rng = random.Random(2780719)
    pair_rng = random.Random(2780819)
    counts = dict(full_shader=0, analytic=0, shape_dispatch=0, native_filter=0, native_region=0, marker_state=0,
                  texture_samples=0, mutation_canaries=0,bank_decode=0,count_guard=0,scenery_fade=0,
                  marker_guard=0,policy_full_shader=0,policy_analytic=0,policy_texture_samples=0,
                  paired_length_edges=0,reciprocal_edges=0,box_radius_edges=0,uniform_car_auxiliary=0,
                  uniform_auxiliary_suffix=0,inactive_factor_edges=0,angle_dot_edges=0,
                  projection_mode_edges=0,prop_admission_edges=0,self_plane_edges=0,
                  native_decode_edges=0)
    nontrivial = set()
    interpreted_steps = []
    def progress(stage,index):
        # A killed/timed-out process must not be mistaken for a numerical
        # verdict. Leave a sparse per-fragment receipt without changing the
        # worker's 180-second limit or contaminating the final JSON stdout.
        (output/'math-progress278.json').write_text(json.dumps(dict(
            passed=False,stage=stage,fragment=index,counts=counts,
            completed_fragments=[r['index'] for r in interpreted_steps],
            elapsed_seconds=time.perf_counter()-started),indent=2))
    for row in receipt['patched']:
        index = row['index']
        progress('fragment-start',index)
        before = (output/f'pixel{index}-reference-assembled.asm').read_text()
        after = (output/f'pixel{index}-assembled.asm').read_text()
        frag = metadata['pixel'][index]
        raw = container.data[frag['offset']:frag['offset']+frag['size']]
        reference_raw = (output/f'pixel{index}-reference.bin').read_bytes()
        assert hashlib.sha256(raw).hexdigest() == row['sha256']
        assert hashlib.sha256(reference_raw).hexdigest() == row['reference_bytecode_sha256']
        assert listing(raw) == after and listing(reference_raw) == before
        assert hashlib.sha256(before.encode()).hexdigest() == row['reference_listing_sha256']
        assert hashlib.sha256(after.encode()).hexdigest() == row['generated_listing_sha256']
        a,b = Program(before),PackedProgram(after)
        if row['rewrite'].get('predicated_prop_admission') or row['rewrite'].get('uniform_prop_guard344'):
            for ordinal in (math.nan,math.inf,-math.inf,-1.0,-0.0,0.0,0.5,1.0,11.0,12.0):
                for count in (math.nan,math.inf,-math.inf,-1.0,-0.0,0.0,0.5,1.0,11.5,12.0):
                    for factor in (2.0,1.0,0.25,-0.0,math.nan,math.inf):
                        for shape_type in (-1.0,0.6):
                            s=seed_state(pair_rng)
                            s['r13'][0]=ordinal;s['r29'][3]=count
                            s['r15']=[0.1,0.0,0.8,0.0];s['r16']=[-1.0,0.0,2.0,0.0]
                            s['r18']=[0.0,0.0,0.0,0.4];s['r19']=[1.0,0.0,0.7,shape_type]
                            s['r12']=[0.5,0.1,1.0,1.0];s['r17']=[1.0,0.0,0.0,factor]
                            for fused in (False,True):
                                compare(a,b,s,[('r17','w'),('r13','x')],entry='l9',fused=fused,
                                        nan_minmax_mode=3,signed_zero=True)
                                counts['prop_admission_edges']+=1
            if index==receipt['patched'][0]['index']:
                mutation=(after.replace('if_lt r13.x, r29.w','if_ge r13.x, r29.w',1)
                          if row['rewrite'].get('uniform_prop_guard344') else
                          after.replace('(p0.y) min r31.w','(!p0.y) min r31.w',1))
                assert mutation!=after
                broken=PackedProgram(mutation)
                s=seed_state(pair_rng);s['r13'][0]=0.0;s['r29'][3]=0.0
                s['r17'][3]=2.0;s['r19'][3]=0.6
                try:compare(b,broken,s,[('r17','w')],entry='l9')
                except AssertionError:counts['mutation_canaries']+=1
                else:raise AssertionError('Prop admission predicate mutation was missed')
        if row['rewrite'].get('selected_projection_scale'):
            def projection_region(text):
                defs='\n'.join(line for line in text.splitlines() if line.strip().startswith(('def ','defi ')))+'\n'
                begin=text.index('    mov r6.z, c0.z\n')
                end=text.index('    mad r4.xyz, v0, -r0.w, c1.w\n',begin)
                # Candidate's retained alpha is an actual caller precondition.
                precondition=('    mov r28.w, c1.x\n' if text==after else '')
                if precondition:assert text.count(precondition)==1
                return defs+precondition+text[begin:end]+'    ret\n'
            pa_text,pb_text=projection_region(before),projection_region(after)
            pa,pb=Program(pa_text),Program(pb_text)
            for control in (math.nan,math.inf,-math.inf,-0.0,0.0,1.999,2.0,
                            f32(2+2**-22),2.001,3.0,-1.0,1e30):
                for ratio in (math.nan,math.inf,-math.inf,-1.0,-0.0,0.0,0.5,1.0):
                    for depth in (math.nan,math.inf,-math.inf,-0.0,0.0,1e-30,-1e-30,1.0):
                        s=seed_state(pair_rng);s['c78'][0]=control;s['c83'][0]=ratio;s['r2'][3]=depth
                        for fused in (False,True):
                            compare(pa,pb,s,[('r6','xyzw')],fused=fused,signed_zero=True,texture_mode=2)
                            counts['projection_mode_edges']+=1
            s=seed_state(pair_rng);s['c78'][0]=3.0;s['c83'][0]=0.5;s['r2'][3]=1.0
            s['r4']=[1.0,2.0,3.0,0.0];s['r1']=[0.2,0.3,0.0,0.0]
            for target,replacement in (
                ('cmp r3.w, r6.z, r31.y, r3.w','cmp r3.w, r6.z, r3.w, r31.y'),
                ('mov r28.w, c1.x','mov r28.w, c1.z')):
                changed=pb_text.replace(target,replacement,1);assert changed!=pb_text
                try:compare(pb,Program(changed),s,[('r6','xyzw')],texture_mode=2)
                except AssertionError:counts['mutation_canaries']+=1
                else:raise AssertionError(('Native projection mutation was missed',target))
        if row['rewrite'].get('zero_add_angle_dots'):
            defs='\n'.join(line for line in before.splitlines() if line.strip().startswith(('def ','defi ')))+'\n'
            dots=re.findall(r'^ +dp3 (r26\.(?:xz|x|y)), (vPos_abs\.[xyzw]{4}), (c\d+)\.([xyzw]{4})\n',after,re.M)
            assert len(dots)==2
            for dest,src,reg,swizzle in dots:
                original_dot=re.search(r'^ +dp2add (r\d+\.[xyzw]), vPos(?:\.[xyzw]{4})?, '+reg+r'(?:\.[xyzw]{4})?, '+reg+r'\.[xyzw]\n',before,re.M)
                assert original_dot
                da=Program(defs+original_dot[0]+f'    mov r0.x, {original_dot[1]}\n    ret\n')
                db=Program(defs+f'    dp3 {dest}, {src}, {reg}.{swizzle}\n    mov r0.x, {dest[:5]}\n    ret\n')
                for x in (0.0,-0.0,0.5,1.5,255.5,4095.5,16383.5):
                    for y in (0.0,-0.0,0.5,1.5,255.5,4095.5,16383.5):
                        compare(da,db,{'vPos':[x,y,0.0,0.0]},[('r0','x')],signed_zero=True)
                        counts['angle_dot_edges']+=1
        if row['rewrite'].get('uniform_car_auxiliary'):
            begin=before.index('          mul r13.w, r12.y, c138.z\n')
            end=before.index('          mul r13.w, r13.w, c185.w\n',begin)+len('          mul r13.w, r13.w, c185.w\n')
            defs='\n'.join(line for line in before.splitlines() if line.strip().startswith(('def ','defi ')))+'\n'
            original=Program(defs+before[begin:end]+'    ret\n')
            for value in auxiliary_inputs:
                actual=PackedProgram.auxiliary[struct.pack('<f',value)]
                expected,_=original.run({'r12':[0.0,value,0.0,0.0]})
                for cpu,gpu in zip(actual,(expected['r12'][1],expected['r13'][3])):
                    assert equal(cpu,gpu),('Production uniform decode changed',value,cpu,gpu)
                    if cpu==0 and gpu==0:
                        assert math.copysign(1,cpu)==math.copysign(1,gpu), ('Production uniform zero sign changed',value,cpu,gpu,actual,expected)
                counts['uniform_car_auxiliary']+=1
        if row['rewrite'].get('retained_input_reciprocal'):
            # Execute the real original main instruction as the precondition
            # of each extracted suffix. Audit the entire retained write set.
            original_rcp = re.findall(r'^    rcp r\d+\.[xyzw], v0.w\n',before,re.M)[0]
            retained_rcp = re.findall(r'^    rcp r31.z, v0.w\n',after,re.M)
            assert len(retained_rcp)==1
            assert re.findall(r'^ +\w+ r31(?:\.([xyzw]+))?,',after,re.M).count('z')==1
            assert all(mask is not None and ('z' not in mask or mask=='z')
                       for mask in re.findall(r'^ +\w+ r31(?:\.([xyzw]+))?,',after,re.M))
        if row['rewrite'].get('packed_scenery_flags'):
            def fade_region(text):
                begin=text.index('    mov r30.w, c76.x\n')
                match=re.search(r'^ +lrp (r\d+\.[xyzw]), r29.x, \1, c114.z\n',text[begin:],re.M)
                assert match
                defs='\n'.join(line for line in text.splitlines() if line.strip().startswith(('def ','defi ')))+'\n'
                return defs+text[begin:begin+match.end()]+'    ret\n',match[1]
            fa_text,result=fade_region(before);fb_text,actual_result=fade_region(after)
            assert result==actual_result
            fa,fb=Program(fa_text),Program(fb_text)
            register,component=result.split('.')
            for value in (math.nan,math.inf,-math.inf,-199.001,-199.0,-198.999,
                          -198.5,-198.001,-198.0,-197.999,-0.0,0.0,1e30):
                for factor in (0.0,0.25,1.0,math.nan,math.inf,-math.inf,-0.0):
                    s=seed_state(edge_rng);s['c76'][0]=value
                    s[register]['xyzw'.index(component)]=factor
                    for fused in (False,True):
                        compare(fa,fb,s,[(register,component),('r29','x')],fused=fused)
                        counts['scenery_fade']+=1
            mutation=fb_text.replace('mul r30.xy, r30, c182','mul r30.xy, r30, c138.y',1)
            assert mutation!=fb_text
            s=seed_state(edge_rng);s['c76'][0]=-198.5
            s[register]['xyzw'.index(component)]=0.25
            try:
                compare(fb,Program(mutation),s,[(register,component)])
            except AssertionError:counts['mutation_canaries']+=1
            else:raise AssertionError('Native fade equivalence missed reversed upper comparison')
        assert row['rewrite']['transposed_prop_bank']
        # Extract the bank decoder from actual assembled production output.
        # Stub only its callee so every decoded record, including inactive
        # rows and count-independent iteration order, can be observed directly.
        defs = '\n'.join(line for line in after.splitlines() if line.strip().startswith(('def ','defi ')))+'\n'
        if row['rewrite'].get('clamped_count_guard'):
            bounded = row['rewrite'].get('bounded_marker_packet')
            if bounded:
                match = re.search(r'^ +max (r\d+), r29, c184\n',after,re.M)
                start = match.start(); register = match[1]
                end = re.search(r'^ +dp4 '+register+r'.x, '+register+r'_abs, c138.y\n',after[start:],re.M).end()+start
            else:
                match = re.search(r'^ +max (r\d+).xy, r29.zwzw, c138.x\n',after,re.M)
                start = match.start(); register = match[1]
                end = re.search(r'^ +add '+register+r'.x, '+register+r'_abs.x, '+register+r'_abs.y\n',after[start:],re.M).end()+start
            guard = Program(defs+after[start:end]+f'    if_eq {register}.x, c138.x\n'
                            +'    mov r0.x, c138.y\n    endif\n    ret\n')
            values = [math.nan,math.inf,-math.inf,-0.0,-1e-30,-0.01,0.0,
                      0.001,1.0,3.999,4.0,4.001,11.999,12.0,12.001,1e30]
            for ped in values:
                for prop in values:
                    for mode in ((1,2,3) if bounded else (1,2)):
                        ped32,prop32 = f32(ped),f32(prop)
                        s = {'r29':[278.0,-278.0,ped32,prop32],'r0':[0.0]*4}
                        actual,_ = guard.run(s,nan_minmax_mode=mode)
                        assert actual['r0'][0] == float(0<=ped32<=4 and 0<=prop32<=12), (
                            'Production count guard',index,ped32,prop32,mode,
                            actual['r0'],actual.get(register))
                        counts['count_guard'] += 1
            if bounded:
                for component in range(4):
                    for value in values+[278.0,-278.0,4.0,12.0]:
                        packet=[278.0,-278.0,4.0,12.0]
                        packet[component]=f32(value)
                        expected=(packet[0]==278 and packet[1]==-278 and
                                  0<=packet[2]<=4 and 0<=packet[3]<=12)
                        for mode in (0,1,2,3):
                            actual,_=guard.run({'r29':packet,'r0':[0.0]*4},nan_minmax_mode=mode)
                            assert actual['r0'][0]==float(expected), (
                                'Production marker interval',index,component,value,mode,actual)
                            counts['marker_guard']+=1
                if index == receipt['patched'][0]['index']:
                    bad_text=defs+after[start:end].replace('max r26, r29, c184',
                                                         'max r26, r29, c181',1)
                    assert bad_text!=defs+after[start:end]
                    bad_guard=Program(bad_text+'    ret\n')
                    probe={'r29':[278.0,-278.0,0.0,0.0]}
                    actual,_=bad_guard.run(probe)
                    assert actual[register][0]!=0, 'Marker guard canary lost zero-count sensitivity'
                    counts['mutation_canaries']+=1
        start = re.search(r'^ +mov r30, c183\n',after,re.M).start()
        merge=('min r17.w, r17.w, r31.w' if row['rewrite'].get('independent_proxy_accumulator')
               else 'min r31.w, r31.w, r17.w')
        finish = re.search(r'^ +'+merge+r'\n',after[start:],re.M).start()+start
        decoder_text = defs+after[start:finish]+'    ret\n    label l9\n    ret\n'
        decoder = PackedProgram(decoder_text)
        for packet in bank_packets:
            values = struct.unpack('<96f',packet)
            s = seed_state(rng)
            s.update({f'c{156+j}':list(values[4*j:4*j+4]) for j in range(24)})
            decoder.run(s)
            assert len(decoder.last_shape_records) == 12
            for record,decoded in enumerate(decoder.last_shape_records):
                assert all(equal(x,y) for x,y in zip(decoded,values[record*8:record*8+8])), ('Production bank decode',index,record)
            counts['bank_decode'] += 12
        if index == receipt['patched'][0]['index']:
            mutated_text = decoder_text.replace('dp4 r18.x, r30, c156','dp4 r18.x, r30, c157',1)
            assert mutated_text != decoder_text
            mutated = PackedProgram(mutated_text)
            sensitive = seed_state(rng)
            # Use distinct row data; the real packer supplies this conversion.
            values = struct.unpack('<96f',bank_packets[2])
            sensitive.update({f'c{156+j}':list(values[4*j:4*j+4]) for j in range(24)})
            decoder.run(sensitive);mutated.run(sensitive)
            assert decoder.last_shape_records != mutated.last_shape_records
            counts['mutation_canaries'] += 1
        step_counts = [0,0]
        for n in range(48):
            s = seed_state(rng)
            s['c221'][0] = (float(n%2) if n < 36 else
                           (math.nan,math.inf,-math.inf,-0.0,-1.0,1e-30)[(n-36)//2])
            native_projection = re.search(r'if_ge (c\d+)\.x, r\d+\.z',before)
            if native_projection:
                s[native_projection.group(1)][0] = (0.0,2.0,3.0)[n%3]
            s['c180'][2:] = [float(n%5),float(n%13)]
            if n%3 == 0:
                s['c150'][0] = 0.0
            # Preserve the accepted native bypass as well as filter-on cases.
            s['c76'][0] = (-198.5, -200.0, 0.0)[n%3]
            ra,trace = compare(a,b,s,[('oC0','xyzw'),('oDepth','x')],
                               fused=bool(n%2),texture_mode=n%3)
            assert len(a.last_shape_records) == len(b.last_shape_records)
            assert all(all(equal(x,y) for x,y in zip(left,right))
                       for left,right in zip(a.last_shape_records,b.last_shape_records))
            counts['full_shader'] += 1
            counts['texture_samples'] += len(trace)
            if row['rewrite'].get('bounded_marker_packet'):
                _,policy_trace=compare(a,b,s,[('oC0','xyzw'),('oDepth','x')],
                    fused=bool(n%2),texture_mode=n%3,nan_minmax_mode=3,signed_zero=True)
                counts['policy_full_shader']+=1
                counts['policy_texture_samples']+=len(policy_trace)
            step_counts[0] += a.last_steps
            step_counts[1] += b.last_steps
        # Direct production analytic entries deliberately cover receivers on,
        # inside, outside and below primitives; parallel/zero rays; min extents;
        # upright/leaning/lying and degenerate capsules; native taper settings.
        for label in ('l3','l5','l6','l7'):
            kernel = production_kernel(after,label)
            probe_seeds = []
            if label in ('l3','l5') and row['rewrite'].get('predicated_inactive_factors'):
                admission=a
                if label=='l3':
                    # The original car admission is in its CALLER, while
                    # the rewrite moved it into L3. Execute that actual
                    # extracted caller for inactive-car comparisons. Direct
                    # L3 math probes below still exercise admitted primitives.
                    caller=re.search(r'^ +mov r18, c143\n +if_lt c189.y, r18.w\n'
                                     r' +mov r19, c144\n +call l3\n +endif\n',before,re.M)
                    assert caller
                    leaves=before[before.index('    label l3\n'):]
                    assert leaves.count('    label l3\n')==1
                    leaves=leaves.replace('    label l3\n','    label l15\n',1)
                    caller_defs='\n'.join(line for line in before.splitlines()
                                          if line.strip().startswith(('def ','defi ')))+'\n'
                    admission=Program(caller_defs+'    label l3\n'+caller[0].replace(
                        'call l3','call l15',1)+'    ret\n'+leaves)
                for height in (math.nan,math.inf,-math.inf,-0.0,0.0,-1.0,1e-30,
                               0.1,15.999,16.0,16.001,242.0):
                    for factor in (1.0,0.25,-0.0,math.nan,math.inf):
                        s=seed_state(pair_rng)
                        s['r15']=[0.1,0.0,0.8,0.0];s['r16']=[-1.0,0.0,2.0,0.0]
                        s['r18']=[0.0,0.0,0.0,height];s['r19']=[1.0,0.0,0.7,0.6]
                        s['r12']=[0.5,0.1,1.0,1.0];s['r17']=[1.0,0.0,0.0,factor]
                        if label=='l3':
                            s['c143']=list(s['r18']);s['c144']=list(s['r19'])
                        for fused in (False,True):
                            compare(admission,kernel,s,[('r17','w')],entry=label,fused=fused,
                                    nan_minmax_mode=3,signed_zero=True)
                            counts['inactive_factor_edges']+=1
                if index==receipt['patched'][0]['index']:
                    begin=after.index(f'    label {label}\n')
                    end=after.index(f'    label {"l5" if label=="l3" else "l9"}\n',begin)
                    body=after[begin:end]
                    assert body.count('(p0.x) ')==1
                    mutation=after[:begin]+body.replace('(p0.x) ','(!p0.x) ',1)+after[end:]
                    broken=production_kernel(mutation,label)
                    s=seed_state(pair_rng)
                    s['r18']=[0.0,0.0,0.0,0.0];s['r19']=[1.0,0.0,0.7,0.6]
                    s['r15']=[0.1,0.0,0.8,0.0];s['r16']=[-1.0,0.0,2.0,0.0]
                    s['r12']=[0.5,0.1,1.0,1.0];s['r17']=[1.0,0.0,0.0,2.0]
                    if label=='l3':
                        # Height zero's car taper returns one even when the
                        # gate is deliberately reversed. Use an admitted
                        # encoded car and a ray through it, outside its self
                        # exclusion, so a suppressed store is observable.
                        s['r18'][3]=242.0
                        s['r15']=[3.0,0.0,0.1,0.0]
                        s['r16']=[-6.0,0.0,0.0,0.0]
                    try:compare(kernel,broken,s,[('r17','w')],entry=label,nan_minmax_mode=3,signed_zero=True)
                    except AssertionError:counts['mutation_canaries']+=1
                    else:raise AssertionError(('Inactive-factor gate mutation was missed',label))
            for n in range(160):
                s = seed_state(rng)
                angle = rng.uniform(-math.pi,math.pi)
                s['r15'] = [f32(rng.uniform(-3,3)) for _ in range(3)]+[0.0]
                s['r16'] = [f32(rng.uniform(-8,8)) for _ in range(3)]+[0.0]
                if n%8 == 0:
                    s['r16'] = [0.0,0.0,0.0,0.0]
                elif n%8 == 1:
                    s['r16'] = [0.0,0.0,5.0,0.0]
                s['r12'] = [0.5, (n%4)*0.05, 1.0, 1.0]
                s['r13'][3] = (n%4)*0.05
                s['r17'] = [1.0,0.0,0.0,1.0]
                s['r18'] = [0.0,0.0,0.0,242.0 if label=='l3' else (1.8 if label=='l5' else 0.4)]
                s['r19'] = [f32(math.cos(angle)), f32(math.sin(angle)), 0.7, 0.6]
                if label == 'l6':
                    s['r19'] = ([0.0,0.0,0.0,-1.0], [0.0,0.0,2.0,-1.0],
                                [2.0,0.0,0.0,-1.0], [1.0,1.0,2.0,-1.0])[n%4]
                elif label == 'l7' and n%7 == 0:
                    s['r18'][3] = 0.00001
                    s['r19'][2:] = [0.0,0.00001]
                ra,_ = compare(a,kernel,s,[('r17','w')],entry=label,fused=bool(n%2))
                if math.isfinite(ra['r17'][3]):
                    nontrivial.add(round(ra['r17'][3],4))
                counts['analytic'] += 1
                if row['rewrite'].get('bounded_marker_packet'):
                    compare(a,kernel,s,[('r17','w')],entry=label,fused=bool(n%2),
                            nan_minmax_mode=3,signed_zero=True)
                    counts['policy_analytic']+=1
                probe_seeds.append(s)
            if label == 'l5':
                # A receiver inside the pedestrian's self-exclusion radius
                # projects onto the capsule at a different, still interior Z.
                # Replacing the independent self clamp with the closest clamp
                # then moves that receiver outside self exclusion. Random rays
                # often miss this conjunction and leave both factors at one.
                for receiver_z in (0.4,0.5,0.6):
                    s = seed_state(rng)
                    s['r15'] = [0.1,0.0,receiver_z,0.0]
                    s['r16'] = [-1.0,0.0,7.0,0.0]
                    s['r18'] = [0.0,0.0,0.0,1.8]
                    s['r12'] = [0.5,0.0,1.0,1.0]
                    s['r17'] = [1.0,0.0,0.0,1.0]
                    for fused in (False,True):
                        compare(a,kernel,s,[('r17','w')],entry=label,fused=fused)
                        counts['analytic'] += 1
                    probe_seeds.append(s)
            if label in ('l5','l6') and row['rewrite'].get('shared_pair_lengths'):
                for radius in (0.0,-0.0,0.0001,0.4,1.0,math.nan,math.inf,-math.inf):
                    for receiver_z in (0.0,0.4,2.0):
                        s=seed_state(pair_rng)
                        s['r15']=[0.1,0.0,receiver_z,0.0]
                        s['r16']=[-1.0,0.0,7.0,0.0]
                        s['r18']=[0.0,0.0,0.0,1.8 if label=='l5' else radius]
                        s['r19']=[0.0,0.0,2.0,-1.0]
                        s['c155']=[radius,-0.6,0.0,0.0]
                        s['r12']=[0.5,0.0,1.0,1.0]
                        s['r17']=[1.0,0.0,0.0,1.0]
                        for mode in (0,1,2,3):
                            for fused in (False,True):
                                compare(a,kernel,s,[('r17','w')],entry=label,fused=fused,
                                        nan_minmax_mode=mode,signed_zero=True)
                                counts['paired_length_edges']+=1
            if label in ('l6','l7') and row['rewrite'].get('converged_shape_self_tail'):
                for receiver_z in ((0.1,0.2) if label=='l6' else (-0.5,-0.4)):
                    s=seed_state(edge_rng)
                    s['r15']=[0.1,0.0,receiver_z,0.0]
                    s['r16']=[-1.0,0.0,0.5,0.0]
                    s['r18']=[0.0,0.0,0.0,0.4]
                    s['r19']=([0.0,0.0,2.0,-1.0] if label=='l6' else [1.0,0.0,0.7,0.6])
                    s['r12']=[0.5,0.0,1.0,1.0]
                    s['r17']=[1.0,0.0,0.0,1.0]
                    for fused in (False,True):
                        compare(a,kernel,s,[('r17','w')],entry=label,fused=fused)
                        counts['analytic']+=1
                    probe_seeds.append(s)
            if index == receipt['patched'][0]['index'] and label in ('l3','l7'):
                # Demonstrate that the numerical path notices broken taper
                # and broken yaw projection in the actual generated routines.
                if label == 'l3':
                    mutation = after.replace('c187.z, c187.w','c138.x, c187.w',1)
                elif row['rewrite'].get('packed_yaw'):
                    mutation = after.replace('mul r26.xy, r19.yxyx, c182',
                                             'mul r26.xy, r19.yxyx, c138',1)
                else:
                    mutation = after.replace('mad r21.y, r20.y, -r19.x, r21.y',
                                             'mad r21.y, r20.y, r19.x, r21.y',1)
                assert mutation != after
                broken = production_kernel(mutation,label)
                for probe in probe_seeds:
                    try:
                        compare(kernel,broken,probe,[('r17','w')],entry=label)
                    except AssertionError:
                        counts['mutation_canaries'] += 1
                        break
                else:
                    raise AssertionError(('Analytic equivalence harness missed mutation',label))
            if index == receipt['patched'][0]['index']:
                mutation = None
                if label == 'l5' and row['rewrite'].get('packed_ped_projection'):
                    mutation = after.replace('mul r21, r20, r16.xyxy',
                                             'mul r21, r20, r16.xyyy',1)
                elif label == 'l3' and row['rewrite'].get('shared_car_smoothing'):
                    begin = after.index('    label l2\n')
                    end = after.index('    label l8\n',begin)
                    body = after[begin:end]
                    assert body.count('    call l4\n') == 1
                    mutation = after[:begin]+body.replace('    call l4\n','',1)+after[end:]
                if mutation is not None:
                    assert mutation != after
                    broken = production_kernel(mutation,label)
                    for probe in probe_seeds:
                        try:
                            compare(kernel,broken,probe,[('r17','w')],entry=label)
                        except AssertionError:
                            counts['mutation_canaries'] += 1
                            break
                    else:
                        raise AssertionError(('Analytic equivalence harness missed shared math mutation',label))
                if label=='l5' and row['rewrite'].get('packed_ped_clamps'):
                    mutation = after.replace('add r20.xyz, r15, -r23.xyww',
                                             'add r20.xyz, r15, -r23.xyzz',1)
                    assert mutation != after
                    broken = production_kernel(mutation,label)
                    for probe in probe_seeds:
                        try:
                            compare(kernel,broken,probe,[('r17','w')],entry=label)
                        except AssertionError:
                            counts['mutation_canaries'] += 1
                            break
                    else:
                        raise AssertionError('Pedestrian equivalence missed changed self clamp')
                mutations=[]
                if label in ('l5','l6') and row['rewrite'].get('shared_pair_lengths'):
                    begin=after.index('    label l14\n')
                    end=after.index('    label l4\n',begin)
                    body=after[begin:end]
                    target='rsq r20.w, r25.w'
                    assert body.count(target)==1
                    changed=body.replace(target,'rsq r20.w, r25.z',1)
                    mutations.append((label+' paired self length',after[:begin]+changed+after[end:]))
                if label=='l3' and row['rewrite'].get('packed_car_fade'):
                    mutations.append(('car fade lane',after.replace(
                        'mul r23.xw, r23.xxxw, c189.yyyz','mul r23.xw, r23.xxxw, c189.yyyx',1)))
                if label=='l3' and row['rewrite'].get('retained_car_dimensions'):
                    mutations.append(('car retained height',after.replace(
                        'rcp r25.w, r19.z','rcp r25.w, r19.y',1)))
                if label=='l6' and row['rewrite'].get('converged_shape_self_tail'):
                    # The accepted car has an identical CMP earlier in the
                    # listing. Mutate the actual proxy dispatcher tail, not
                    # that unrelated earlier occurrence.
                    begin=after.index('    label l9\n')
                    end=after.index('    label l2\n',begin)
                    proxy_body=after[begin:end]
                    ground=('r20.x' if row['rewrite'].get('packed_self_planes') else 'r25.x')
                    target=f'cmp r20.w, {ground}, r20.w, c138.y'
                    assert proxy_body.count(target)==1
                    changed=proxy_body.replace(target,f'cmp r20.w, -{ground}, r20.w, c138.y',1)
                    mutations.append(('shared ground tail',after[:begin]+changed+after[end:]))
                for name,mutation in mutations:
                    assert mutation!=after,name
                    broken=production_kernel(mutation,label)
                    for probe in probe_seeds:
                        try:compare(kernel,broken,probe,[('r17','w')],entry=label)
                        except AssertionError:
                            counts['mutation_canaries']+=1
                            break
                    else:raise AssertionError(('Analytic equivalence missed mutation',name))
            if label in ('l3','l6','l7') and row['rewrite'].get('packed_self_planes'):
                for receiver_z in (-0.600000024,-0.5,-0.4,-0.1,-0.0,0.0,0.15,0.2,
                                   0.6,math.nan,math.inf,-math.inf):
                    s=seed_state(pair_rng)
                    s['r15']=[0.1,0.0,receiver_z,0.0];s['r16']=[-1.0,0.0,2.0,0.0]
                    s['r18']=[0.0,0.0,0.0,242.0 if label=='l3' else 0.4]
                    s['r19']=([0.0,0.0,2.0,-1.0] if label=='l6' else [1.0,0.0,0.7,0.6])
                    s['r12']=[0.5,0.1,1.0,1.0];s['r17']=[1.0,0.0,0.0,1.0]
                    for mode in (0,1,2,3):
                        for fused in (False,True):
                            compare(a,kernel,s,[('r17','w')],entry=label,fused=fused,
                                    nan_minmax_mode=mode,signed_zero=True)
                            counts['self_plane_edges']+=1
            if label in ('l3','l7') and row['rewrite'].get('shared_box_radius'):
                for radius in (0.0,-0.0,1e-30,0.1,0.25,math.nan,math.inf,-math.inf):
                    s=seed_state(pair_rng)
                    s['r15']=[0.1,0.0,0.8,0.0]
                    s['r16']=[-1.0,0.0,2.0,0.0]
                    s['r18']=[0.0,0.0,0.0,242.0 if label=='l3' else radius]
                    s['r19']=[1.0,0.0,0.7,0.6]
                    s['r12']=[0.5,radius,1.0,1.0]
                    s['r17']=[1.0,0.0,0.0,1.0]
                    for mode in (0,1,2,3):
                        for fused in (False,True):
                            compare(a,kernel,s,[('r17','w')],entry=label,fused=fused,
                                    nan_minmax_mode=mode,signed_zero=True)
                            counts['box_radius_edges']+=1
        # Exercise marker rejection and independent no-car execution using the
        # final production block with the actual callees and definitions.
        for shape_type in (-1.0,-0.0,0.001,math.nan,math.inf,-math.inf):
            for count in (0.0,1.0,12.0,math.nan,math.inf):
                for ordinal in (-1.0,0.0,0.999,1.0,11.0,12.0,math.nan,math.inf):
                    s = seed_state(rng)
                    s['r13'][0] = ordinal
                    s['r29'][3] = count
                    s['r19'][3] = shape_type
                    s['r17'] = [1.0,0.0,0.0,1.0]
                    compare(a,b,s,[('r17','w'),('r13','x')],entry='l9')
                    expected = (['l6' if shape_type < 0 else 'l7']
                                if ordinal < count else [])
                    assert [k for k in a.last_calls if k in ('l6','l7')] == expected
                    if row['rewrite'].get('predicated_prop_admission'):
                        # The rewrite may run private scratch for rejected
                        # records. Check its real conditional factor store,
                        # and separately authenticate the executed type body.
                        assert b.last_published_kernels == expected
                        assert b.last_selected_kernels == ['l6' if shape_type<0 else 'l7']
                    else:
                        assert b.last_selected_kernels == expected
                    counts['shape_dispatch'] += 1
        def suffix(text):
            defs = '\n'.join(line for line in text.splitlines() if line.strip().startswith(('def ', 'defi ')))
            precondition = ''
            if row['rewrite'].get('retained_input_reciprocal'):
                precondition = (retained_rcp[0] if text==after else original_rcp)
            return defs+'\n'+precondition+text[min(text.find(line) for line in ('    mov r17.w, c138.y\n','    mov r17.xw, c138.y\n') if line in text):]
        sa,sb = Program(suffix(before)),PackedProgram(suffix(after))
        if row['rewrite'].get('uniform_car_auxiliary'):
            for value in auxiliary_inputs[:24]:
                s=seed_state(pair_rng);s['c149'][1]=value
                s['r28']=[1.0,0.5,0.25,1.0]
                for fused in (False,True):
                    compare(sa,sb,s,[('oC0','xyzw')],fused=fused,nan_minmax_mode=3,signed_zero=True)
                    counts['uniform_auxiliary_suffix']+=1
        if row['rewrite'].get('retained_input_reciprocal'):
            # Keep all old suffix probes and add problematic reciprocal inputs.
            for value in (0.0,-0.0,1e-40,-1e-40,1e-30,-1e-30,0.5,2.0,
                          -2.0,math.nan,math.inf,-math.inf):
                s=seed_state(pair_rng);s['v0'][3]=value
                s['r28']=[1.0,0.5,0.25,1.0]
                for mode in (0,1,2,3):
                    for fused in (False,True):
                        compare(sa,sb,s,[('oC0','xyzw')],fused=fused,
                                nan_minmax_mode=mode,signed_zero=True)
                        counts['reciprocal_edges']+=1
        # Signed-zero and degenerate finite records must retain complete
        # production factors after selection, not merely decoded value equality.
        for case,packet in enumerate(bank_packets[-32:]):
            values = struct.unpack('<96f',packet)
            s = seed_state(rng)
            s.update({f'c{156+j}':list(values[4*j:4*j+4]) for j in range(24)})
            s['r28'] = [1.0,0.5,0.25,1.0]
            s['c180'][3] = float(case%13)
            s['c150'][0] = 216.0 if case%2 else 0.0
            compare(sa,sb,s,[('oC0','xyzw')],fused=bool(case%2),texture_mode=2)
            counts['marker_state'] += 1
        # The shared output guard must preserve both zero-output early exits
        # and unusual channel classifications independently of car activation.
        for colour in ([0.0]*4, [-0.0]*4, [math.nan,0.0,0.0,1.0],
                       [0.0,math.nan,0.0,1.0], [math.inf,0.0,0.0,1.0],
                       [-math.inf,0.0,0.0,1.0], [-0.25,0.0,0.0,1.0]):
            for car in (False,True):
                s = seed_state(rng)
                s['r28'] = colour
                s['c150'][0] = 216.0 if car else 0.0
                compare(sa,sb,s,[('oC0','xyzw')],texture_mode=2)
                counts['marker_state'] += 1
        markers = [[278.0,-278.0,4.0,12.0], [0.0,-278.0,4.0,12.0],
                   [278.0,0.0,4.0,12.0], [278.0,-278.0,-1.0,12.0],
                   [278.0,-278.0,5.0,12.0], [278.0,-278.0,4.0,13.0],
                   [278.0,-278.0,0.0,0.0], [278.0,-278.0,math.nan,12.0],
                   [278.0,-278.0,4.0,math.inf]]
        # Exercise every marker/count component independently. This also
        # catches a vector-mask/swizzle error in compact production guards.
        for component in range(4):
            for value in (math.nan, math.inf, -math.inf, -0.0, -0.001,
                          0.001, 3.999, 4.001, 11.999, 12.001):
                marker = [278.0,-278.0,4.0,12.0]
                marker[component] = value
                markers.append(marker)
        for marker in markers:
            for car in (False,True):
                s = seed_state(rng)
                s['c180'] = marker
                s['c150'][0] = 216.0 if car else 0.0
                s['r28'] = [1.0,0.5,0.25,1.0]
                compare(sa,sb,s,[('oC0','xyzw')],texture_mode=2)
                counts['marker_state'] += 1
        # The compact car marker must reject each malformed component without
        # suppressing independent valid proxies. Keep the old probes above.
        for component in range(2):
            for value in (math.nan,math.inf,-math.inf,-0.0,-216.001,216.001):
                for proxy in (False,True):
                    s = seed_state(rng)
                    s['c150'][component] = value
                    s['c180'][0] = 278.0 if proxy else 0.0
                    s['r28'] = [1.0,0.5,0.25,1.0]
                    compare(sa,sb,s,[('oC0','xyzw')],texture_mode=2)
                    counts['marker_state'] += 1
        # Invalid car records must remain independent of valid neighbours;
        # moved callee guards must reject them exactly as the original caller.
        for value in (0.0,16.0,16.001,-1.0,math.nan,-math.inf):
            for record in range(3):
                s = seed_state(rng)
                s[f'c{143+2*record}'][3] = value
                s['r28'] = [1.0,0.5,0.25,1.0]
                compare(sa,sb,s,[('oC0','xyzw')],texture_mode=2)
                counts['marker_state'] += 1
        rewrite = row['rewrite']
        progress('native-comparisons',index)
        if rewrite['native_filter_shared']:
            defs = '\n'.join(line for line in after.splitlines() if line.strip().startswith(('def ', 'defi ')))+'\n'
            reference_defs = '\n'.join(line for line in before.splitlines() if line.strip().startswith(('def ', 'defi ')))+'\n'
            # Group-sharing leaves are extracted from actual assembled output.
            # The retained direct modern probes execute that production leaf,
            # rather than a separate copy supplied by the recipe receipt.
            library = ''
            decode_precondition = ''
            decode_zero = ''
            if rewrite.get('packed_native_decode16'):
                # Extract the actual producers of the two retained lanes.
                # Direct-entry tests retain their arbitrary original XY decode
                # coefficients, mapped to the renamed register. Z alone is
                # supplied by the actual production flag CMP's Z lane.
                flag=re.search(r'^ +cmp r29.xyz, -r1.x, c1.xzzw, c1.zxzw\n',after,re.M)
                angle=re.search(r'^ +dp3 r26.xz, vPos_abs.xyxx, c4.xyzz\n',after,re.M)
                assert flag and angle
                decode_zero=flag[0].replace('r29.xyz','r29.z',1)
                decode_precondition=decode_zero+angle[0]
                # Exercise each actual assembled replacement with arbitrary
                # decoded XY, not just bounded synthetic texture values.
                # Each candidate gets the original logical coefficients and
                # the exact production Z witness/zero precondition.
                originals=re.findall(r'^ +dp2add (r\d+\.[xyzw]), (r\d+), r4(?:\.xyyy)?, (c\d+\.[xyzw])\n',before,re.M)
                candidates=re.findall(r'^ +dp3 (r(?:10|24)\.[xyzw]), r26, r29\n',after,re.M)
                assert len(candidates)==5
                for dest in candidates:
                    original=next(x for x in originals if x[0]==dest)
                    od,source,zero=original
                    ref=Program(reference_defs+f'    dp2add {od}, {source}, r4, {zero}\n    ret\n')
                    values=(math.nan,math.inf,-math.inf,-0.0,0.0,-1.0,1.0,1e-40,1e30)
                    for x in values:
                        for y in values:
                            for coefficient in ((0.0,1.0),(1.0,0.0),(-0.0,-1.0),
                                                (math.inf,math.nan),(0.25,-0.75)):
                                s=seed_state(edge_rng)
                                s[source][:2]=[x,y];s['r26'][:2]=[x,y]
                                s['r4'][:2]=list(coefficient);s['r29'][:2]=list(coefficient)
                                # The actual angle producer writes X as well
                                # as Z. Model the masked texture write into XY
                                # by executing its actual zero/Z precondition
                                # first, then applying arbitrary sample XY.
                                pre,_=Program(defs+decode_precondition+'    ret\n').run(s)
                                s['r26'][2]=pre['r26'][2];s['r29'][2]=pre['r29'][2]
                                sample=Program(defs+f'    dp3 {dest}, r26, r29\n    ret\n')
                                compare(ref,sample,s,[(dest.split('.')[0],dest[-1])],signed_zero=True)
                                counts['native_decode_edges']+=1
                assert counts['native_decode_edges']==5*9*9*5
                for bad_source,bad_coefficient in (('r26.xyxx','r29'),('r26','r29.xyxx')):
                    dest=candidates[0]
                    good=Program(defs+f'    dp3 {dest}, r26, r29\n    ret\n')
                    broken=Program(defs+f'    dp3 {dest}, {bad_source}, {bad_coefficient}\n    ret\n')
                    s=seed_state(edge_rng)
                    s['r26']=[-math.inf if bad_source!='r26' else 0.25,0.0,1.0,0.0]
                    s['r29']=[1.0,0.0,0.0,0.0]
                    try:compare(good,broken,s,[(dest.split('.')[0],dest[-1])],signed_zero=True)
                    except AssertionError:counts['mutation_canaries']+=1
                    else:raise AssertionError(('Native decode witness mutation missed',bad_source,bad_coefficient))
            generated_filter = rewrite['generated_filter']
            if rewrite.get('native_groups_shared'):
                library = after[after.index('    label l13\n'):]
                start = (after.index('      mov r27, c183\n') if rewrite.get('native_offsets_transposed')
                         else after.index('      mov r12, c130\n'))
                last = generated_filter.splitlines()[-1]+'\n'
                finish = after.index(last,start)+len(last)
                generated_filter = after[start:finish]
            fa = Program(reference_defs+rewrite['original_filter']+'    ret\n')
            fb = Program(defs+decode_precondition+generated_filter+'    ret\n'+library)
            result = re.search(r'dp4 (r\d+)\.([xyzw]), r25, -c110.x\s*$',rewrite['original_filter']).groups()
            coord_register = re.search(r'mad_sat r21, r23, r20.y, (r\d+)\.xyxy',
                                       rewrite['original_filter']).group(1)
            for n in range(192):
                s = seed_state(rng)
                # Sweep tiny/large filter radii and projected edges.
                s['r20'][1] = (0.0,0.00001,0.02,0.2,2.0)[n%5]
                s[coord_register][:2] = [(0.0,0.5,1.0)[n%3],
                                         (0.0,0.5,1.0)[(n//3)%3]]
                s['r22'] = [1.0,0.0,0.0,1.0]
                s['c77'] = [0.0,0.0,1.0,1.0]
                if rewrite.get('packed_native_decode16'):
                    s['r29'][:2]=s['r4'][:2]
                ra,trace = compare(fa,fb,s,[result],texture_mode=n%3,fused=bool(n%2))
                assert len(trace) == 16
                counts['native_filter'] += 1
                counts['texture_samples'] += 16
            # Sensitivity check: a changed real production filter offset must
            # fail sample-trace equivalence, even when its output happens equal.
            mutation = (defs+decode_precondition+generated_filter+'    ret\n'+library)
            changed = (mutation.replace('dp4 r12.x, r27, c130','dp4 r12.x, r27, c132',1)
                       if rewrite.get('native_offsets_transposed') else
                       mutation.replace('mov r12, c130','mov r12, c131',1))
            assert changed != mutation
            mutated = Program(changed)
            sensitive = seed_state(rng)
            sensitive[coord_register][:2] = [0.5,0.5]
            sensitive['r20'][1] = 0.02
            sensitive['r22'] = [1.0,0.0,0.0,1.0]
            sensitive['c77'] = [0.0,0.0,1.0,1.0]
            if rewrite.get('packed_native_decode16'):
                sensitive['r29'][:2]=sensitive['r4'][:2]
            try:
                compare(fa,mutated,sensitive,[result],texture_mode=2)
            except AssertionError:
                counts['mutation_canaries'] += 1
            else:
                raise AssertionError('Filter equivalence harness missed changed production offset')
            if rewrite.get('native_offsets_transposed'):
                changed = (defs+decode_precondition+generated_filter+'    ret\n'+library).replace(
                    'mov r27, r27.wxyz','mov r27, r27.xyzw',1)
                assert changed != defs+decode_precondition+generated_filter+'    ret\n'+library
                broken = Program(changed)
                try:
                    compare(fb,broken,sensitive,[result],texture_mode=2)
                except AssertionError:
                    counts['mutation_canaries'] += 1
                else:
                    raise AssertionError('Native bank equivalence missed broken sample order')
            # Execute the complete assembled legacy/modern region as well as
            # the retained direct modern loop checks above. This includes the
            # legacy fetch destinations whose values can feed later coordinate
            # components. Compare all four sample-coordinate lanes, in order.
            def native_region(text, shared):
                start = (text.index('    if_eq -c221_abs.x, c221_abs.x\n')
                         if not shared else
                         re.search(r'^ +(dp2add|dp3) r26.xz?, vPos(?:_abs)?[,.]',text,re.M).start())
                finish = text.index('    mov r30.w, c76.x\n',start)
                return ((defs+decode_zero if shared else reference_defs)+text[start:finish]+
                        '    ret\n'+(library if shared else ''))
            native_before = native_region(before,False)
            native_after = native_region(after,True)
            na,nb = Program(native_before),Program(native_after)
            sensitive_legacy = []
            for legacy in (False,True):
                for n in range(192):
                    s = seed_state(rng)
                    s['c221'][0] = (-0.0 if legacy else
                        (1.0,math.nan,math.inf,-math.inf,1e-30)[n%5])
                    s['r20'][1] = (0.0,0.00001,0.02,0.2,2.0,-0.02)[n%6]
                    s[coord_register][:2] = [(0.0,0.5,1.0)[n%3],
                                             (0.0,0.5,1.0)[(n//3)%3]]
                    s['c77'] = [0.0,0.0,1.0,1.0]
                    if rewrite.get('packed_native_decode16'):
                        s['r29'][:2]=s['r4'][:2]
                    _,trace = compare(na,nb,s,[result],texture_mode=n%3,
                                      fused=bool(n%2))
                    assert len(trace) == (4 if legacy else 16)
                    counts['native_region'] += 1
                    counts['texture_samples'] += len(trace)
                    if legacy:
                        sensitive_legacy.append(s)
            # Prove that a changed legacy saturation input is observable. This
            # is separate from the existing modern offset mutation canaries.
            first_coordinate = re.search(r'^ +mad_sat [^\n]+$',native_after,re.M)
            assert first_coordinate
            op,dst,src,coefficient,base = first_coordinate.group().strip().replace(',','').split()
            assert not coefficient.startswith('-')
            broken_text = (native_after[:first_coordinate.start()]+
                f'    {op} {dst}, {src}, -{coefficient}, {base}\n'+
                native_after[first_coordinate.end():])
            broken = Program(broken_text)
            for s in sensitive_legacy:
                try:
                    compare(nb,broken,s,[result],texture_mode=2)
                except AssertionError:
                    counts['mutation_canaries'] += 1
                    break
            else:
                raise AssertionError('Legacy equivalence harness missed changed coordinate scale')
        interpreted_steps.append(dict(index=index,reference_steps=step_counts[0],
                                      shared_steps=step_counts[1],full_shader_cases=48))
        progress('fragment-complete',index)
    assert len(nontrivial) > 20, ('Analytic probes did not exercise shadow transitions',len(nontrivial))
    assert counts['native_filter'] == 3*192
    assert counts['native_region'] == 3*2*192
    bounded_packets=all(r['rewrite'].get('bounded_marker_packet') for r in receipt['patched'])
    if bounded_packets:
        assert counts['policy_full_shader']==11*48
        assert counts['policy_analytic']==11*4*160
        assert counts['marker_guard']==11*4*20*4
        assert counts['count_guard']==11*16*16*3
        assert counts['paired_length_edges']==11*2*8*3*4*2
    if all(r['rewrite'].get('retained_input_reciprocal') for r in receipt['patched']):
        assert counts['reciprocal_edges']==11*12*4*2
    if all(r['rewrite'].get('shared_box_radius') for r in receipt['patched']):
        assert counts['box_radius_edges']==11*2*8*4*2
    if auxiliary_inputs:
        assert counts['uniform_car_auxiliary']==11*len(auxiliary_inputs)
        assert counts['uniform_auxiliary_suffix']==11*24*2
    if any(r['rewrite'].get('predicated_inactive_factors') for r in receipt['patched']):
        assert counts['inactive_factor_edges']==11*2*12*5*2
    if any(r['rewrite'].get('zero_add_angle_dots') for r in receipt['patched']):
        assert counts['angle_dot_edges']==3*2*7*7
    if any(r['rewrite'].get('selected_projection_scale') for r in receipt['patched']):
        assert counts['projection_mode_edges']==12*8*8*2
    if all(r['rewrite'].get('predicated_prop_admission') or r['rewrite'].get('uniform_prop_guard344') for r in receipt['patched']):
        assert counts['prop_admission_edges']==11*10*10*6*2*2
    if all(r['rewrite'].get('packed_self_planes') for r in receipt['patched']):
        assert counts['self_plane_edges']==11*3*12*4*2
    if any(r['rewrite'].get('packed_native_decode16') for r in receipt['patched']):
        assert counts['native_decode_edges']==5*9*9*5
    expected_canaries = 11+3*any(r['rewrite'].get('native_offsets_transposed') for r in receipt['patched'])
    expected_canaries += bool(row['rewrite'].get('packed_ped_clamps'))
    expected_canaries += bool(row['rewrite'].get('packed_car_fade'))
    expected_canaries += bool(row['rewrite'].get('retained_car_dimensions'))
    expected_canaries += bool(row['rewrite'].get('converged_shape_self_tail'))
    expected_canaries += 2*bool(row['rewrite'].get('shared_pair_lengths'))
    expected_canaries += bool(row['rewrite'].get('bounded_marker_packet'))
    expected_canaries += sum(bool(r['rewrite'].get('packed_scenery_flags')) for r in receipt['patched'])
    expected_canaries += 2*bool(row['rewrite'].get('predicated_inactive_factors'))
    expected_canaries += 2*sum(bool(r['rewrite'].get('selected_projection_scale')) for r in receipt['patched'])
    expected_canaries += bool(row['rewrite'].get('predicated_prop_admission') or row['rewrite'].get('uniform_prop_guard344'))
    expected_canaries += 2*any(r['rewrite'].get('packed_native_decode16') for r in receipt['patched'])
    assert counts['mutation_canaries'] == expected_canaries
    result = dict(passed=True,comparison='exact float32 outputs and ordered sample coordinates; NaN classification matched',
                  counts=counts,distinct_analytic_factors=len(nontrivial),
                  assembled_production_math=True,fused_and_unfused_mad=True,
                  ps3_minmax_pseudocode_checked=bounded_packets,
                  signed_zero_outputs_checked=bounded_packets,
                  production_cpp_bank=bank_receipt,
                  interpreted_step_counts=interpreted_steps,
                  step_counts_are_not_gpu_timings=True,
                  gpu_execution=False,visual_acceptance=False)
    (output/'math-progress278.json').write_text(json.dumps(result,indent=2))
    print(json.dumps(result,indent=2))
    return result
