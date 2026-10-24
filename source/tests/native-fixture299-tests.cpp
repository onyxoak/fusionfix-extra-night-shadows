#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <array>
#include <atomic>
#include <cassert>
#include <cmath>
#include <cstring>
#include <iostream>
#include <map>
#include <limits>
#include <vector>
#include "TrafficSignalIdentity.hpp"
#include "ModelLightRegistry20.hpp"
#include "ModelLightSubmission20.hpp"
#include <optional>
#include "NativeProjectionRegistry66.hpp"
namespace test244 {
uint32_t game=0x400000,frame=10;std::atomic<bool> addonActive{true};bool fault=false,match=false,fallback=false;
std::map<uintptr_t,std::vector<uint8_t>> memory;
template<class T> void Put(uintptr_t at,const T& v){auto& bytes=memory[at];bytes.resize(sizeof(v));std::memcpy(bytes.data(),&v,sizeof(v));}
bool Read(uintptr_t at,void* p,size_t n){if(fault)return false;for(auto& [base,bytes]:memory)if(at>=base&&uint64_t(at)+n<=uint64_t(base)+bytes.size()){std::memcpy(p,bytes.data()+at-base,n);return true;}return false;}
using Invocation=model_effect_observer::Invocation;
Invocation invocation;
namespace ModelEffectObserver {
using ::test244::Invocation;
using namespace model_effect_observer;
bool nativeFixtures299=true;
std::atomic<bool> enabled{true};
std::atomic<uint32_t> serial{},sampled{},readRejected{},depthRejected{},contextRejected{};
void (*nativeFixture256)(const Invocation&,uint32_t,uint32_t,uint32_t) noexcept=nullptr;
struct LastErrorScope{DWORD value=GetLastError();~LastErrorScope(){SetLastError(value);}};
uint32_t Frame(){return frame;}
bool Copy(uintptr_t at,void* p,size_t n){return Read(at,p,n);}
struct Sample {Invocation invocation{};uint32_t thread{},site{},type{},flags{},key{};bool diagnostic{},packetCopied{};std::array<float,3> direction{},up{},position{},color{};float intensity{},radius{},innerCone{},outerCone{};uint32_t promotedKey{};};
struct Local {model_light_submission20::State state;std::array<Sample,8> samples{};uint32_t quotaFrame{},quota{},cadence{},lastSampleFrame{};}local;
namespace ModelValue68 {void (*legacyFixture304)(const Invocation&,uint32_t,uint32_t,uint32_t)noexcept=nullptr;bool Matches(int){return match;}
void ClearDepth(size_t){}
bool TryDefer(const auto&,uint32_t,const auto&,const auto&,auto&){return false;}}
}
namespace TrafficSignal {
struct Match {traffic_signal::Identity identity{};uint32_t modelInfo{},kind{};std::array<uint8_t,68> ownerPose109{};};
std::map<uint32_t,Match> owners;
bool MatchOwner(uint32_t owner,Match& out){if(fault||!owners.contains(owner))return false;out=owners[owner];return true;}
bool MatchOwnerWithDescriptor48(uint32_t owner,Match& out,uint32_t descriptor,void* bytes,size_t n,bool& copied){copied=MatchOwner(owner,out)&&Read(descriptor,bytes,n);return copied;}
}
namespace fusionfix::shadows {struct FloatingPointState{};}
namespace traffic_signal {using ::traffic_signal::Identity;namespace fresh_page {struct Operation44 {explicit Operation44(unsigned){}};}}
namespace immediate_region33 {struct Scope{};}
namespace Liberty20 {bool CopyLocal(uintptr_t at,void* p,size_t n){return Read(at,p,n);}}
namespace NativeProjection66 {
using Constructed244=void(*)(const native_projection66::Packet&,uint32_t,const native_projection66::ConstructorContext&)noexcept;
std::atomic<Constructed244> constructed244{nullptr};
bool OwnKey(uint32_t key){return key>=64;}
}
int ModelBinding69(const native_projection66::ConstructorContext&){return 0;}
namespace OwnHeadlightCaster {bool(*staticFixtureObserve328)(uint32_t)noexcept=nullptr;bool(*staticFixtureExclude328)(uint32_t,uintptr_t,uint32_t)noexcept=nullptr;void (*labRenderObserver)(uint32_t,uint32_t,uint32_t,bool)noexcept=nullptr;bool(*boxExclude216)(uint32_t,uintptr_t,uint32_t)noexcept=nullptr;}
namespace VehicleBoxes216 {bool Exclude(uint32_t,uintptr_t,uint32_t){return fallback;}}
void Event(int,const char*,const char*){}
namespace ModelLightShadow20 {bool requested=false;std::atomic<bool> active{true};model_light20::Registry<16> registry;std::atomic_flag lock=ATOMIC_FLAG_INIT;}
#include "FixtureShadow244Runtime.inc"
bool diagnosticsEnabled=false;
namespace CaptureDiagnostic44 {std::atomic<bool> sampleSources{false};}
namespace CoronaLight20 {bool requested=false;}
struct SafetyHookContext {uint32_t esp{},ebp{},esi{},edi{},eax{},eflags{};};
namespace shadow_cpu29 {enum class Phase {ModelPre,ModelPoint};struct Scope {Scope(Phase,int){}};}
namespace traffic_signal::fresh_page {inline void* operation44=nullptr;}
namespace traffic_signal::fresh_batch30 {
struct Span {uintptr_t address;void* output;size_t size;};
bool Copy(const Span* spans,unsigned count,auto){for(unsigned i=0;i<count;++i)if(!Read(spans[i].address,spans[i].output,spans[i].size))return false;return true;}
}
namespace TrafficSignal {bool ReadableOriginal(uintptr_t,size_t){return true;}}
unsigned unintendedPromotion299{};
namespace ModelEffectObserver {
namespace FixtureLight244 {void Correct(SafetyHookContext&,uint32_t,auto&,const Invocation&,Sample&){++unintendedPromotion299;}}
uint32_t FinishPoint68(SafetyHookContext&,uint32_t,const auto&,const auto&,const Invocation*,Sample&){++unintendedPromotion299;return 0;}
void (*nativeWorld347)(SafetyHookContext&,uint32_t,std::array<uint32_t,18>&,const Invocation&,Sample&)noexcept=nullptr;
#include <native-fixture299-pre.inc>
#include <native-fixture299-point.inc>
}
void Reset(){
 memory.clear();TrafficSignal::owners.clear();frame=10;fault=false;match=true;fallback=false;addonActive=true;invocation={};
 FixtureShadow244::records={};FixtureShadow244::selected={};FixtureShadow244::requested=true;
 ModelEffectObserver::local={};ModelEffectObserver::nativeFixtures299=true;
 const uint32_t hash=1117016355,info=0x40000;Put(info+0x3c,hash);
 Put(game+0xe95cd8+7*4,info);Put(0x60000,std::array<uint8_t,108>{});
 std::array<float,16> matrix{};matrix[0]=matrix[5]=matrix[10]=matrix[15]=1;
 matrix[12]=100;matrix[13]=200;matrix[14]=5;
 for(uint32_t entity:{0x10000u,0x20000u,0x30000u}){
  const auto pointer=entity+0x100;Put(entity+0x20,pointer);Put(entity+0x2e,uint16_t(7));
  auto pose=matrix;if(entity==0x30000)pose[12]+=10;Put(pointer,pose);
  TrafficSignal::Match owner{};owner.modelInfo=info;owner.identity={1,2,3,entity,4,5,hash};TrafficSignal::owners[entity]=owner;
 }
}
void Publish(uint32_t key=64){native_projection66::Packet packet{};packet[24]=key;FixtureShadow244::Constructed(packet,frame,{});}
}

int main(){
 using namespace test244;using namespace model_effect_observer;
 // Actual production Pre and Point hooks: diagnostics and expansion requests off.
 for(uint32_t site:{WrapperPoint,DirectPoint,model_light_submission20::WrapperSpot,model_light_submission20::DirectSpot}){
  for(uint32_t flags:{4u,7u}){
   Reset();const uint32_t owner=0x10000,descriptor=0x60000,effect=0x70000,matrix=0x80000,preStack=0x90000,pointStack=0xa0000;
   constexpr uint32_t key=0x10004;std::array<uint32_t,25> pre{};pre[PreOrdinalOffset/4]=4;pre[PreModelOffset/4]=0x40000;pre[PreKeyOffset/4]=key;Put(preStack,pre);
   SafetyHookContext regs{};regs.esp=preStack+PreStackAdjustment;regs.esi=owner;regs.edi=effect;regs.eax=matrix;
   ModelEffectObserver::Pre(regs);
   auto* current=ModelEffectObserver::local.state.Current();assert(current&&current->sampled&&!current->invalid);
   assert(!ModelEffectObserver::local.samples[0].diagnostic&&!ModelLightShadow20::requested&&!CoronaLight20::requested);
   assert(ModelEffectObserver::local.state.Resolve({frame,preStack,DispatchReturn,effect,matrix,owner,effect,descriptor,key}));
   const auto abi=model_light_submission20::Layout(site);std::array<uint32_t,18> args{};args[0]=effect;args[1]=abi.type;args[2]=flags;args[abi.keyOffset/4]=key;Put(pointStack,args);
   Put(preStack-4,std::array<uint32_t,3>{game+DispatchReturn,effect,matrix});regs.esp=pointStack;regs.ebp=preStack-8;regs.edi=descriptor;
   const auto before=memory;ModelEffectObserver::nativeFixture256=FixtureShadow244::Native256;ModelEffectObserver::Point(regs,site);
   assert(current->submitted&&!current->invalid);assert(!unintendedPromotion299&&memory==before);
   FixtureShadow244::Observe(key,1,4,true);
   assert(FixtureShadow244::Exclude(key,owner,4));
   assert(FixtureShadow244::Exclude(key,0x20000,5));
   assert(!FixtureShadow244::Exclude(key,0x30000,4));
   assert(!FixtureShadow244::Exclude(key+64,owner,4));
  }
 }
 // Mutation canary: restoring the old sampling policy loses native ownership.
 Reset();ModelEffectObserver::nativeFixtures299=false;SafetyHookContext regs{};regs.esp=0x90008;regs.esi=0x10000;regs.edi=0x70000;regs.eax=0x80000;ModelEffectObserver::Pre(regs);
 assert(ModelEffectObserver::local.state.Current()&&!ModelEffectObserver::local.state.Current()->sampled);
 assert(!FixtureShadow244::Find259(0x10004,frame));
 std::cout<<"PASS299 production Pre/Point native ownership, diagnostics off, no expanded lights, unchanged native packets, emitting-support-only exclusion, all four point/spot ABIs, legacy sampling canary\n";
}
