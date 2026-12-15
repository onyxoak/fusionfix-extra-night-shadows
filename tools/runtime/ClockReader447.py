"""Independent read-only clock check; caller supplies authenticated module info."""
from pathlib import Path
import ctypes as c
import hashlib,re,struct,sys
import pefile
_cached={}
def read_clock(pid,game):
 path=Path(game['path']);assert hashlib.sha256(path.read_bytes()).hexdigest()=='08759a5516f9837920ea504436236bbab89d0826a8e4d04ff106345177b5345d'
 base=game['base'];key=(str(path),base)
 if key not in _cached:
  pe=pefile.PE(str(path));pe.relocate_image(base);disk=pe.get_memory_mapped_image()
  pattern=re.compile(b''.join(re.escape(bytes.fromhex(t)) if t not in ('....','.') else t.encode() for t in ['a3','....','8b4424','.','a3','....','8b4424','.','a3','....','a1']),re.S)
  matches=[]
  for section in pe.sections:
   if section.Characteristics&0x20000000:matches.extend(section.VirtualAddress+m.start() for m in pattern.finditer(disk[section.VirtualAddress:section.VirtualAddress+section.Misc_VirtualSize]))
  assert len(matches)==1,matches
  at=matches[0];_cached[key]=(at,disk[at:at+24],[struct.unpack_from('<I',disk,at+i)[0] for i in [1,10,19]])
 at,instructions,addresses=_cached[key]
 k=c.WinDLL('kernel32',use_last_error=True);k.OpenProcess.argtypes=[c.c_uint32,c.c_int,c.c_uint32];k.OpenProcess.restype=c.c_void_p;k.ReadProcessMemory.argtypes=[c.c_void_p,c.c_void_p,c.c_void_p,c.c_size_t,c.POINTER(c.c_size_t)];k.CloseHandle.argtypes=[c.c_void_p]
 h=k.OpenProcess(0x1010,False,pid);assert h
 def read(address,n):
  assert base<=address and address+n<=base+game['size']
  data=(c.c_ubyte*n)();got=c.c_size_t();assert k.ReadProcessMemory(h,address,data,n,c.byref(got)) and got.value==n;return bytes(data)
 try:
  assert read(base+at,24)==instructions
  values=[int.from_bytes(read(a,n),'little') for a,n in zip(addresses,[1,1,2])]
  assert 0<=values[0]<24 and 0<=values[1]<60 and 0<=values[2]<60
  return dict(hours=values[0],minutes=values[1],seconds=values[2],instruction_rva=at,addresses=addresses,read_only=True,unique_live_instruction_verified=True)
 finally:k.CloseHandle(h)
