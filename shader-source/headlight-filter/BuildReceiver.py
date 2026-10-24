"""Build the paired receiver after the ordinary source configure step."""
from pathlib import Path
import ctypes as c, hashlib, sys
from AppendReceiver import append
root=Path(__file__).resolve().parents[2]
baseline=Path(sys.argv[1]) if len(sys.argv)>1 else root/'build/proxy278/deferred_lighting.fxc'
assembly=(Path(__file__).resolve().parent/'headlight-filter.asm').read_bytes()
dll=c.WinDLL('d3dcompiler_47.dll'); fn=dll.D3DAssemble
fn.argtypes=[c.c_void_p,c.c_size_t,c.c_char_p,c.c_void_p,c.c_void_p,c.c_uint,c.POINTER(c.c_void_p),c.POINTER(c.c_void_p)]
fn.restype=c.c_long
def blob(p):
    table=c.cast(p,c.POINTER(c.POINTER(c.c_void_p))).contents
    address=c.WINFUNCTYPE(c.c_void_p,c.c_void_p)(table[3])(p)
    size=c.WINFUNCTYPE(c.c_size_t,c.c_void_p)(table[4])(p)
    value=c.string_at(address,size)
    c.WINFUNCTYPE(c.c_ulong,c.c_void_p)(table[2])(p)
    return value
buffer=c.create_string_buffer(assembly);code=c.c_void_p();error=c.c_void_p()
status=fn(buffer,len(assembly),b'OnyxOak-headlight-filter',None,None,0,c.byref(code),c.byref(error))
message=blob(error).decode(errors='replace') if error else ''
assert status>=0,message
output,_=append(baseline.read_bytes(),blob(code))
assert hashlib.sha256(output).hexdigest()=='acb300b0d83c34731101ef882a73520ec0604997612b1b34517fad8b8c1e45f7'
target=root/'build/release-shaders/deferred_lighting.fxc';target.parent.mkdir(parents=True,exist_ok=True)
target.write_bytes(output);print(target)
