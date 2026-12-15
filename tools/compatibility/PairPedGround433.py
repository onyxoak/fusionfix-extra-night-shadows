"""Experimental pedestrian contact correction for the pinned paired receiver.

GPL-3.0; retain ATTRIBUTION.md and the MrBulkinAleksey proxy notices. The
capsule's self-light exemption must not exempt the floor under its feet. Limit
that exemption to receivers above the capsule's foot contact band. Keep the
analytic capsule itself, body exemption, car fallback and upstream programs.
This is a candidate shader; successful assembly is not visual qualification.
"""
from pathlib import Path
import argparse,hashlib,json,struct
from AppendPrivate391 import parse,record,require
from PrototypeReceiver392 import assemble,instruction_slots,static_ps3_constraints
from disassemble_fxc18 import listing

BASELINE='0a6c6ad04c9e9f894226dd4cd71eaccac2fdbf856f9e5c9864ce27f15dc588da'
INDICES=(5,6,7,8,9,10,11,13,14,15,16)
ANCHOR=('    add r20.w, r20.w, c155.y\n'
        '    cmp r24.y, r20.w, r24.y, c138.y\n')
REPLACEMENT=('    add r20.w, r20.w, c155.y\n'
    '    add r20.z, r15.z, -r18.z\n'
    '    add r20.z, r20.z, -c155.x\n'
    '    cmp r20.w, r20.z, r20.w, c138.y\n'
    '    cmp r24.y, r20.w, r24.y, c138.y\n')

def patch(text):
    require(text.count(ANCHOR)==1,'Capsule self-exclusion boundary changed')
    begin=text.index('    label l5\n');end=text.index('    label l9\n',begin)
    require(begin<text.index(ANCHOR)<end,'Unexpected pedestrian leaf')
    # r20.z is dead after the shared length helper. The output uses r24.y and
    # the original p0 predicate; no new constant, sampler or render state.
    return text.replace(ANCHOR,REPLACEMENT,1)

def build(baseline,output,verify=None):
    require(hashlib.sha256(baseline).hexdigest()==BASELINE,'Unsupported paired receiver')
    require(not output.exists(),'Preserve previous experiment output')
    before=parse(baseline);output.mkdir(parents=True);changes={};rows=[]
    for index in INDICES:
        item=before['pixel'][index]
        old=listing(baseline[item['offset']:item['offset']+item['size']])
        candidate=patch(old);bytecode=assemble(candidate);actual=listing(bytecode)
        if verify is None:
            require(actual.count(REPLACEMENT)==1,'Assembled correction differs')
        else:
            verify(candidate,actual)
        constraints=static_ps3_constraints(actual)
        (output/f'pixel{index}.before.asm').write_text(old)
        (output/f'pixel{index}.assembled.asm').write_text(actual)
        (output/f'pixel{index}.bin').write_bytes(bytecode)
        rows.append(dict(index=index,sha256=hashlib.sha256(bytecode).hexdigest(),
            instruction_slots=instruction_slots(candidate),constraints=constraints))
        changes[index]=bytecode
    pieces=[];position=0
    for index,bytecode in sorted(changes.items()):
        item=before['pixel'][index];require(len(bytecode)<65536,'Program exceeds FXC length field')
        pieces.extend((baseline[position:item['offset']-4],struct.pack('<HH',len(bytecode),len(bytecode)),bytecode))
        position=item['record_end']
    result=b''.join(pieces)+baseline[position:];after=parse(result)
    for stage in ('vertex','pixel'):
        require(len(before[stage])==len(after[stage]),'Program count changed')
        for index,(a,b) in enumerate(zip(before[stage],after[stage])):
            if stage=='pixel' and index in changes:require(a['bindings']==b['bindings'],'Binding changed')
            else:require(record(baseline,a)==record(result,b),'Unrelated program changed')
    require(baseline[before['variables_offset']:]==result[after['variables_offset']:],
        'Parameters, techniques, render states or debug names changed')
    (output/'deferred_lighting.fxc').write_bytes(result)
    report=dict(baseline_sha256=BASELINE,output_sha256=hashlib.sha256(result).hexdigest(),
        programs=rows,parameters_and_techniques_identical=True,new_resources=0,
        numerical_verified=False,runtime_verified=False,
        limitation='Foot-relative contact band is not an object/material-ID test; slopes and stairs require runtime testing.')
    (output/'RESULT.json').write_text(json.dumps(report,indent=2)+'\n')
    return report

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--baseline',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args()
    report=build(a.baseline.read_bytes(),a.output)
    print(json.dumps({k:v for k,v in report.items() if k!='programs'}))
