from pathlib import Path
import hashlib,json,sys
source=Path(sys.argv[1]);out=Path(sys.argv[2]);out.mkdir(parents=True,exist_ok=True)
fixture=(source/'tests/fixture-shadow244-tests.cpp').read_text()
prefix=fixture[:fixture.index('int main(){')]
prefix=prefix.replace('#include "NativeProjectionRegistry66.hpp"','#include "NativeProjectionRegistry66.hpp"\n#include "core/ShadowFloatingPointState.hpp"\n#include "core/HeadlightCasterPolicy.hpp"\n#include "PerformanceWorkAvoidance224.hpp"')
prefix=prefix.replace('namespace fusionfix::shadows {struct FloatingPointState{};}','namespace fusionfix::shadows {using ::fusionfix::shadows::FloatingPointState;}')
prefix=prefix.replace('struct Operation44 {explicit Operation44(unsigned=32){}};','struct Operation44 {explicit Operation44(unsigned=32){}};struct LocalReadScope233 {LocalReadScope233(){}~LocalReadScope233(){}};')
prefix=prefix.replace('namespace immediate_region33 {struct Scope{};}','namespace immediate_region33 {struct Scope {Scope(){}~Scope(){}};}')
prefix=prefix.replace('game=0x400000,frame=10','game=0x400000,testNativeFrame=10').replace('match=false','testAssociationMatches=false')
prefix=prefix.replace('return frame;','return testNativeFrame;').replace('return match;','return testAssociationMatches;')
prefix=prefix.replace('Invocation invocation;','Invocation testInvocation;').replace('return &invocation;','return &testInvocation;')
prefix=prefix.replace('frame=10;fault=false;match=true;','testNativeFrame=10;fault=false;testAssociationMatches=true;').replace('invocation={};','testInvocation={};')
prefix=prefix.replace('Constructed(packet,frame,{})','Constructed(packet,testNativeFrame,{})')
prefix=prefix.replace('namespace Liberty20 {bool CopyLocal(uintptr_t at,void* p,size_t n){return Read(at,p,n);}}',
 'namespace Liberty20 {bool CopyLocal(uintptr_t at,void* p,size_t n){SetLastError(999);return Read(at,p,n);}}')
prefix=prefix[:prefix.rfind('}')]
prefix=prefix.replace('SetLastError(999);return Read(at,p,n);', 'SetLastError(999);\n#ifdef LIBERTY_FINAL_CASTER374_TEST\nif(::witnessReaderClobber374)_mm_setcsr(_mm_getcsr()^0x2000u);\n#endif\nreturn Read(at,p,n);')
(out/'fixture-prefix373.inc').write_text(prefix)
text=(source/'standalone-runtime.cpp').read_text();a=text.index('void Caster(SafetyHookContext& regs) {');b=text.index('void Contact(',a);caster=text[a:b]
assert caster.count('!FixtureShadow244::NeedsCaster373(OwnHeadlightCaster::context.boxLightKey216,regs.esi)')==1
(out/'caster-current373.inc').write_text(caster.replace('void Caster(','void CasterProposed373(',1))
reference=(source/'tests/caster372-reference373.inc').read_bytes()
assert hashlib.sha256(reference).hexdigest()=='816383c35842dbc174814bafa674d7b678ebea3a04fe1de474f761dec8a92154'
(out/'caster-old373.inc').write_bytes(reference)
(out/'caster-mutant373.inc').write_text(reference.decode().replace('\r\n','\n').replace('void CasterOld373(','void CasterMutant373(',1))
core=(source/'core/ShadowCasterRuntime.inl').read_text();a=core.index('    static bool Exclude(uintptr_t entity, uint32_t type, bool artificial) noexcept');b=core.index('\n    }',a)+6
(out/'own-exclude373.inc').write_text(core[a:b])
fx=(source/'FixtureShadow244Runtime.inc').read_text();a=fx.index('// FIXTURE_CASTER373_HINT_BEGIN');b=fx.index('// FIXTURE_CASTER373_HINT_END',a)
(out/'fixture-hint373.inc').write_text(fx[a:b])
copy=(source/'LibertyLighting20Runtime.inc').read_text();a=copy.index('__declspec(noinline) bool CopyLocal(');b=copy.index('\nbool Copy(',a)
(out/'real-copy373.inc').write_text(copy[a:b])
catalog=(source/'ModelLightCatalogRuntime20.inc').read_text();a=catalog.index('struct LastErrorScope {');b=catalog.index('\n};',a)+3
(out/'last-error373.inc').write_text(catalog[a:b])
files=['standalone-runtime.cpp','FixtureShadow244Runtime.inc','LibertyLighting20Runtime.inc','ModelLightCatalogRuntime20.inc',
 'core/ShadowCasterRuntime.inl','tests/fixture-shadow244-tests.cpp','tests/caster372-reference373.inc']
(out/'inputs373.json').write_text(json.dumps({n:hashlib.sha256((source/n).read_bytes()).hexdigest() for n in files},indent=2)+'\n')

# Exact prior accepted373 callback, independent of the374 observer additions.
reference374=(source/'tests/caster373-reference374.inc').read_bytes()
assert hashlib.sha256(reference374).hexdigest()=='59b74dfa9c2c459a08a2a2063d8683203f2699358454e0f99648e1d94e8b4171'
(out/'caster-before374.inc').write_bytes(reference374)
