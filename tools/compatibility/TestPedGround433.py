"""Execute actual baseline/candidate capsule leaves against contact/body controls."""
from pathlib import Path
import argparse,json,random,sys
sys.path.insert(0,str(Path(__file__).resolve().parents[2]/'shader'))
from ShaderMath278 import Program,seed_state,equal
from PairPedGround433 import ANCHOR,INDICES

def verify(root):
    counts=dict(programs=0,body_unchanged=0,ground_matches_no_self_exemption=0,
        inactive_unchanged=0,old_ground_hole_reproduced=0)
    rng=random.Random(433)
    for index in INDICES:
        text=(root/f'pixel{index}.before.asm').read_text()
        before=Program(text);after=Program((root/f'pixel{index}.assembled.asm').read_text())
        # Independent ground reference: omit only the old self-light exemption,
        # retaining the real analytic capsule intersection and smoothing code.
        physical=Program(text.replace(ANCHOR,'',1))
        for case in range(160):
            foot=rng.uniform(-50,50);px=rng.uniform(-50,50);py=rng.uniform(-50,50)
            radius=.25;seed=seed_state(rng)
            seed.update(r18=[px,py,foot,1.75],c155=[radius,-(radius+.3),0.,0.],r31=[0.,0.,0.,1.])
            sx=rng.uniform(-.8,.8);sy=rng.uniform(-.8,.8);height=rng.uniform(.251,1.5)
            seed['r15']=[px+sx,py+sy,foot+height,0.]
            seed['r16']=[rng.uniform(-8,8),rng.uniform(-8,8),rng.uniform(3,12),0.]
            a,_=before.run(seed,entry='l5');b,_=after.run(seed,entry='l5')
            assert equal(a['r31'][3],b['r31'][3]);counts['body_unchanged']+=1
            seed['r15'][2]=foot+rng.uniform(-.05,.15)
            a,_=before.run(seed,entry='l5');b,_=after.run(seed,entry='l5');p,_=physical.run(seed,entry='l5')
            assert equal(p['r31'][3],b['r31'][3]);counts['ground_matches_no_self_exemption']+=1
            counts['old_ground_hole_reproduced']+=a['r31'][3]>b['r31'][3]+.01
            seed['r18'][3]=0.
            a,_=before.run(seed,entry='l5');b,_=after.run(seed,entry='l5')
            assert equal(a['r31'][3],b['r31'][3]);counts['inactive_unchanged']+=1
        counts['programs']+=1
    assert counts['old_ground_hole_reproduced']>100
    result=dict(counts=counts,synthetic=True,gpu_pixels_verified=False,runtime_verified=False)
    (root/'contact-math.json').write_text(json.dumps(result,indent=2)+'\n')
    return result

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('receivers',type=Path);a=p.parse_args();print(json.dumps(verify(a.receivers)))
