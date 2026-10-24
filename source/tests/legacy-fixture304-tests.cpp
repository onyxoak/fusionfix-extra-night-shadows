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
void (*nativeFixture256)(const Invocation&,uint32_t,uint32_t,uint32_t) noexcept=nullptr;
struct LastErrorScope{DWORD value=GetLastError();~LastErrorScope(){SetLastError(value);}};
uint32_t Frame(){return frame;}
bool Copy(uintptr_t at,void* p,size_t n){return Read(at,p,n);}
struct Sample {bool diagnostic{},packetCopied{};std::array<float,3> direction{},up{},position{},color{};float intensity{},radius{},innerCone{},outerCone{};uint32_t promotedKey{};};
struct Local {model_light_submission20::State state;std::array<Sample,8> samples{};}local;

}
namespace TrafficSignal {
struct Match {traffic_signal::Identity identity{};uint32_t modelInfo{},kind{};std::array<uint8_t,68> ownerPose109{};};
std::map<uint32_t,Match> owners;
bool MatchOwner(uint32_t owner,Match& out){if(fault||!owners.contains(owner))return false;out=owners[owner];return true;}
bool MatchOwnerWithDescriptor48(uint32_t owner,Match& out,uint32_t descriptor,void* bytes,size_t n,bool& copied){copied=MatchOwner(owner,out)&&Read(descriptor,bytes,n);return copied;}
}
namespace fusionfix::shadows {struct FloatingPointState{};}
namespace traffic_signal {using ::traffic_signal::Identity;namespace fresh_page {struct Operation44 {explicit Operation44(unsigned=32){}};}}
namespace immediate_region33 {struct Scope{};}
namespace Liberty20 {bool CopyLocal(uintptr_t at,void* p,size_t n){return Read(at,p,n);}}
namespace NativeProjection66 {
using Constructed244=void(*)(const native_projection66::Packet&,uint32_t,const native_projection66::ConstructorContext&)noexcept;
std::atomic<Constructed244> constructed244{nullptr};
bool OwnKey(uint32_t key){return key>=64;}
}
namespace ModelLightShadow20 {bool requested=true;std::atomic<bool> active{true};std::atomic_flag lock=ATOMIC_FLAG_INIT;model_light20::Registry<16> registry;}
struct SafetyHookContext {uint32_t esp{},ebp{},edi{};};
enum class Mutation304 {None,Refuse,WrongPacketKey,WrongPacketType,MissingShadowFlag,Frame,Nonce,Arguments,Depth,Descriptor,Generation,RegistryRetire,RegistryContention,FixtureContention,ReusedPending};
Mutation304 mutation304=Mutation304::None;unsigned finishCalls304{};
void Mutate304();
namespace ModelEffectObserver {
using namespace model_effect_observer;
uint32_t FinishPoint68(SafetyHookContext&,uint32_t,const std::array<uint32_t,18>&,const PointEvidence&,const Invocation* current,Sample&,std::array<uint32_t,32>* owned) noexcept {
 ++finishCalls304;if(mutation304==Mutation304::Refuse)return 0;
 auto identity=TrafficSignal::owners[current->owner].identity;std::array<uint8_t,0x6c> bytes{};assert(Read(current->descriptor,bytes.data(),bytes.size()));
 auto* entry=ModelLightShadow20::registry.Observe(identity,current->ordinal,current->descriptor,current->modelInfo,bytes,current->frame);
 assert(entry&&ModelLightShadow20::registry.Publish(entry->key));
 (*owned)[24]=entry->key;(*owned)[18]|=4u;const auto key=entry->key;
 Mutate304();
 if(mutation304==Mutation304::WrongPacketKey)++(*owned)[24];
 if(mutation304==Mutation304::WrongPacketType)(*owned)[17]=1;
 if(mutation304==Mutation304::MissingShadowFlag)(*owned)[18]&=~4u;
 return key;
}
#include "ModelPointValue68Runtime.inc"
}
ModelEffectObserver::ModelValue68::Binding ModelBinding69(const native_projection66::ConstructorContext&){return {};}

namespace OwnHeadlightCaster {bool(*staticFixtureObserve328)(uint32_t)noexcept=nullptr;bool(*staticFixtureExclude328)(uint32_t,uintptr_t,uint32_t)noexcept=nullptr;void (*labRenderObserver)(uint32_t,uint32_t,uint32_t,bool)noexcept=nullptr;bool(*boxExclude216)(uint32_t,uintptr_t,uint32_t)noexcept=nullptr;}
namespace VehicleBoxes216 {bool Exclude(uint32_t,uintptr_t,uint32_t){return fallback;}}
void Event(int,const char*,const char*){}
#include "FixtureShadow244Runtime.inc"
void Reset(){
 memory.clear();TrafficSignal::owners.clear();frame=10;fault=false;match=true;fallback=false;addonActive=true;invocation={};
 FixtureShadow244::records={};FixtureShadow244::selected={};FixtureShadow244::requested=true;FixtureShadow244::recorded=0;
 ModelEffectObserver::local={};ModelEffectObserver::ModelValue68::pending={};
 ModelLightShadow20::registry={};assert(ModelLightShadow20::registry.Configure(0x30000000));
 ModelLightShadow20::active=true;ModelLightShadow20::lock.clear();FixtureShadow244::lock.clear();finishCalls304=0;mutation304=Mutation304::None;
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

namespace test244 {
void Mutate304(){
 using namespace ModelEffectObserver;auto& pending=ModelValue68::pending[0];auto* current=local.state.Current();
 switch(mutation304){
 case Mutation304::Frame:++frame;break;
 case Mutation304::Nonce:++current->nonce;break;
 case Mutation304::Arguments:++pending.arguments[5];break;
 case Mutation304::Depth:{auto child=*current;++child.nonce;child.preStack-=32;assert(local.state.Enter(child));break;}
 case Mutation304::Descriptor:{std::array<uint8_t,108> bytes{};bytes[0]=1;Put(current->descriptor,bytes);break;}
 case Mutation304::Generation:++TrafficSignal::owners[current->owner].identity.reference;break;
 case Mutation304::RegistryRetire:ModelLightShadow20::registry.Free(TrafficSignal::owners[current->owner].identity.pool,current->owner);break;
 case Mutation304::RegistryContention:ModelLightShadow20::lock.test_and_set();break;
 case Mutation304::FixtureContention:FixtureShadow244::lock.test_and_set();break;
 case Mutation304::ReusedPending:++pending.invocation.nonce;break;
 default:break;
 }
}
ModelEffectObserver::ModelValue68::Binding Begin304(uint32_t site){
 using namespace ModelEffectObserver;using namespace model_effect_observer;
 Reset();invocation={};invocation.owner=0x10000;invocation.modelInfo=0x40000;invocation.descriptor=0x60000;invocation.frame=frame;
 invocation.preStack=0x90000;invocation.effect=0x70000;invocation.matrix=0x80000;invocation.ordinal=4;invocation.proposedKey=0x10004;
 invocation.nonce=1;invocation.sampled=true;assert(local.state.Enter(invocation));
 assert(local.state.Resolve({frame,invocation.preStack,DispatchReturn,invocation.effect,invocation.matrix,invocation.owner,invocation.effect,invocation.descriptor,invocation.proposedKey}));
 const auto abi=model_light_submission20::Layout(site);std::array<uint32_t,18> args{};args[0]=invocation.effect;args[1]=abi.type;args[5]=0xb0000;args[6]=0xc0000;
 assert(local.state.Submission({frame,invocation.preStack,DispatchReturn,invocation.effect,invocation.descriptor,site,abi.type,0,0}));
 SafetyHookContext regs{0xa0000,invocation.preStack-8,invocation.descriptor};
 ModelValue68::canReplace=[](uint32_t,uint32_t,uint32_t)noexcept{return true;};
 assert(ModelValue68::TryDefer(regs,site,args,*local.state.Current(),local.samples[0]));
 ModelValue68::legacyFixture304=FixtureShadow244::Legacy304;
 const auto slot=ModelValue68::ReturnSlot(regs.esp,site);
 return {game+0x6bd194,slot,slot+0xa8,args[5],args[6],abi.type,0x40,0};
}
}
int main(){
 using namespace test244;using namespace ModelEffectObserver;using namespace model_effect_observer;
 for(uint32_t site:{WrapperPoint,DirectPoint,model_light_submission20::WrapperSpot,model_light_submission20::DirectSpot}){
  auto binding=Begin304(site);std::array<uint32_t,32> packet{};packet[17]=binding.type;packet[18]=binding.flags;
  const auto nativeBefore=memory;const auto key=ModelValue68::Fallback(packet,frame,binding);
  assert(key&&packet[24]==key&&memory==nativeBefore&&finishCalls304==1);
  assert(!ModelValue68::Matches(binding)); // Consumption is still one-shot.
  FixtureShadow244::Observe(key,1,4,true);assert(FixtureShadow244::Exclude(key,0x10000,4)&&FixtureShadow244::Exclude(key,0x20000,5));
  assert(!FixtureShadow244::Exclude(key,0x30000,4)&&!FixtureShadow244::Exclude(key+64,0x10000,4));
  assert(!ModelValue68::Fallback(packet,frame,binding)&&finishCalls304==1);
  ModelValue68::Completed(binding);assert(!ModelValue68::pending[0].present);
  // No invalid constructor association reaches registration or fixture observation.
  for(unsigned field=0;field<9;++field){
   auto valid=Begin304(site),bad=valid;std::array<uint32_t,32> output{};output[17]=valid.type;output[18]=valid.flags;
   switch(field){case 0:++bad.caller;break;case 1:++bad.returnSlot;break;case 2:++bad.destination;break;case 3:++bad.position;break;case 4:++bad.color;break;case 5:bad.type=1;break;case 6:bad.flags^=8;break;case 7:++bad.key;break;case 8:++frame;break;}
   assert(!ModelValue68::Fallback(output,frame,bad)&&!finishCalls304&&!FixtureShadow244::recorded.load());
  }
  for(auto change:{Mutation304::WrongPacketKey,Mutation304::WrongPacketType,Mutation304::MissingShadowFlag,Mutation304::Refuse,Mutation304::Frame,Mutation304::Nonce,Mutation304::Arguments,Mutation304::Depth,Mutation304::Descriptor,Mutation304::Generation,Mutation304::RegistryRetire,Mutation304::RegistryContention,Mutation304::FixtureContention,Mutation304::ReusedPending}){
   auto valid=Begin304(site);std::array<uint32_t,32> output{};output[17]=valid.type;output[18]=valid.flags;mutation304=change;
   (void)ModelValue68::Fallback(output,frame,valid);assert(!FixtureShadow244::recorded.load());
  }
 }
 std::cout<<"PASS304 actual consumed fallback/issued legacy registry/fresh fixture recording, four native ABIs, single-use and constructor rejection, nested/stale/reused-generation/refusal/lock guards\n";
}
