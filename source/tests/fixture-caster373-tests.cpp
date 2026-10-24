// Actual production Fixture Record/Fresh/Exclude + OwnHeadlight Exclude + Caster.
// Only OS memory/pool identity inputs and the unrelated pole-binding state are
// synthetic. No native light/geometry admission or source authority is invented.
#include "OwnedImageReads224.hpp"
#include "fixture-prefix373.inc"
bool bHeadlightShadows=true,bVehicleNightShadows=true;
namespace experiment_perf {void Count(bool on,std::atomic<uint32_t>& value){if(on)++value;}}
namespace OwnHeadlightCaster {
namespace policy=::fusionfix::shadows::caster;
policy::Context context{};
std::atomic<bool> enabled{true};bool diagnosticCounters=false;
std::atomic<uint32_t> casterVisits{},carExcluded{},occupantsExcluded{},trafficCarExcluded{};
#include "own-exclude373.inc"
}

struct SafetyHookContext {uintptr_t esi{},eax{},esp{},eip{},ebx{},ecx{},edx{},edi{},ebp{};};
namespace PoleCasterDiagnostic134 {bool requested=false;void Observe(uintptr_t,uint32_t,bool,bool){}}
namespace PoleDrawWitness145 {void SunCaster(uintptr_t,uint32_t,uint32_t,uintptr_t,bool){}}
namespace PoleStaticPartition141 {
bool requested=true,valid=false;
bool NeedsSlowAdmission224(uintptr_t,uint32_t type,uint32_t mode){return requested&&valid&&type==4&&mode==0;}
bool Reclassify(uintptr_t,uint32_t,uint32_t,uintptr_t,bool,uint32_t*){return false;}
}
#ifdef LIBERTY_FINAL_CASTER374_TEST
namespace CaptureDiagnostic44 {std::atomic<bool> sampleSources{false};}
namespace CShadows {uint32_t* pFrameCounter=&testNativeFrame;}
#include "FinalCaster374Runtime.inc"
#else
namespace CaptureDiagnostic44 {std::atomic<bool> sampleSources{false};}
namespace FinalCaster374 {void Observe(uintptr_t,uint32_t,uintptr_t,uint32_t,bool,bool,bool,bool) noexcept{}}
#endif
#include "caster-old373.inc"
#include "caster-current373.inc"
#include "caster-mutant373.inc"
}

namespace real_hint373 {
bool requested=true;
struct Selected {uint32_t key=64,frame=10,owner=0x10000;uint16_t modelIndex=7;}selected;
uint32_t selectedThread{};
namespace ModelEffectObserver {
#include "last-error373.inc"
uint32_t Frame() noexcept{return 10;}
}
namespace Liberty20 {
#include "real-copy373.inc"
}
#include "fixture-hint373.inc"
unsigned CheckEnvironment(){
 selectedThread=GetCurrentThreadId();
 SYSTEM_INFO system{};GetSystemInfo(&system);const auto page=system.dwPageSize;
 auto* bytes=static_cast<unsigned char*>(VirtualAlloc(nullptr,page,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));assert(bytes);
 const auto entity=reinterpret_cast<uintptr_t>(bytes)+0x100;
 *reinterpret_cast<uint16_t*>(entity+0x2e)=8;
 unsigned checks=0;
 for(unsigned mode=0;mode<4;++mode){
  // Directly exercise the production hint with REAL CopyLocal and its actual
  // guard-restoring SEH filter. These are this test's own pages, never GTA.
  DWORD old{};assert(VirtualProtect(bytes,page,PAGE_READWRITE,&old));
  *reinterpret_cast<uint16_t*>(entity+0x2e)=mode==0?7:8;
  if(mode==2)assert(VirtualProtect(bytes,page,PAGE_NOACCESS,&old));
  if(mode==3)assert(VirtualProtect(bytes,page,PAGE_READWRITE|PAGE_GUARD,&old));
  const ::fusionfix::shadows::FloatingPointState restore;
  unsigned short control373=0x0b7f;
  __asm {
   fldcw control373
   fld1
   fldpi
  }
  _mm_setcsr(0x3f80);
  alignas(16) unsigned char before[512]{},after[512]{};
  _fxsave(before);SetLastError(0x373);
  const auto answer=NeedsCaster373(64,entity);
  const auto error=GetLastError();_fxsave(after);
  assert(answer==(mode==0)&&error==0x373);
  // XMM registers are saved by the real mid-hook stub. This new integer hint
  // must independently preserve legacy x87 environment/payload and MXCSR.
  assert(!std::memcmp(before,after,160));checks+=2;
  if(mode==3){MEMORY_BASIC_INFORMATION m{};assert(VirtualQuery(bytes,&m,sizeof(m))&&bool(m.Protect&PAGE_GUARD));++checks;}
 }
 assert(VirtualFree(bytes,0,MEM_RELEASE));return checks;
}
}

static unsigned short ControlWord373(){unsigned short v{};__asm {fnstcw v}return v;}
int main(int argc,char**){
 using namespace test244;
 unsigned checks=0;alignas(16) unsigned char stack[32]{};
 auto setup=[&]{
  Reset();Put(testInvocation.modelInfo+0x3c,uint32_t(0x329cf087));
  for(auto& [owner,value]:TrafficSignal::owners){(void)owner;value.identity.model=0x329cf087;}
  Publish(64);FixtureShadow244::Observe(64,1,4,true);
  OwnHeadlightCaster::context={};OwnHeadlightCaster::context.boxLightKey216=64;
  OwnHeadlightCaster::boxExclude216=FixtureShadow244::Combined;
  OwnHeadlightCaster::enabled=true;OwnHeadlightCaster::diagnosticCounters=false;
  PoleStaticPartition141::requested=true;PoleStaticPartition141::valid=false;
  work_avoidance224::mode=1;stack[11]=0;
  assert(FixtureShadow244::selected.key==64&&FixtureShadow244::selected.owner==0x10000);++checks;
 };
 auto run=[&](bool candidate,uintptr_t entity,uint32_t type,uint32_t mode=0){
  SafetyHookContext r{entity,type,uintptr_t(stack),0,11,22,mode,44,55};
  const auto before=r;const auto mxcsr=_mm_getcsr();const auto cw=ControlWord373();SetLastError(0x2244);
  if(candidate){if(argc>1)CasterMutant373(r);else CasterProposed373(r);}else CasterOld373(r);
  assert(GetLastError()==0x2244&&_mm_getcsr()==mxcsr&&ControlWord373()==cw);++checks;
  assert(r.esi==before.esi&&r.eax==before.eax&&r.esp==before.esp&&r.ebx==before.ebx&&r.ecx==before.ecx&&r.edx==before.edx&&r.edi==before.edi&&r.ebp==before.ebp);++checks;
  return r.eip;
 };
 // Actual accepted Fixture policy says own support is excluded. The current
 // wrapper bypasses that policy solely because unrelated Pole binding failed.
 setup();assert(OwnHeadlightCaster::Exclude(0x10000,4,true));++checks;
 assert(run(false,0x10000,4)==game+0x6e374f);++checks;
 if(run(true,0x10000,4)!=game+0x6e3867){std::cerr<<"MUTANT373 dropped dynamic fixture cleanup route\n";return 31;}++checks;
 // Optional pole feature OFF must not disable independent fixture exclusion.
 setup();PoleStaticPartition141::requested=false;
 assert(run(false,0x10000,4)==game+0x6e374f);assert(run(true,0x10000,4)==game+0x6e3867);checks+=2;
 // Same model/pose native alias remains the same emitting support.
 setup();assert(run(true,0x20000,4)==game+0x6e3867);++checks;
 // Different physical same-model instance, ordinary type4 geometry and Sun.
 setup();assert(run(true,0x30000,4)==game+0x6e374f);++checks;
 setup();Put(0x20000+0x2e,uint16_t(8));
 const auto beforeMatches=matches326,beforeReads=reads326;
 assert(run(true,0x20000,4)==game+0x6e374f);assert(matches326==beforeMatches&&reads326==beforeReads+1);checks+=2;
 setup();stack[11]=1;assert(run(true,0x10000,4)==game+0x6e374f);++checks;
 // Full existing callback still refuses all stale/invalid/off lifetimes.
 for(unsigned mutation=0;mutation<13;++mutation){
  setup();
  switch(mutation){
   case 0:FixtureShadow244::requested=false;break;
   case 1:addonActive=false;break;
   case 2:++testNativeFrame;break;
   case 3:fault=true;break;
   case 4:++TrafficSignal::owners[testInvocation.owner].identity.reference;break;
   case 5:Put(testInvocation.descriptor,std::array<uint8_t,108>{1});break;
   case 6:OwnHeadlightCaster::context.boxLightKey216=128;break;
   case 7:FixtureShadow244::Observe(128,2,4,true);break;
   case 8:FixtureShadow244::selectedThread=GetCurrentThreadId()+1;break;
   case 9:OwnHeadlightCaster::enabled=false;break;
   case 10:testInvocation.owner=0x20000;Publish(64);FixtureShadow244::Observe(64,1,4,true);break;
   case 11:OwnHeadlightCaster::context.boxLightKey216=0;break; // Deferred/absent pass context grants no fixture work.
   case 12:{std::array<float,16> pose{};assert(Read(0x10100,pose.data(),64));pose[12]+=1;Put(0x10100,pose);break;}
  }
  assert(run(true,0x10000,4)!=game+0x6e3867);++checks;
 }
 // No fixture candidate: preserve native ordinary fastpath, including unreadable
 // stack/entity values. This proves the proposal doesn't broaden slow work to
 // every mapped source or dereference unsupported geometry.
 setup();OwnHeadlightCaster::context.boxLightKey216=128;
 SafetyHookContext invalid{1,4,1,0};CasterProposed373(invalid);assert(invalid.eip==game+0x6e374f);++checks;
 // The unrelated pole binding succeeding restores today's expected path too.
 setup();PoleStaticPartition141::valid=true;assert(run(false,0x10000,4)==game+0x6e3867);assert(run(true,0x10000,4)==game+0x6e3867);checks+=2;
 // Native MODE1/2 can draw physical objects but NEVER needs the optional MODE0
 // pole override. This reproduces the independent fastpath bypass even when
 // that unrelated pole pass binding is valid, without a hypothetical read fault.
 for(unsigned mode:{1u,2u}){
  setup();PoleStaticPartition141::valid=true;
  assert(run(false,0x10000,4,mode)==game+0x6e374f);assert(run(true,0x10000,4,mode)==game+0x6e3867);checks+=2;
 }
 checks+=real_hint373::CheckEnvironment();
 std::cout<<"PASS373 "<<checks<<" actual wrapper/fixture checks; old dynamic exclusion bypass reproduced, proposed independent route retains fresh policy; no game/pixel proof\n";
 return 0;
}
