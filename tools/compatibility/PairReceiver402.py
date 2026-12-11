"""Bind the qualified modern-plus-fallback receiver at its native technique.

Replace only the existing point receiver's program, retaining its bindings and
technique IDs and all other upstream records byte for byte. The prototype must
retain the modern native projection/fade/depth contract. Runtime capability and
visual admission remain required. Preserve all upstream shader attribution.
"""
from pathlib import Path
import argparse,hashlib,json,struct
from AppendPrivate391 import parse,record,require

def pair(original,shader):
    require(len(shader)%4==0 and 8<=len(shader)<65536 and shader[:4]==bytes.fromhex('0003ffff') and shader[-4:]==bytes.fromhex('ffff0000'),'Invalid receiver bytecode')
    meta=parse(original)
    parents=[t for t in meta['techniques'] if t['name']=='lightVolumeShadowTexPoint']
    require(len(parents)==1,'Missing/ambiguous native point receiver')
    indices={p['ps'] for p in parents[0]['passes']};require(len(indices)==1,'Ambiguous native receiver program')
    index=next(iter(indices))-1;require(0<=index<len(meta['pixel']),'Receiver index out of range')
    source=meta['pixel'][index];require(source['offset']-4>=source['record_start'],'Receiver length fields absent')
    length=struct.pack('<HH',len(shader),len(shader))
    output=original[:source['offset']-4]+length+shader+original[source['record_end']:]
    after=parse(output)
    for stage in ('vertex','pixel'):
        require(len(meta[stage])==len(after[stage]),'Program count changed')
        for i,(before,new) in enumerate(zip(meta[stage],after[stage])):
            if stage=='pixel' and i==index:
                require(before['bindings']==new['bindings'] and new['sha256']==hashlib.sha256(shader).hexdigest(),'Receiver binding/program changed')
            else:require(record(original,before)==record(output,new),'Unrelated upstream program changed')
    require(original[meta['variables_offset']:]==output[after['variables_offset']:],'Upstream parameters/techniques/names changed')
    return output,dict(upstream_sha256=hashlib.sha256(original).hexdigest(),output_sha256=hashlib.sha256(output).hexdigest(),receiver_sha256=hashlib.sha256(shader).hexdigest(),pixel_index=index,other_programs_preserved=len(meta['vertex'])+len(meta['pixel'])-1,parameters_and_techniques_identical=True,runtime_verified=False)

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for key in ('upstream','shader','output'):p.add_argument('--'+key,type=Path,required=True)
    a=p.parse_args();require(not a.output.exists(),'Preserve existing output')
    output,receipt=pair(a.upstream.read_bytes(),a.shader.read_bytes());a.output.mkdir(parents=True)
    (a.output/'deferred_lighting.fxc').write_bytes(output);(a.output/'RESULT.json').write_text(json.dumps(receipt,indent=2)+'\n',encoding='utf-8');print(json.dumps(receipt))
