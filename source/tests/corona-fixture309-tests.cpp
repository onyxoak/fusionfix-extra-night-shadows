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
#include <vector>
#include "TrafficSignalIdentity.hpp"
#include "ModelLightRegistry20.hpp"
#include "ModelLightSubmission20.hpp"
#include "NativeProjectionRegistry66.hpp"
#include "CoronaLightPolicy20.hpp"

namespace fixture309 {
uint32_t game=0x400000,currentFrame=10;
std::atomic<bool> addonActive{true};bool fault{},collision{},publishFails{};
namespace PlayerShadowAllocation {bool Enabled(){return true;}}
std::map<uintptr_t,std::vector<uint8_t>> memory;
template<class T> void Put(uintptr_t at,const T& value){auto& bytes=memory[at];bytes.resize(sizeof(value));std::memcpy(bytes.data(),&value,sizeof(value));}
bool Read(uintptr_t at,void* out,size_t n){
 if(fault)return false;
 for(const auto& [base,bytes]:memory)if(at>=base&&uint64_t(at)+n<=uint64_t(base)+bytes.size()){
  std::memcpy(out,bytes.data()+at-base,n);return true;
 }
 return false;
}
struct SafetyHookContext {uint32_t esp{},ebp{},edi{};};
namespace ModelEffectObserver {
using namespace model_effect_observer;
std::atomic<bool> enabled{true};
void (*nativeFixture256)(const Invocation&,uint32_t,uint32_t,uint32_t) noexcept=nullptr;
struct LastErrorScope {DWORD saved=GetLastError();~LastErrorScope(){SetLastError(saved);}};
uint32_t Frame(){return currentFrame;}
bool Copy(uintptr_t at,void* out,size_t n){return Read(at,out,n);}
struct Sample {
 bool diagnostic{},packetCopied{},ownerMatched{},modelInfoMatched{},descriptorCopied{},matrixCopied{};
 std::array<float,3> direction{},up{},position{},color{};
 float intensity{},radius{},innerCone{},outerCone{};uint32_t promotedKey{};
 std::array<uint8_t,0x6c> descriptor{};traffic_signal::Identity identity{};
};
struct Local {model_light_submission20::State state;std::array<Sample,8> samples{};} local;
namespace ModelValue68 {
struct Binding {};
bool Matches(const Binding&){return false;}
void (*legacyFixture304)(const Invocation&,uint32_t,uint32_t,uint32_t) noexcept=nullptr;
}
}
namespace TrafficSignal {
struct Match {traffic_signal::Identity identity{};uint32_t modelInfo{},kind{};std::array<uint8_t,68> ownerPose109{};};
std::map<uint32_t,Match> owners;
bool MatchOwner(uint32_t owner,Match& result){if(fault||!owners.contains(owner))return false;result=owners[owner];return true;}
bool MatchOwnerWithDescriptor48(uint32_t owner,Match& out,uint32_t descriptor,void* bytes,size_t n,bool& copied){copied=MatchOwner(owner,out)&&Read(descriptor,bytes,n);return copied;}
}
namespace fusionfix::shadows {struct FloatingPointState {~FloatingPointState(){}};}
namespace traffic_signal {using ::traffic_signal::Identity;namespace fresh_page {struct Operation44 {explicit Operation44(unsigned=32){}~Operation44(){}};}}
namespace immediate_region33 {struct Scope {~Scope(){}};}
namespace Liberty20 {
bool Copy(uintptr_t at,void* out,size_t n){return Read(at,out,n);}
bool CopyLocal(uintptr_t at,void* out,size_t n){return Read(at,out,n);}
bool Collision(uint32_t){return collision;}
}
enum class Mutation {None,Frame,Nonce,Owner,Descriptor,Matrix,Ordinal,Model,Key,Stack,Effect,Invalid,Unresolved,Unsampled,Submitted,Nested,RegistryRetire,Generation,Bytes,RegistryLock,FixtureLock};
Mutation mutation{};bool mutated{};
void Mutate();
namespace ModelLightShadow20 {
bool requested=true;std::atomic<bool> active{true};std::atomic_flag lock=ATOMIC_FLAG_INIT;
struct Registry: model_light20::Registry<16> {
 bool Publish(uint32_t key){
  if(publishFails)return false;
  const auto result=model_light20::Registry<16>::Publish(key);
  Mutate();return result;
 }
} registry;
std::atomic<uint32_t> identitiesPublished32{};
}
namespace NativeProjection66 {
using Constructed244=void(*)(const native_projection66::Packet&,uint32_t,const native_projection66::ConstructorContext&)noexcept;
std::atomic<Constructed244> constructed244{nullptr};
bool OwnKey(uint32_t key){return key>=64;}
}
ModelEffectObserver::ModelValue68::Binding ModelBinding69(const native_projection66::ConstructorContext&){return {};}
namespace OwnHeadlightCaster {bool(*staticFixtureObserve328)(uint32_t)noexcept=nullptr;bool(*staticFixtureExclude328)(uint32_t,uintptr_t,uint32_t)noexcept=nullptr;
void (*labRenderObserver)(uint32_t,uint32_t,uint32_t,bool)noexcept=nullptr;
bool (*boxExclude216)(uint32_t,uintptr_t,uint32_t)noexcept=nullptr;
}
namespace VehicleBoxes216 {bool Exclude(uint32_t,uintptr_t,uint32_t){return false;}}
void Event(int,const char*,const char*){}
#include "FixtureShadow244Runtime.inc"
unsigned submitted{},notified{},constructorCalls{};uint32_t submittedKey{},submittedType{},submittedFlags{},submittedInterior{},submittedRoom{},submittedTexture{};
unsigned recordsAtStore{};std::array<float,3> submittedPosition{},submittedDirection{},submittedColor{};uint32_t submittedRadius{},submittedIntensity{};
void Notify(const ModelEffectObserver::Invocation& invocation,uint32_t key,uint32_t type,uint32_t flags) noexcept {
 if(mutation==Mutation::RegistryLock)ModelLightShadow20::lock.test_and_set();
 ++notified;FixtureShadow244::Legacy304(invocation,key,type,flags);
}
void Store(int,int type,int flags,int direction,int,int position,int color,int intensity,int,int texture,int radius,int,int,int interior,int room,int key){
 // The keyed flag4 packet bypasses the original constructor observer. This
 // test deliberately never calls Constructed244: the new producer notification
 // must have populated the real fixture ledger before native submission.
 ++submitted;submittedKey=uint32_t(key);submittedType=uint32_t(type);submittedFlags=uint32_t(flags);
 submittedInterior=uint32_t(interior);submittedRoom=uint32_t(room);submittedTexture=uint32_t(texture);
 recordsAtStore=FixtureShadow244::recorded.load();submittedRadius=uint32_t(radius);submittedIntensity=uint32_t(intensity);
 std::memcpy(submittedPosition.data(),reinterpret_cast<void*>(uintptr_t(uint32_t(position))),12);
 std::memcpy(submittedDirection.data(),reinterpret_cast<void*>(uintptr_t(uint32_t(direction))),12);
 std::memcpy(submittedColor.data(),reinterpret_cast<void*>(uintptr_t(uint32_t(color))),12);
}
namespace CShadows {
uint32_t* pFrameCounter=&currentFrame;
struct Hook {decltype(&Store) fun=Store;} hbStoreStaticShadow;
}
namespace CoronaLight20 {
std::atomic<bool> active{true};corona_light20::Settings settings;
std::atomic<uint32_t> emitted{},refused{},approximated{},collisions{},contextRefused{};
#include <corona-submit309-extracted.inc>
}
const uint32_t owner=0x10000,info=0x40000,descriptor=0x60000,effect=0x70000,matrix=0x80000;
SafetyHookContext regs{};
void Mutate(){
 if(mutated)return;mutated=true;auto* c=ModelEffectObserver::local.state.Current();
 if(!c)return;
 switch(mutation){
 case Mutation::Frame:++currentFrame;break;
 case Mutation::Nonce:++c->nonce;break;
 case Mutation::Owner:++c->owner;break;
 case Mutation::Descriptor:++c->descriptor;break;
 case Mutation::Matrix:++c->matrix;break;
 case Mutation::Ordinal:++c->ordinal;break;
 case Mutation::Model:++c->modelInfo;break;
 case Mutation::Key:++c->proposedKey;break;
 case Mutation::Stack:++c->preStack;break;
 case Mutation::Effect:++c->effect;break;
 case Mutation::Invalid:c->invalid=true;break;
 case Mutation::Unresolved:c->resolved=false;break;
 case Mutation::Unsampled:c->sampled=false;break;
 case Mutation::Submitted:c->submitted=true;break;
 case Mutation::Nested:{auto child=*c;child.preStack-=32;child.proposedKey=child.owner+child.ordinal;assert(ModelEffectObserver::local.state.Enter(child));break;}
 case Mutation::RegistryRetire:ModelLightShadow20::registry.Free(1,owner);break;
 case Mutation::Generation:++TrafficSignal::owners[owner].identity.reference;break;
 case Mutation::Bytes:{auto bytes=ModelEffectObserver::local.samples[0].descriptor;bytes[0]++;Put(descriptor,bytes);break;}
 case Mutation::RegistryLock:break; // Inject at observer entry, after publisher releases its own lock.
 case Mutation::FixtureLock:FixtureShadow244::lock.test_and_set();break;
 default:break;
 }
}
uint32_t Bits(float f){return std::bit_cast<uint32_t>(f);}
void Reset(){
 memory.clear();TrafficSignal::owners.clear();currentFrame=10;fault=collision=publishFails=false;mutation=Mutation::None;mutated=false;
 addonActive=true;ModelEffectObserver::enabled=true;ModelEffectObserver::local={};
 ModelLightShadow20::registry={};assert(ModelLightShadow20::registry.Configure(0x30000000));
 ModelLightShadow20::requested=true;ModelLightShadow20::active=true;ModelLightShadow20::lock.clear();
 FixtureShadow244::requested=true;FixtureShadow244::records={};FixtureShadow244::selected={};FixtureShadow244::selectedThread=0;
 FixtureShadow244::lock.clear();FixtureShadow244::recorded=0;FixtureShadow244::bound=0;FixtureShadow244::excluded=0;FixtureShadow244::refused=0;
 submitted=notified=constructorCalls=submittedKey=recordsAtStore=0;
 CoronaLight20::active=true;CoronaLight20::emitted=0;
 ModelEffectObserver::ModelValue68::legacyFixture304=Notify;
 std::array<uint8_t,108> bytes{};bytes[0x5b]=0;
 const float radius=42,intensity=4,size=2;
 std::memcpy(bytes.data()+0x38,&radius,4);std::memcpy(bytes.data()+0x3c,&intensity,4);std::memcpy(bytes.data()+0x5c,&size,4);Put(descriptor,bytes);
 const uint32_t hash=1117016355;Put(info+0x3c,hash);
 std::array<float,16> pose{};pose[0]=pose[5]=pose[10]=pose[15]=1;pose[12]=2;pose[13]=4;pose[14]=6;Put(matrix,pose);
 for(uint32_t entity:{owner,0x20000u,0x30000u}){
  const auto pointer=entity+0x100;Put(entity+0x20,pointer);Put(entity+0x2e,uint16_t(7));
  auto p=pose;if(entity==0x30000)p[12]+=10;Put(pointer,p);
  TrafficSignal::Match match{};match.modelInfo=info;match.identity={1,2,3,entity,4,5,hash};TrafficSignal::owners[entity]=match;
 }
 model_effect_observer::Invocation c{};c.frame=currentFrame;c.nonce=1;c.preStack=0x90000;c.owner=owner;c.effect=effect;c.matrix=matrix;c.ordinal=4;c.modelInfo=info;c.proposedKey=owner+4;c.sampled=true;
 assert(ModelEffectObserver::local.state.Enter(c));
 assert(ModelEffectObserver::local.state.Resolve({currentFrame,c.preStack,model_effect_observer::DispatchReturn,effect,matrix,owner,effect,descriptor,c.proposedKey}));
 auto& sample=ModelEffectObserver::local.samples[0];sample.ownerMatched=sample.modelInfoMatched=sample.descriptorCopied=sample.matrixCopied=true;
 sample.descriptor=bytes;sample.identity=TrafficSignal::owners[owner].identity;
 regs={0xa0000,c.preStack-8,descriptor};
 std::array<uint32_t,13> dispatch{};dispatch[0]=effect;dispatch[1]=matrix;dispatch[2]=Bits(.75f);dispatch[6]=c.proposedKey;dispatch[7]=123;dispatch[8]=45;dispatch[9]=0x12345;
 Put(c.preStack,dispatch);
 // The saved caller and first dispatch argument share an actual stack window.
 std::array<uint32_t,14> stack{};stack[0]=game+model_effect_observer::DispatchReturn;std::copy(dispatch.begin(),dispatch.end(),stack.begin()+1);
 memory.erase(c.preStack);Put(c.preStack-4,stack);
 std::array<uint32_t,15> corona{c.proposedKey,255,64,32,Bits(2),0xb0000,Bits(300),0,Bits(1),0,Bits(5),0,0,0,1};Put(regs.esp,corona);
 Put(0xb0000,std::array<float,3>{2,4,6});
}
void Submit(){CoronaLight20::Submit(regs);}
void Shadow(){FixtureShadow244::Observe(submittedKey,1,4,true);}
}
int main(){
 using namespace fixture309;
#if defined(CORONA311_EXPECT_MODEL_OFF_GAP)
 Reset();ModelLightShadow20::requested=false;Submit();
 assert(submitted==1&&notified==1&&!FixtureShadow244::recorded&&!recordsAtStore);
 std::cout<<"REPRO311 baseline310 actual glow-only Submit notifies the observer but model-only request gate rejects the fixture\n";
 return 0;
#elif defined(CORONA309_EXPECT_UNOBSERVED)
 Reset();Submit();assert(submitted==1&&!notified&&!FixtureShadow244::recorded&&!recordsAtStore);
 std::cout<<"REPRO309 baseline302 actual corona Submit publishes illumination without recording its emitting fixture\n";
 return 0;
#else
 Reset();const auto nativeBefore=memory;Submit();
 assert(submitted==1&&notified==1&&FixtureShadow244::recorded==1&&recordsAtStore==1&&!constructorCalls&&memory==nativeBefore);
 assert(submittedType==0&&submittedFlags==4&&submittedInterior==123&&submittedRoom==45&&submittedTexture==0x12345);
 assert((submittedPosition==std::array<float,3>{2,4,6})&&(submittedDirection==std::array<float,3>{0,0,-1}));
 assert(submittedRadius==Bits(42.f)&&submittedIntensity==Bits(3.f)&&submittedColor[0]==1.f);
 Shadow();assert(FixtureShadow244::Exclude(submittedKey,owner,4)&&FixtureShadow244::Exclude(submittedKey,0x20000,5));
 assert(!FixtureShadow244::Exclude(submittedKey,0x30000,4)&&!FixtureShadow244::Exclude(submittedKey+64,owner,4));
 const auto firstKey=submittedKey;Submit();assert(submitted==2&&notified==2&&submittedKey==firstKey&&ModelLightShadow20::registry.used==1);
 Shadow();assert(FixtureShadow244::Exclude(submittedKey,owner,4));
 // The observation is optional: its absence cannot remove original lighting.
 Reset();ModelEffectObserver::ModelValue68::legacyFixture304=nullptr;Submit();assert(submitted==1&&!notified&&!FixtureShadow244::recorded);
 for(auto change:{Mutation::Frame,Mutation::Nonce,Mutation::Owner,Mutation::Descriptor,Mutation::Matrix,Mutation::Ordinal,Mutation::Model,Mutation::Key,Mutation::Stack,Mutation::Effect,Mutation::Invalid,Mutation::Unresolved,Mutation::Unsampled,Mutation::Submitted,Mutation::Nested}){
  Reset();mutation=change;Submit();assert(submitted==1&&!notified&&!FixtureShadow244::recorded);
 }
 // Real Legacy304 repeats registry, descriptor, generation and pose proof.
 // Refused observation leaves the exact existing illuminating call intact.
 for(auto change:{Mutation::RegistryRetire,Mutation::Generation,Mutation::Bytes,Mutation::RegistryLock,Mutation::FixtureLock}){
  Reset();mutation=change;Submit();assert(submitted==1&&notified==1&&!FixtureShadow244::recorded);
 }
 Reset();publishFails=true;Submit();assert(!submitted&&!notified&&!FixtureShadow244::recorded);
 Reset();collision=true;Submit();assert(!submitted&&!notified&&!FixtureShadow244::recorded);
 Reset();fault=true;Submit();assert(!submitted&&!notified&&!FixtureShadow244::recorded);
 Reset();TrafficSignal::owners.erase(owner);Submit();assert(!submitted&&!notified&&!FixtureShadow244::recorded);
 Reset();ModelLightShadow20::registry.used=16;Submit();assert(!submitted&&!notified&&!FixtureShadow244::recorded);
 Reset();FixtureShadow244::requested=false;Submit();assert(submitted==1&&notified==1&&!FixtureShadow244::recorded);
 Reset();currentFrame++;Submit();assert(!submitted&&!notified&&!FixtureShadow244::recorded);
 // The registry is shared by independently requested producers. Glow-only
 // Custom configurations must not require native model promotion as well.
 Reset();ModelLightShadow20::requested=false;Submit();
 assert(submitted==1&&notified==1&&FixtureShadow244::recorded==1&&recordsAtStore==1);
 Shadow();assert(FixtureShadow244::Exclude(submittedKey,owner,4)&&FixtureShadow244::Exclude(submittedKey,0x20000,5));
 assert(!FixtureShadow244::Exclude(submittedKey,0x30000,4));
 for(auto change:{Mutation::Frame,Mutation::Nonce,Mutation::Invalid,Mutation::Nested,Mutation::RegistryRetire,Mutation::Generation,Mutation::Bytes,Mutation::RegistryLock,Mutation::FixtureLock}){
  Reset();ModelLightShadow20::requested=false;mutation=change;Submit();
  assert(submitted==1&&!FixtureShadow244::recorded);
 }
 // Producer Off is enforced by the actual Submit, not by the shared observer.
 Reset();ModelLightShadow20::requested=false;CoronaLight20::active=false;Submit();assert(!submitted&&!notified&&!FixtureShadow244::recorded);
 Reset();ModelLightShadow20::requested=false;ModelLightShadow20::active=false;Submit();assert(!submitted&&!notified&&!FixtureShadow244::recorded);
 Reset();ModelLightShadow20::requested=false;addonActive=false;Submit();assert(!submitted&&!notified&&!FixtureShadow244::recorded);
 Reset();ModelLightShadow20::requested=false;publishFails=true;Submit();assert(!submitted&&!notified&&!FixtureShadow244::recorded);
 Reset();ModelLightShadow20::requested=false;collision=true;Submit();assert(!submitted&&!notified&&!FixtureShadow244::recorded);
 Reset();ModelLightShadow20::requested=false;TrafficSignal::owners.erase(owner);Submit();assert(!submitted&&!notified&&!FixtureShadow244::recorded);
 std::cout<<"PASS309 actual corona Submit + real Legacy304 fixture recording, constructor-independent publication, own-alias exclusion/other-lamp preservation, room/texture forwarding, repeated-key publication, stale/current/registry/generation/descriptor/locks/refusals; no live visual claim\n";
 std::cout<<"PASS311 actual glow-only Custom producer/model-off/shared-registry observation, actual producer and master Off, failed publication and full fresh legacy ownership gates\n";
#endif
}
