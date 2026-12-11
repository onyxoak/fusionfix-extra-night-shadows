"""Generate the audited complete modern CopyLight callback, including lazy paths.

pefile/capstone are audit-tool dependencies; normal builds use the stored shape.
The input hash and RVAs constrain regeneration, never runtime version selection.
"""
from pathlib import Path
import argparse,hashlib
import pefile,capstone
p=argparse.ArgumentParser(description=__doc__);p.add_argument('official_asi',type=Path)
p.add_argument('--output',type=Path,default=Path(__file__).resolve().parents[2]/'source/FusionCopyPattern403.hpp');a=p.parse_args()
raw=a.official_asi.read_bytes();assert hashlib.sha256(raw).hexdigest()=='08eda94d9f2f80e76a0e1fed41e382d9aee56bd62c85d78eb33ad02e332ae43c'
image=pefile.PE(data=raw);base=image.OPTIONAL_HEADER.ImageBase;data=image.get_memory_mapped_image()
start,end=0xd5070,0xd5261;code=data[start:end];mask=bytearray([255]*len(code));refs=[]
for block in image.DIRECTORY_ENTRY_BASERELOC:
 for entry in block.entries:
  if entry.type==3 and start<=entry.rva<end:
   offset=entry.rva-start;assert offset+4<=len(code);mask[offset:offset+4]=b'\0'*4;refs.append((offset,False))
cs=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for ins in cs.disasm(code,base+start):
 if ins.bytes[0]==0xe8 and len(ins.bytes)==5:
  offset=ins.address-base-start+1;mask[offset:offset+4]=b'\0'*4;refs.append((offset,True))
out=['#pragma once','// Derived from FusionFix contributors, GPL-3.0; preserve upstream attribution.','// e9475a7 comvars.ixx: CRenderPhaseDeferredLighting_LightsToScreen::CopyLight.','#include "FusionDiscovery218.hpp"','namespace fusion_copy403 {','using fusion_discovery218::Pattern;using fusion_discovery218::Ref;']
for suffix,value in [('bytes',code),('mask',mask)]:out.append('inline constexpr uint8_t copy_'+suffix+'[]{'+','.join(map(str,value))+'};')
out.append('inline constexpr Ref copy_refs[]{'+','.join('{'+str(o)+','+str(r).lower()+'}' for o,r in refs)+'};')
out.append('inline constexpr Pattern copyPattern{"modern_copy403",copy_bytes,copy_mask,sizeof(copy_bytes),copy_refs,std::size(copy_refs)};')
out.append('}');a.output.write_text('\n'.join(out)+'\n',encoding='utf-8');print('Generated full 497-byte modern copy callback shape.')
out.pop()
for name,start in [('traffic',0x14c8e0),('flags',0x14cdf0),('entity',0xee970),('effect',0x153590),('ordered',0x150860),('pool',0x13b670)]:
 instructions=list(cs.disasm(data[start:start+1024],base+start))
 end=next(ins.address-base for ins in instructions if ins.mnemonic=='int3')
 code=data[start:end];mask=bytearray([255]*len(code));refs=[]
 for block in image.DIRECTORY_ENTRY_BASERELOC:
  for entry in block.entries:
   if entry.type==3 and start<=entry.rva<end:
    offset=entry.rva-start;assert offset+4<=len(code);mask[offset:offset+4]=b'\0'*4;refs.append((offset,False))
 for ins in cs.disasm(code,base+start):
  if ins.bytes[0]==0xe8 and len(ins.bytes)==5:
   offset=ins.address-base-start+1;mask[offset:offset+4]=b'\0'*4;refs.append((offset,True))
 for suffix,value in [('bytes',code),('mask',mask)]:out.append('inline constexpr uint8_t '+name+'_'+suffix+'[]{'+','.join(map(str,value))+'};')
 out.append('inline constexpr Ref '+name+'_refs[]{'+','.join('{'+str(o)+','+str(r).lower()+'}' for o,r in refs)+'};')
 out.append('inline constexpr Pattern '+name+'Pattern{"modern_'+name+'403",'+name+'_bytes,'+name+'_mask,sizeof('+name+'_bytes),'+name+'_refs,std::size('+name+'_refs)};')
 print(name,len(code))
out.append('}');a.output.write_text('\n'.join(out)+'\n',encoding='utf-8')
