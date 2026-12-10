"""Regenerate audited modern owner patterns from the pinned official ASI.

Optional audit tool (pefile/capstone required); normal builds use checked-in
patterns. Pin/RVAs authenticate generator input, never runtime activation.
"""
from pathlib import Path
import argparse,hashlib
import capstone,pefile
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('official_asi',type=Path)
p.add_argument('--output',type=Path,default=Path(__file__).resolve().parents[2]/'source/FusionOwnerPatterns396.hpp')
a=p.parse_args();raw=a.official_asi.read_bytes()
assert hashlib.sha256(raw).hexdigest()=='08eda94d9f2f80e76a0e1fed41e382d9aee56bd62c85d78eb33ad02e332ae43c','Wrong audit fixture'
image=pefile.PE(data=raw);base=image.OPTIONAL_HEADER.ImageBase;data=image.get_memory_mapped_image()
relocs={entry.rva for block in image.DIRECTORY_ENTRY_BASERELOC for entry in block.entries if entry.type==3}
decoder=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
out=['#pragma once','// Instruction shapes derived from FusionFix contributors, GPL-3.0.','// e9475a7 nightshadows.ixx: fresh light owners and native exclusion records.','#include "FusionDiscovery218.hpp"','namespace fusion_owner396 {','using fusion_discovery218::Pattern;using fusion_discovery218::Ref;']
for name,start,end in [('owner',0x151b00,0x151c3e),('setup',0x154210,0x154407),('excluded',0x1533f0,0x153470),('setupCallback',0x14cc30,0x14cc52),('slotEnabled',0x1550b0,0x1550da),('slotKey',0x1550e0,0x155101)]:
 code=data[start:end];mask=bytearray([255]*len(code));refs=[]
 for at in sorted(relocs):
  if start<=at<end:
   assert at+4<=end;offset=at-start;mask[offset:offset+4]=b'\0'*4;refs.append((offset,False))
 for instruction in decoder.disasm(code,base+start):
  if instruction.bytes[0]==0xe8 and len(instruction.bytes)==5:
   offset=instruction.address-base-start+1;mask[offset:offset+4]=b'\0'*4;refs.append((offset,True))
 for suffix,value in [('bytes',code),('mask',mask)]:out.append(f'inline constexpr uint8_t {name}_{suffix}[]{{'+','.join(map(str,value))+'};')
 out.append(f'inline constexpr Ref {name}_refs[]{{'+','.join('{'+str(offset)+','+str(relative).lower()+'}' for offset,relative in refs)+'};')
 out.append(f'inline constexpr Pattern {name}Pattern{{"modern_{name}396",{name}_bytes,{name}_mask,sizeof({name}_bytes),{name}_refs,std::size({name}_refs)}};')
out.append('}');a.output.write_text('\n'.join(out)+'\n')
print('Generated complete owner/setup/exclusion/caller and slot-reader shapes.')
