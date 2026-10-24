#define LIBERTY_FINAL_CASTER374_TEST
inline bool witnessReaderClobber374=false;
#define main PreviousMain373
#include "fixture-caster373-tests.cpp"
#undef main

namespace test244 {
#include "caster-before374.inc"
fixture_trace326::Event Last374(){const auto n=fixture_trace326::published.load();assert(n);return fixture_trace326::ring[(n-1)%512].event;}
unsigned Checks374(){
 unsigned checks=0;
 // Keep existing full actual fixture/own-exclusion behavior tests unchanged.
 assert(PreviousMain373(0,nullptr)==0);++checks;
 Reset();OwnHeadlightCaster::context={};OwnHeadlightCaster::enabled=true;
 PoleStaticPartition141::requested=false;
 fixture_trace326::lease=&CaptureDiagnostic44::sampleSources;
 CaptureDiagnostic44::sampleSources=false;
 SafetyHookContext cold{1,1,1,0,11,22,0,44,55};const auto reads=reads326;
 const auto published=fixture_trace326::published.load();CasterProposed373(cold);
 assert(cold.eip==game+0x6e374f&&reads326==reads&&fixture_trace326::published.load()==published);++checks;
 // Old373/new374 return/GPR parity across actual callback branches, both
 // lease states, native modes and owner/missing context. No diagnostic result
 // can authorize a different caster. Old373 reference is hash-pinned separately.
 for(bool lease:{false,true})for(uint32_t type:{1u,2u,3u,4u})for(uint32_t mode:{0u,1u,2u})for(bool own:{false,true})for(bool sun:{false,true}){
  Reset();OwnHeadlightCaster::enabled=true;OwnHeadlightCaster::context={};OwnHeadlightCaster::boxExclude216=nullptr;
  if(own){OwnHeadlightCaster::context.car=0x10000;OwnHeadlightCaster::context.ownBeam=true;OwnHeadlightCaster::context.occupants[0]=0x10000;}
  PoleStaticPartition141::requested=false;CaptureDiagnostic44::sampleSources=lease;
  alignas(16) unsigned char parityStack[32]{};parityStack[11]=sun?1:0;Put(uintptr_t(parityStack),parityStack);
  fixture_trace326::Scope parityScope(GetCurrentThreadId(),0);if(lease)fixture_trace326::currentPass374.key=0x10001;
  SafetyHookContext oldRegs{0x10000,type,uintptr_t(parityStack),0,11,22,mode,44,55},newRegs=oldRegs;
  CasterBefore374(oldRegs);CasterProposed373(newRegs);
  assert(!std::memcmp(&oldRegs,&newRegs,sizeof(oldRegs)));++checks;
 }
 OwnHeadlightCaster::context={};
 CaptureDiagnostic44::sampleSources=false;
 // No active Render scope: a lease arriving mid-render grants no stale metadata.
 CaptureDiagnostic44::sampleSources=true;
 const auto beforeUnscoped=fixture_trace326::published.load();FinalCaster374::Observe(0x10000,2,1,0,true,true,false,false);
 assert(fixture_trace326::published.load()==beforeUnscoped);++checks;
 {
  fixture_trace326::Scope outer(GetCurrentThreadId(),0);
  auto& m=fixture_trace326::currentPass374;m.key=0x10001;m.slot=1;m.kind=4;m.active=1;
  m.status=383;m.before=m.after=testNativeFrame;m.radius=0x42480000;
  alignas(16) unsigned char stack[32]{};stack[11]=0;Put(uintptr_t(stack),stack);
  Put(0x10000+0x2e,uint16_t(7));Put(0x10000+0x24,uint32_t(0x12345678));Put(0x10000+0x4c,uint32_t(0x90000));
  // Fill sampled budget with unrelated geometry. Critical native owner candidates
  // remain observable with absent Context, without granting policy authority.
  for(unsigned i=0;i<4;++i)FinalCaster374::Observe(0x80000+i*128,1,uintptr_t(stack),0,true,true,false,true);
  const auto prior=fixture_trace326::published.load();const auto limitedBefore=FinalCaster374::limited.load();
  FinalCaster374::Observe(0x80000,1,uintptr_t(stack),0,true,true,false,true);
  assert(fixture_trace326::published.load()==prior&&FinalCaster374::limited==limitedBefore+1);++checks;
  FinalCaster374::Observe(0x10000,2,uintptr_t(stack),2,true,true,false,false);
  auto e=Last374();assert(e.phase==6&&e.reason==28&&e.key==0x10001&&e.entity==0x10000&&e.type==2&&e.owner==0&&e.selectedFrame==0&&e.selectedThread==2&&!(e.recordFrame&1));++checks;
  assert(e.firstFrame==7&&e.hintFrame==0x12345678&&e.hintOwner==0x90000&&(e.recordFrame&0x70)==0x70);++checks;
  // Nested pass has independent sampled budget and restores outer usage/metadata.
  {
   fixture_trace326::Scope inner(GetCurrentThreadId(),0);fixture_trace326::currentPass374.key=0x70000;
   FinalCaster374::Observe(0x80000,1,uintptr_t(stack),0,true,true,false,true);
   assert(fixture_trace326::currentPass374.sampled==1);++checks;
  }
  assert(fixture_trace326::currentPass374.sampled==4&&fixture_trace326::currentPass374.key==0x10001);++checks;
  const auto afterNested=fixture_trace326::published.load();FinalCaster374::Observe(0x80000,1,uintptr_t(stack),0,true,true,false,true);
  assert(fixture_trace326::published.load()==afterNested);++checks;
  // A lease restarting inside an unentered nested Render cannot borrow outer
  // metadata or create a false source-owner decision witness.
  CaptureDiagnostic44::sampleSources=false;
  {fixture_trace326::Scope interrupted(GetCurrentThreadId(),0);
   CaptureDiagnostic44::sampleSources=true;const auto priorInterrupted=fixture_trace326::published.load();
   FinalCaster374::Observe(0x10000,2,uintptr_t(stack),0,true,true,false,false);
   assert(fixture_trace326::published.load()==priorInterrupted);++checks;
  }
  assert(!(fixture_trace326::currentPass374.status&0x80000000u));++checks;
  // Actual Caster records final mod exclusion after unchanged own policy.
  OwnHeadlightCaster::context.car=0x10000;OwnHeadlightCaster::context.ownBeam=true;
  OwnHeadlightCaster::context.trafficBeamOwner=0x10000;OwnHeadlightCaster::context.boxLightKey216=0x10001;
  OwnHeadlightCaster::boxExclude216=nullptr;
  for(uint32_t mode=0;mode<3;++mode){
   SafetyHookContext regs{0x10000,2,uintptr_t(stack),0,11,22,mode,44,55};
   const fusionfix::shadows::FloatingPointState restore;
   unsigned short cw=0x0b7f;__asm {fldcw cw} __asm {fld1} __asm {fldpi}
   _mm_setcsr(0x3f80);alignas(16) unsigned char before[512]{},after[512]{};
   _fxsave(before);SetLastError(0x374);CasterProposed373(regs);const auto error=GetLastError();_fxsave(after);
   assert(error==0x374&&!std::memcmp(before,after,160)&&regs.eip==game+0x6e3867);++checks;
   e=Last374();assert(e.phase==6&&e.owner==0x10000&&e.selectedOwner==0x10000&&e.recordKey==0x10001&&e.selectedFrame==1&&e.selectedThread==mode&&(e.recordFrame&7)==7);++checks;
  }
  // Early allow has NO outer Caster FP scope. A reader that deliberately
  // changes MXCSR/LastError makes this helper preservation canary discriminate.
  for(unsigned bad=0;bad<2;++bad){
   fixture_trace326::currentPass374.sampled=0;OwnHeadlightCaster::context={};
   SafetyHookContext road{bad?uintptr_t(0xA0000):uintptr_t(0x10000),1,bad?uintptr_t(1):uintptr_t(stack),0,11,22,0,44,55};
   const fusionfix::shadows::FloatingPointState restore;_mm_setcsr(0x3f80);
   alignas(16) unsigned char before[512]{},after[512]{};_fxsave(before);SetLastError(0x374);
   witnessReaderClobber374=true;CasterProposed373(road);witnessReaderClobber374=false;
   const auto error=GetLastError();_fxsave(after);e=Last374();
   assert(error==0x374&&!std::memcmp(before,after,160)&&road.eip==game+0x6e374f);++checks;
   assert(e.type==1&&(e.recordFrame&8)&&!(e.recordFrame&1));++checks;
   if(!bad){assert((e.recordFrame&0xE)==0xE);++checks;}
   else {assert(!(e.recordFrame&4)&&!(e.recordFrame&0x70));++checks;}
  }
  CaptureDiagnostic44::sampleSources=false;
 }
 assert(fixture_trace326::depth==0&&fixture_trace326::currentPass374.key==0);++checks;
 return checks;
}
}
int main(){auto n=test244::Checks374();std::cout<<"PASS374 "<<n<<" final-caster scope/budget/payload and actual callback checks; admission is not GPU proof\n";}
