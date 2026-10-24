"""Conservative component liveness over the generated PS3 control-flow graph.

All calls, branches, loop backedges, output stores and texture samples remain.
Only pure ALU writes with no live result component may be removed. Callee RETs
connect to every corresponding call continuation, deliberately overestimating
cross-call liveness. This avoids relying on sampled numerical inputs for DCE.
"""
import re


VECTOR = {'mov','abs','add','sub','mul','mad','min','max','cmp','lrp','frc'}
SCALAR = {'rcp','rsq','pow','log','exp','sincos'}
PURE = VECTOR | SCALAR | {'dp2add','dp3','dp4','nrm'}


def operand(value, lanes):
    match = re.fullmatch(r'[!-]?([A-Za-z][A-Za-z0-9]*)(?:_abs)?(?:\.([xyzw]+))?',value)
    assert match, ('Unknown PS3 register syntax',value)
    name,swizzle = match.groups()
    swizzle = swizzle or 'xyzw'
    if len(swizzle) == 1:
        swizzle *= 4
    assert len(swizzle) == 4, value
    return {(name,swizzle[i]) for i in lanes}


def dead_alu(text):
    lines = text.splitlines(keepends=True)
    code = []
    labels = {}
    functions = {}
    function = 'main'
    for line_index,line in enumerate(lines):
        body = line.split('//')[0].strip()
        if not body:
            continue
        op,_,tail = body.partition(' ')
        args = [s.strip() for s in tail.split(',') if s.strip()]
        if op == 'label':
            function = args[0]
            labels[function] = len(code)
            continue
        if op in ('ps_3_0','def','defi','defb') or op.startswith('dcl'):
            continue
        functions[len(code)] = function
        code.append((op,args,line_index))
    edges = [set() for _ in code]
    stack = []
    ends = {}
    elses = {}
    returns = {}
    for i,(op,args,_) in enumerate(code):
        if op.startswith('if_') or op == 'rep':
            stack.append(i)
        elif op == 'else':
            elses[stack[-1]] = i
        elif op in ('endif','endrep'):
            start = stack.pop()
            ends[start] = i
            ends[i] = start
            if start in elses:
                ends[elses[start]] = i
        if op in ('call','callnz'):
            returns.setdefault(args[0],set()).add(i+1)
    assert not stack
    for i,(op,args,_) in enumerate(code):
        following = {i+1} if i+1 < len(code) else set()
        if op == 'ret':
            edges[i] = returns.get(functions[i],set())
        elif op == 'call':
            edges[i] = {labels[args[0]]}
        elif op == 'callnz':
            edges[i] = following | {labels[args[0]]}
        elif op.startswith('if_'):
            edges[i] = following | {elses.get(i,ends[i])+1}
        elif op == 'else':
            edges[i] = {ends[i]+1}
        elif op == 'rep':
            edges[i] = following | {ends[i]+1}
        elif op == 'endrep':
            edges[i] = following | {ends[i]+1}
        else:
            edges[i] = following
        assert all(0 <= j < len(code) for j in edges[i])
    reads = []
    writes = []
    removable = []
    for op,args,_ in code:
        write = set()
        read = set()
        can_remove = op.removesuffix('_sat') in PURE
        if op.startswith('if_'):
            read = set().union(*(operand(a,[0]) for a in args))
        elif op == 'callnz':
            read = operand(args[1],[0])
        elif op in ('call','ret','else','endif','endrep'):
            pass
        elif op == 'rep':
            read = operand(args[0],[0])
        else:
            base = op.removesuffix('_sat')
            assert base in PURE | {'texld','texldl'} or op.startswith('setp_'), op
            name,_,mask = args[0].partition('.')
            mask = mask or 'xyzw'
            write = {(name,lane) for lane in mask}
            if name.startswith('o'):
                can_remove = False
            if base in SCALAR:
                lanes = [0]
            elif base in ('dp2add','dp3','nrm'):
                lanes = list(range(2 if base == 'dp2add' else 3))
            elif base in ('dp4','texld','texldl'):
                # Preserve the complete trace, including explicit LOD and
                # coordinate lanes that a particular sampler might ignore.
                lanes = [0,1,2,3]
            else:
                lanes = ['xyzw'.index(c) for c in mask]
            for n,a in enumerate(args[1:]):
                if a.startswith('s') and re.fullmatch(r's\d+',a):
                    continue
                read |= operand(a,[0] if base == 'dp2add' and n == 2 else lanes)
        reads.append(read)
        writes.append(write)
        removable.append(can_remove)
    live = [set() for _ in code]
    # Treat reads of a dead instruction conservatively too; a second sweep
    # after removal can discover its now-dead producer without unsafe transfer.
    changed = True
    iterations = 0
    while changed:
        changed = False
        iterations += 1
        assert iterations <= 1+len(code)*128
        for i in range(len(code)-1,-1,-1):
            outgoing = set().union(*(live[j] for j in edges[i]))
            incoming = (outgoing-writes[i]) | reads[i]
            if incoming != live[i]:
                live[i] = incoming
                changed = True
    dead = []
    for i,(_,_,line_index) in enumerate(code):
        outgoing = set().union(*(live[j] for j in edges[i]))
        if removable[i] and not (writes[i] & outgoing):
            dead.append(line_index)
    return dead


def eliminate(text):
    removed = []
    while True:
        dead = dead_alu(text)
        if not dead:
            break
        lines = text.splitlines(keepends=True)
        removed.extend(lines[i].strip() for i in dead)
        text = ''.join(line for i,line in enumerate(lines) if i not in set(dead))
    return text,dict(removed_dead_alu=removed,
                     analysis='component liveness over all call/return and loop edges',
                     samples_and_control_instructions_preserved=True)
