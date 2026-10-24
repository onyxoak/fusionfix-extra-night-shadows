#include <windows.h>
#include <array>
#include <atomic>
#include <cstring>
#include <cstdint>
#include <cassert>
#include <iostream>
#include <vector>
#include "core/HeadlightCasterPolicy.hpp"
#include "core/ShadowCasterCE.hpp"
namespace experiment_perf {template<class T>void Count(bool active,T& v){if(active)++v;}}
namespace ShadowTrace34 {struct Event{uint32_t a,b,c,d;int e,f,g,h;float i,j,k,l;};void Emit(Event){}}
bool bHeadlightShadows=true,bVehicleNightShadows=true,bTrafficSelfShadowFix=true;
namespace CShadows {uint32_t frame=9;uint32_t* pFrameCounter=&frame;struct Stable{bool submitted=true;bool IsSubmittedBeam(uintptr_t)const{return submitted;}}gStableHeadlightShadow;}
namespace CPlayer {uintptr_t current=0;uintptr_t Find(){return current;}uintptr_t(*findPlayerCar)()=Find;}
unsigned validations=0,fallcalls=0;uintptr_t witnessOwner=0,fallbackOwner=0;uint32_t privateKey=0x77777000;
uintptr_t Owner(uintptr_t key)noexcept{++validations;return key==privateKey?witnessOwner:0;}
bool Beam(uintptr_t key,uintptr_t owner)noexcept{++validations;return key==privateKey&&witnessOwner&&owner==witnessOwner;}
fusionfix::shadows::ce::BeamPriorityEvidence32 Priority(uintptr_t key)noexcept{++validations;return {key==privateKey?witnessOwner:0,7};}
volatile unsigned foreignVisits146=0;fusionfix::shadows::ce::BeamPriorityEvidence32 ForeignPriority(uintptr_t key)noexcept{foreignVisits146=foreignVisits146+1;return Priority(key);}
uintptr_t Fallback(uintptr_t)noexcept{++fallcalls;return fallbackOwner;}
#include "head-capture143-baseline.inc"
#include "head-capture146-extracted.inc"
using Context=fusionfix::shadows::caster::Context;
unsigned prepares317=0;uint32_t preparedKey317{},preparedSlot317{};
uint64_t Prepare317(uint32_t key,uint32_t slot)noexcept{++prepares317;preparedKey317=key;preparedSlot317=slot;return 77;}
bool Box317(uint32_t,uintptr_t,uint32_t)noexcept{return false;}
unsigned staticCalls328=0,staticExclusions328=0;bool staticAccept328=true;unsigned mutation328=0;
uint8_t* image328=nullptr;uint8_t* pass328=nullptr;
bool StaticObserve328(uint32_t key)noexcept{
 ++staticCalls328;
 if(mutation328==1)++CShadows::frame;
 if(mutation328==2){uint32_t changed=99;std::memcpy(image328+fusionfix::shadows::ce::casterguard::SlotKeyRva,&changed,4);}
 if(mutation328==3){uint32_t changed=1;std::memcpy(pass328+0x940,&changed,4);}
 return key==0x1234&&staticAccept328;
}
bool StaticExclude328(uint32_t key,uintptr_t entity,uint32_t type)noexcept{++staticExclusions328;return key==0x1234&&entity==0x5678&&type==4;}
bool Equal(const Context&a,const Context&b){return a.car==b.car&&a.occupants==b.occupants&&a.ownBeam==b.ownBeam&&a.trafficBeamKey==b.trafficBeamKey&&a.trafficBeamOwner==b.trafficBeamOwner;}
int main(){
 namespace ce=fusionfix::shadows::ce;namespace g=ce::casterguard;
 std::vector<uint8_t> image(0x1200000),pass(0x944),car(0x2000);auto base=reinterpret_cast<uintptr_t>(image.data());auto carAt=reinterpret_cast<uintptr_t>(car.data());
 Baseline143::base=Candidate146::base=base;Baseline143::enabled=Candidate146::enabled=true;
 ce::AdditionalVehicleBeamOwner=Owner;ce::AdditionalVehicleBeam=Beam;ce::AdditionalVehicleBeamPriority32=Priority;
 Candidate146::singlePriority146=Priority;Candidate146::singleOwner146=Owner;Candidate146::singleBeam146=Beam;
 std::array<uintptr_t,9> occupants{1,2,3,4,5,6,7,8,9};std::memcpy(car.data()+0xf50,occupants.data(),sizeof(occupants));
 auto put=[&](size_t at,auto value){std::memcpy(image.data()+at,&value,sizeof(value));};auto passput=[&](size_t at,auto value){std::memcpy(pass.data()+at,&value,sizeof(value));};passput(0x938,int32_t(1));passput(0x940,uint32_t(1));
 unsigned cases=0,oldOwn=0,newOwn=0;
 for(unsigned flags=0;flags<16;++flags)for(unsigned occupied=0;occupied<2;++occupied)for(unsigned keyCase=0;keyCase<4;++keyCase)for(unsigned ownerCase=0;ownerCase<3;++ownerCase)for(unsigned foreign=0;foreign<2;++foreign){
  bHeadlightShadows=flags&1;bVehicleNightShadows=flags&2;bTrafficSelfShadowFix=flags&4;Baseline143::additionalCasterOwner=Candidate146::additionalCasterOwner=(flags&8)?Fallback:nullptr;
  fallbackOwner=0x99888000;CPlayer::current=occupied?carAt:0;witnessOwner=ownerCase==0?0:ownerCase==1?carAt:0x11222000;
  uint32_t key=keyCase==0?privateKey:keyCase==1?uint32_t(carAt):keyCase==2?uint32_t(carAt+1):0x55666000;
  put(g::DeferredFlagRva,uint8_t(0));put(g::SlotActiveRva+0x110,uint8_t(1));put(g::SlotKindRva+0x110,uint32_t(4));put(g::SlotKeyRva+0x110,key);
  ce::AdditionalVehicleBeamPriority32=foreign?ForeignPriority:Priority;
  validations=fallcalls=0;auto old=Baseline143::Capture(pass.data());const auto oldReads=validations,oldFallback=fallcalls;
  validations=fallcalls=0;auto next=Candidate146::Capture(pass.data());const auto newReads=validations;assert(Equal(old,next)&&oldFallback==fallcalls);assert(newReads<=oldReads);
  for(auto entity:{uintptr_t(0),carAt,uintptr_t(0x11222000),uintptr_t(1),uintptr_t(0xabcdef)})for(unsigned type=1;type<5;++type)for(bool artificial:{false,true})assert(fusionfix::shadows::caster::Exclude(old,entity,type,artificial)==fusionfix::shadows::caster::Exclude(next,entity,type,artificial));
  if(foreign)assert(oldReads==newReads);
  if(flags==7&&occupied&&keyCase==0&&ownerCase==1&&!foreign){oldOwn=oldReads;newOwn=newReads;assert(oldReads==2&&newReads==1);}++cases;
 }
 // Off/deferred/inactive and nonheadlight kinds retain original return values.
 for(unsigned kind:{3u,5u}){put(g::SlotKindRva+0x110,kind);assert(Equal(Baseline143::Capture(pass.data()),Candidate146::Capture(pass.data())));}
 put(g::DeferredFlagRva,uint8_t(1));assert(Equal(Baseline143::Capture(pass.data()),Candidate146::Capture(pass.data())));
 Baseline143::enabled=Candidate146::enabled=false;assert(Equal(Baseline143::Capture(pass.data()),Candidate146::Capture(pass.data())));
 // Actual capture binds a pass token only in an immediate active map scope;
 // Scope restores the outer token and nested capture cannot overwrite it.
 Candidate146::enabled=true;Candidate146::boxExclude216=Box317;Candidate146::boxPrepare317=Prepare317;
 bHeadlightShadows=bVehicleNightShadows=bTrafficSelfShadowFix=false;CPlayer::current=0;
 put(g::DeferredFlagRva,uint8_t(0));put(g::SlotActiveRva+0x110,uint8_t(1));put(g::SlotKindRva+0x110,uint32_t(4));put(g::SlotKeyRva+0x110,uint32_t(0x1234));
 auto captured317=Candidate146::Capture(pass.data());assert(captured317.boxPlanGeneration317==77&&prepares317==1&&preparedKey317==0x1234&&preparedSlot317==1);
 {fusionfix::shadows::caster::Scope scope317(Candidate146::context,captured317);
  auto nested317=Candidate146::Capture(pass.data());assert(!nested317.boxPlanGeneration317&&prepares317==1);
 }assert(!Candidate146::context.boxPlanGeneration317);
 put(g::DeferredFlagRva,uint8_t(1));assert(!Candidate146::Capture(pass.data()).boxPlanGeneration317&&prepares317==1);
 std::cout<<"PASS146 actual old/new Capture "<<cases<<" states; own-private validation "<<oldOwn<<" -> "<<newOwn<<"; exclusions/occupants/foreign tuple fallback preserved\n";
 // The static refresh never enters vehicle preparation or generic row-zero admission.
 image328=image.data();pass328=pass.data();
 Candidate146::staticFixtureObserve328=StaticObserve328;Candidate146::staticFixtureExclude328=StaticExclude328;
 auto setup328=[&](){mutation328=0;staticAccept328=true;Candidate146::context={};
  put(g::DeferredFlagRva,uint8_t(0));passput(0x938,int32_t(1));passput(0x940,uint32_t(0));
  put(g::SlotKeyRva,uint32_t(0x1234));put(g::SlotKindRva,uint32_t(3));put(g::SlotActiveRva,uint8_t(1));};
 setup328();auto static328=Candidate146::Capture(pass.data());assert(static328.staticFixtureKey328==0x1234);
 assert(!static328.boxLightKey216&&!static328.boxPlanGeneration317&&!static328.car&&!static328.trafficBeamOwner&&!static328.ownBeam&&prepares317==1);
 {fusionfix::shadows::caster::Scope scope(Candidate146::context,static328);
  assert(Candidate146::Exclude(0x5678,4,true));assert(!Candidate146::Exclude(0x5678,4,false));
  assert(!Candidate146::Exclude(0x5678,2,true));
  {fusionfix::shadows::caster::Scope nested(Candidate146::context,{});assert(!Candidate146::context.staticFixtureKey328);}
  assert(Candidate146::context.staticFixtureKey328==0x1234);
 }assert(!Candidate146::context.staticFixtureKey328);
 for(unsigned m:{1u,2u,3u}){setup328();mutation328=m;assert(!Candidate146::Capture(pass.data()).staticFixtureKey328);}
 setup328();staticAccept328=false;assert(!Candidate146::Capture(pass.data()).staticFixtureKey328);
 for(unsigned kind:{0u,4u,5u}){setup328();put(g::SlotKindRva,uint32_t(kind));assert(!Candidate146::Capture(pass.data()).staticFixtureKey328);}
 for(unsigned key:{0u,UINT32_MAX}){setup328();put(g::SlotKeyRva,uint32_t(key));assert(!Candidate146::Capture(pass.data()).staticFixtureKey328);}
 setup328();put(g::SlotActiveRva,uint8_t(0));assert(!Candidate146::Capture(pass.data()).staticFixtureKey328);
 setup328();put(g::DeferredFlagRva,uint8_t(1));assert(!Candidate146::Capture(pass.data()).staticFixtureKey328);
 setup328();passput(0x938,int32_t(-1));assert(!Candidate146::Capture(pass.data()).staticFixtureKey328);
 setup328();passput(0x940,uint32_t(8));assert(!Candidate146::Capture(pass.data()).staticFixtureKey328);
 setup328();auto* savedFrame328=CShadows::pFrameCounter;CShadows::pFrameCounter=nullptr;assert(!Candidate146::Capture(pass.data()).staticFixtureKey328);CShadows::pFrameCounter=savedFrame328;
 assert(prepares317==1&&staticCalls328>=5&&staticExclusions328==2);
 std::cout<<"PASS328 actual Capture static refresh, mutation guards, nested scope and vehicle isolation\n";
}


