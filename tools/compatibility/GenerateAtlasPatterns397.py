"""Optional pefile audit generator; checked-in patterns build without Python deps.
The fixture hash/RVAs identify generator input, never runtime activation.
"""
from pathlib import Path
import argparse,hashlib,struct
import pefile
p=argparse.ArgumentParser(description=__doc__);p.add_argument('official_asi',type=Path)
p.add_argument('--output',type=Path,default=Path(__file__).resolve().parents[2]/'source/FusionAtlasPatterns397.hpp');a=p.parse_args()
raw=a.official_asi.read_bytes();assert hashlib.sha256(raw).hexdigest()=='08eda94d9f2f80e76a0e1fed41e382d9aee56bd62c85d78eb33ad02e332ae43c','Wrong audit fixture'
image=pefile.PE(data=raw);base=image.OPTIONAL_HEADER.ImageBase;data=image.get_memory_mapped_image()
relocs={entry.rva for block in image.DIRECTORY_ENTRY_BASERELOC for entry in block.entries if entry.type==3}
start,end=0x153e70,0x154201;code=data[start:end];mask=bytearray([255]*len(code));refs=[]
groups={'ultra':(0x55124f,[]),'tile':(0x55485c,[]),'sizes':(0x568864,[]),'regions':(0x568868,[]),'cache':(0x568860,[]),'six':(0x2e1dd0,[])}
for at in sorted(relocs):
 if start<=at<end:
  assert at+4<=end;off=at-start;mask[off:off+4]=b'\0'*4;refs.append((off,False));value=struct.unpack_from('<I',data,at)[0]-base
  matches=[name for name,(target,_) in groups.items() if target==value];assert len(matches)==1
  groups[matches[0]][1].append(off)
assert all(offsets for _,offsets in groups.values())
out=['#pragma once','// Derived from FusionFix contributors, GPL-3.0; e9475a7 SetUpAtlasLayout.','// Complete relocated instruction shape; runtime addresses are discovered.','#include "FusionDiscovery218.hpp"','namespace fusion_atlas397 {','using fusion_discovery218::Pattern;using fusion_discovery218::Ref;']
for suffix,value in [('bytes',code),('mask',mask)]:out.append(f'inline constexpr uint8_t layout_{suffix}[]{{'+','.join(map(str,value))+'};')
out.append('inline constexpr Ref layout_refs[]{'+','.join('{'+str(off)+','+str(relative).lower()+'}' for off,relative in refs)+'};')
out.append('inline constexpr Pattern layoutPattern{"modern_atlas397",layout_bytes,layout_mask,sizeof(layout_bytes),layout_refs,std::size(layout_refs)};')
for name,(_,offsets) in groups.items():out.append('inline constexpr uint32_t '+name+'Operands[]{'+','.join(map(str,offsets))+'};')
out.append('}');a.output.write_text('\n'.join(out)+'\n');print('Generated complete relocated native atlas pattern and operand groups.')
