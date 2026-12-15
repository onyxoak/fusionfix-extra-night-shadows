"""Compare assembled old/new receivers at every supported active slot count."""
from pathlib import Path
import argparse,json,random,sys
sys.path.insert(0,str(Path(__file__).resolve().parents[2]/'shader'))
from ShaderMath278 import Program,seed_state,compare
from PairPedGround433 import INDICES

if __name__=='__main__':
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('receivers',type=Path);a=p.parse_args()
 rng=random.Random(442);rows=[]
 for i in INDICES:
  old=Program((a.receivers/f'pixel{i}.before.asm').read_text());new=Program((a.receivers/f'pixel{i}.assembled.asm').read_text());count=0
  for props in (0,1,2,3,4,8,11,12):
   for peds in (0,1,2,3,4):
    s=seed_state(rng)
    s.update(c15=[0.,0.,10.,0.],c209=[1.,1.,.5,10.],c150=[0.,0.,0.,0.],c180=[278.,-278.,float(peds),float(props)],c155=[.25,-.55,.1,.01],r31=[-97.,123.,-11.,51.])
    for ped in range(4):s[f'c{151+ped}']=[-2.+ped,.1,0.,1.75 if ped<peds else 0.]
    compare(old,new,s,[('oC0','xyzw'),('oDepth','x')],fused=bool(count%2),texture_mode=count%3)
    count+=1
  rows.append(dict(index=i,slot_count_cases=count))
 result=dict(programs=rows,total=sum(x['slot_count_cases'] for x in rows),passed=True,synthetic=True,runtime_verified=False)
 (a.receivers/'slot-count-equivalence442.json').write_text(json.dumps(result,indent=2)+'\n');print(json.dumps(result))
