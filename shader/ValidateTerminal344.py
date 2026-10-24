"""Boundary checks of the actual assembled output instructions and one lane.

This supplements full ShaderMath278; no GPU execution or visual claim is made.
"""
from pathlib import Path
import math,re,sys
from ShaderMath278 import Program,compare


def verify(output):
    probes=0
    values=(0.0,-0.0,1e-40,-1e-40,0.25,1.0,-2.0,1e30,-1e30,
            math.nan,math.inf,-math.inf)
    for index in (5,6,7,8,9,10,11,13,14,15,16):
        before=(output/f'pixel{index}-reference-assembled.asm').read_text()
        after=(output/f'pixel{index}-assembled.asm').read_text()
        # An added helper write of X must invalidate the invariant immediately.
        writes=re.findall(r'^\s*(?:\([^\n]+\) )?\w+ r17(?:\.([xyzw]+))?,',after,re.M)
        assert [mask for mask in writes if mask is None or 'x' in mask]==['xw']
        assert after.count('    mul oC0, r28, r17.wwwx\n')==1
        defs='\n'.join(line for line in after.splitlines() if line.strip().startswith(('def ','defi ')))+'\n'
        terminal=re.search(r'    mul oC0.xyz, r28, (r\d+\.w)\n    mov oC0.w, r28.w\n',before)
        assert terminal
        old=terminal[0]
        candidate='    mov r17.xw, c138.y\n    mov r17.w, c200.x\n    mul oC0, r28, r17.wwwx\n    ret\n'
        reference='    mov '+terminal[1]+', c200.x\n'+old+'    ret\n'
        a,b=Program(defs+reference),Program(defs+candidate)
        for alpha in values:
            for factor in values:
                seed={'r28':[alpha,-alpha,factor,alpha],
                      'r17':[0.0,0.0,0.0,0.0],'c200':[factor]*4}
                compare(a,b,seed,[('oC0','xyzw')],signed_zero=True)
                probes+=1
        seed={'r28':[0.25,0.5,1.0,2.0],'r17':[0.0]*4,'c200':[0.25]*4}
        # Both the retained-one initialization and alpha swizzle are necessary.
        for mutation in (candidate.replace('r17.xw','r17.w',1),
                         candidate.replace('r17.wwwx','r17.wwww',1)):
            try:compare(b,Program(defs+mutation),seed,[('oC0','xyzw')],signed_zero=True)
            except AssertionError:pass
            else:raise AssertionError('Terminal invariant mutation was missed')
    print(f'PASS terminal344: {probes} exact output probes, all11fragments; signed zero/NaN/Inf and22mutation canaries; no GPU claim.')


if __name__=='__main__':verify(Path(sys.argv[1]))
