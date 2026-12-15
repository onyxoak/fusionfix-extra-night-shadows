"""Skip inactive supplemental shapes without changing active shadow evaluation.

GPL-3.0; retain ATTRIBUTION.md and MrBulkinAleksey's proxy notices. Uniform
per-light gates use the same active predicates as the existing leaves. No
caster, distance, source eligibility, native pass or shadow resource is removed.
"""
from pathlib import Path
import argparse,json,re
import PairPedGround433 as container
from AppendPrivate391 import require

BASELINE='0a6c6ad04c9e9f894226dd4cd71eaccac2fdbf856f9e5c9864ce27f15dc588da'

def patch(text):
    boundary=text.index('    label l3\n')
    entry,leaves=text[:boundary],text[boundary:]
    require(entry.count('      call l3\n')==3,'Vehicle call contract changed')
    require(entry.count('      call l5\n')==4,'Pedestrian call contract changed')
    entry=entry.replace('      call l3\n','      if_lt c189.y, r18.w\n        call l3\n      endif\n')
    entry=entry.replace('      call l5\n','      if_lt c138.x, r18.w\n        call l5\n      endif\n')
    # The old index guard ran after the eight unpacking dot products. Move it
    # around the entire call packet. Completed slots no longer unpack a shape.
    pattern=r'(?m)^((?:        dp4 r(?:18|19)\.[xyzw], r30, c\d+\n){8}        call l9\n)'
    entry,n=re.subn(pattern,lambda m:'        if_lt r13.x, r29.w\n'+m[1]+'        endif\n',entry)
    require(n==3 and entry.count('call l9')==3,'Prop call packet contract changed')
    begin=leaves.index('    label l9\n');end=leaves.index('    label l2\n',begin)
    old=leaves[begin:end]
    require(old.count('    if_lt r13.x, r29.w\n')==1,'Prop index guard changed')
    require(old.endswith('    endif\n    add r13.x, r13.x, c138.y\n    ret\n'),'Prop index update changed')
    new=old.replace('    if_lt r13.x, r29.w\n','',1)
    new=new.removesuffix('    endif\n    add r13.x, r13.x, c138.y\n    ret\n')+'    add r13.x, r13.x, c138.y\n    ret\n'
    leaves=leaves[:begin]+new+leaves[end:]
    return entry+leaves

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--baseline',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args()
    container.BASELINE=BASELINE;container.patch=patch
    def verify(expected,actual):
        instructions=lambda s:[x.strip() for x in s.splitlines() if x.strip() and not x.strip().startswith('//')]
        require(instructions(expected)==instructions(actual),'Assembled active-slot gates differ')
        require(actual.count('if_lt c189.y, r18.w')==3,'Vehicle guards missing')
        require(actual.count('if_lt c138.x, r18.w')==4,'Pedestrian guards missing')
        require(actual.count('if_lt r13.x, r29.w')==3,'Prop guards missing')
    result=container.build(a.baseline.read_bytes(),a.output,verify=verify)
    result['limitation']='Instruction equivalence, GPU device, runtime pixels and performance still require validation.'
    (a.output/'RESULT.json').write_text(json.dumps(result,indent=2)+'\n')
    print(json.dumps({k:v for k,v in result.items() if k!='programs'}))
