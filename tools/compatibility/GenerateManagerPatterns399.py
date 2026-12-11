"""Regenerate complete pinned native-manager shapes (optional audit tool).

Requires pefile/capstone. Audit RVAs and hash constrain this generator's input;
runtime discovery uses relocated instructions/bindings, never a version label.
"""
from pathlib import Path
import argparse,hashlib,struct
import pefile,capstone
p=argparse.ArgumentParser(description=__doc__);p.add_argument('official_asi',type=Path)
p.add_argument('--output',type=Path,default=Path(__file__).resolve().parents[2]/'source/FusionManagerPatterns399.hpp')
a=p.parse_args();raw=a.official_asi.read_bytes()
assert hashlib.sha256(raw).hexdigest()=='08eda94d9f2f80e76a0e1fed41e382d9aee56bd62c85d78eb33ad02e332ae43c'
image=pefile.PE(data=raw);base=image.OPTIONAL_HEADER.ImageBase;data=image.get_memory_mapped_image()
relocs={e.rva for b in image.DIRECTORY_ENTRY_BASERELOC for e in b.entries if e.type==3}
decoder=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
out=['#pragma once','// Derived from ThirteenAG and FusionFix contributors, GPL-3.0.',
 '// e9475a7 nightshadows.ixx: complete CWarpShadowUpdate and SkipStillShadows.',
 '#include <array>','#include "FusionDiscovery218.hpp"','namespace fusion_manager399 {',
 'using fusion_discovery218::Pattern;using fusion_discovery218::Ref;']
groups={'slots':0x550bf8,'frame':0x3b23e8,'cache':0x568860,'native':0x56c938}
for name,start,end in [('manager',0x1516c0,0x151a23),('skip',0x154ee0,0x1550aa)]:
 if name=='skip':
  while data[end-1]==0xcc:end-=1
 code=data[start:end];mask=bytearray([255]*len(code));refs=[];operands={n:[] for n in groups};skipped=[]
 instructions=list(decoder.disasm(code,base+start));assert sum(i.size for i in instructions)==len(code)
 assert instructions[-1].mnemonic in ('call','ret'),instructions[-1].mnemonic
 for at in sorted(relocs):
  if start<=at<end:
   assert at+4<=end;offset=at-start;mask[offset:offset+4]=b'\0'*4;refs.append((offset,False))
   value=struct.unpack_from('<I',data,at)[0]-base
   for n,target in groups.items():
    if value==target:operands[n].append(offset)
   if 0x56c878<=value<0x56c898:skipped.append((offset,value-0x56c878))
 calls=[]
 for i in instructions:
  if i.bytes[0]==0xe8 and i.size==5:
   offset=i.address-base-start+1;mask[offset:offset+4]=b'\0'*4;refs.append((offset,True));calls.append((offset,int(i.op_str,16)-base))
 for suffix,value in [('bytes',code),('mask',mask)]:out.append(f'inline constexpr uint8_t {name}_{suffix}[]{{'+','.join(map(str,value))+'};')
 out.append(f'inline constexpr Ref {name}_refs[]{{'+','.join('{'+str(o)+','+str(r).lower()+'}' for o,r in refs)+'};')
 out.append(f'inline constexpr Pattern {name}Pattern{{"modern_{name}399",{name}_bytes,{name}_mask,sizeof({name}_bytes),{name}_refs,std::size({name}_refs)}};')
 for n,offsets in operands.items():
  if offsets:out.append(f'inline constexpr uint32_t {name}_{n}Operands[]{{'+','.join(map(str,offsets))+'};')
 out.append(f'inline constexpr std::array<std::array<uint32_t,2>,{len(skipped)}> {name}_skippedOperands{{{{'+','.join('{'+str(o)+','+str(b)+'}' for o,b in skipped)+'}};')
 if name=='manager':
  target=[o for o,t in calls if t==0x154ee0];assert len(target)==1
  out.append(f'inline constexpr uint32_t skipCallOperand={target[0]};')
 print(name,hex(start),hex(end),'bindings',{n:len(v) for n,v in operands.items()},'skipped',len(skipped))
out.append('}');a.output.write_text('\n'.join(out)+'\n')
