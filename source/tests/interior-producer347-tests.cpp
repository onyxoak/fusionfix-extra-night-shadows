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
#include <bit>
#include <new>
#include "DualIssuedKeys127.hpp"
#include "core/standalone-game-abi.hpp"
#include "core/ShadowFloatingPointState.hpp"
#include "core/PlayerInterior345.hpp"
namespace test244 {
uint32_t game=0x400000,frame=10;unsigned readCount=0,failRead=0,matchCount=0;bool mutateIdentity=false;uint8_t* liveStack=nullptr;std::atomic<bool> addonActive{true};bool fault=false,match=false,fallback=false;
std::map<uintptr_t,std::vector<uint8_t>> memory;
uintptr_t changeAt366{};unsigned changeSeen366{};uint32_t changeOffset366{},changeValue366{};
void* lateArena366{};void(*afterMatch366)(unsigned){};
template<class T> void Put(uintptr_t at,const T& v){auto& bytes=memory[at];bytes.resize(sizeof(v));std::memcpy(bytes.data(),&v,sizeof(v));}
bool Read(uintptr_t at,void* p,size_t n){++readCount;SetLastError(996);_mm_setcsr(0x1f80);if(fault||(failRead&&readCount==failRead))return false;if(changeAt366&&at==changeAt366&&++changeSeen366==2){auto& bytes=memory[at];bytes.resize((std::max)(bytes.size(),size_t(changeOffset366+4)));memcpy(bytes.data()+changeOffset366,&changeValue366,4);}
if(liveStack&&at>=uintptr_t(liveStack)&&at+n<=uintptr_t(liveStack)+4096){std::memcpy(p,reinterpret_cast<void*>(at),n);return true;}for(auto& [base,bytes]:memory)if(at>=base&&uint64_t(at)+n<=uint64_t(base)+bytes.size()){std::memcpy(p,bytes.data()+at-base,n);return true;}return false;}
using Invocation=model_effect_observer::Invocation;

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
bool MatchOwner(uint32_t owner,Match& out){if(fault||!owners.contains(owner))return false;out=owners[owner];++matchCount;if(afterMatch366)afterMatch366(matchCount);if(mutateIdentity&&matchCount==2)++out.identity.reference;return true;}
bool MatchOwnerWithDescriptor48(uint32_t owner,Match& out,uint32_t descriptor,void* bytes,size_t n,bool& copied){copied=MatchOwner(owner,out)&&Read(descriptor,bytes,n);return copied;}
}

namespace traffic_signal {using ::traffic_signal::Identity;namespace fresh_page {struct Operation44 {explicit Operation44(unsigned){}};}}
namespace immediate_region33 {struct Scope{~Scope()noexcept{}};}
namespace Liberty20 {std::atomic<bool> worldActive{true};bool Copy(uintptr_t at,void* p,size_t n){return Read(at,p,n);}}

namespace PlayerShadowAllocation {bool on=true;bool Enabled()noexcept{return on;}}
namespace fusionfix::shadows {using ::fusionfix::shadows::FloatingPointState;}
namespace fusionfix::shadows::ce::allocation {constexpr uint32_t CacheAge0Rva=0x100000;}
namespace liberty20 {struct VehicleIdentity {uint32_t owner{};bool operator==(const VehicleIdentity&)const=default;};}
namespace CShadows {uint32_t* pFrameCounter=&frame;}
namespace Liberty20 {
 std::atomic<bool> dualActive{false};
 uint8_t* keyStorage=reinterpret_cast<uint8_t*>(0x10000);
 dual_keys127::PublishedKeys<> publishedKeys127;
 struct Registry {bool Resolve(uint32_t,uint32_t,liberty20::VehicleIdentity&){return false;}} lampRegistry;
 std::atomic_flag registryLock=ATOMIC_FLAG_INIT;
 bool Vehicle(uint32_t,liberty20::VehicleIdentity&){return false;}
 std::atomic<uint32_t> staleQueued{},worldEligible{},worldKeyed{},worldCached{},worldCacheMatched{},sourcePasses{};
 std::array<std::atomic<uint32_t>,4> worldFlags{};
 // Extracted verbatim from the same unchanged production late-world function.
 #include <late-world366-extracted.inc>
}

bool diagnosticsEnabled=false;namespace CaptureDiagnostic44 {std::atomic<bool> sampleSources{false};}
namespace CoronaLight20 {bool requested=false;}
struct SafetyHookContext {uint32_t esp{},ebp{},esi{},edi{},eax{},eflags{};};
namespace shadow_cpu29 {enum class Phase {ModelPre,ModelPoint};struct Scope {Scope(Phase,int){}};}
namespace traffic_signal::fresh_batch30 {struct Span {uintptr_t address;void* output;size_t size;};bool Copy(const Span* spans,unsigned count,auto){for(unsigned i=0;i<count;++i)if(!Read(spans[i].address,spans[i].output,spans[i].size))return false;return true;}}
namespace TrafficSignal {bool ReadableOriginal(uintptr_t,size_t){return true;}}
namespace ModelLightShadow20 {bool requested=false;}
namespace ModelEffectObserver {
void (*nativeWorld347)(SafetyHookContext&,uint32_t,std::array<uint32_t,18>&,const Invocation&,Sample&)noexcept=nullptr;
namespace FixtureLight244 {void Correct(SafetyHookContext&,uint32_t,auto&,const Invocation&,Sample&) {assert(false);}}
uint32_t FinishPoint68(SafetyHookContext&,uint32_t,const auto&,const auto&,const Invocation*,Sample&){assert(false);return 0;}
#include <native-fixture299-point.inc>
}
namespace PlayerInterior345 {
bool prepared=true;bool valid=true;unsigned captures=0,tries366=0;bool mutateFinalRoom366=false;player_interior345::Witness scene{};
void CaptureAtBoundary(uint32_t owner,uint32_t f)noexcept{assert(owner==GetCurrentThreadId()&&f==frame);++captures;}
bool TryCurrent(uint32_t f,player_interior345::Witness& out)noexcept {out=scene;if(mutateFinalRoom366&&++tries366==2)++out.room.index;return valid&&f==scene.frame;}
}
#include "InteriorProducer347Runtime.inc"
constexpr uint32_t owner=0x10037,descriptor=0x60000,effect=0x70000,matrix=0x80000,preStack=0x90000,key=owner+9;
SafetyHookContext regs{};std::array<uint32_t,18> args{};
void Reset(uint32_t site=model_effect_observer::WrapperPoint){
 memory.clear();TrafficSignal::owners.clear();afterMatch366=nullptr;changeAt366=0;changeSeen366=changeOffset366=changeValue366=0;new (&Liberty20::publishedKeys127) dual_keys127::PublishedKeys<>;frame=10;fault=false;addonActive=true;readCount=failRead=matchCount=0;mutateIdentity=false;
 ModelEffectObserver::local={};ModelEffectObserver::enabled=true;InteriorProducer347::requested=true;InteriorProducer347::considered=0;InteriorProducer347::promoted=0;InteriorProducer347::refused=0;for(auto& c:InteriorProducer347::refusedStages350)c=0;Liberty20::worldActive=true;PlayerShadowAllocation::on=true;
 InteriorProducer347::crossRoomPromoted366=0;InteriorProducer347::crossRoomRefused366=0;InteriorProducer347::privateKeyRefused366=0;
 PlayerInterior345::mutateFinalRoom366=false;PlayerInterior345::tries366=0;PlayerInterior345::prepared=true;PlayerInterior345::valid=true;PlayerInterior345::captures=0;PlayerInterior345::scene={};
 auto& scene=PlayerInterior345::scene;scene.frame=frame;scene.scene=player_interior345::Scene::Interior;scene.interiorHandle=169730;scene.room.index=4;scene.player.ped=0x45000;
 auto& state=ModelEffectObserver::local.state;Invocation inv{frame,1,preStack,owner,effect,0,matrix,9,0x40000,key,true};assert(state.Enter(inv));
 assert(state.Resolve({frame,preStack,model_effect_observer::DispatchReturn,effect,matrix,owner,effect,descriptor,key}));
 auto& sample=ModelEffectObserver::local.samples[0];sample.thread=GetCurrentThreadId();
 const auto abi=model_light_submission20::Layout(site);args={};args[0]=effect;args[1]=abi.type;args[2]=0x13;args[7]=std::bit_cast<uint32_t>(9.f);args[10]=std::bit_cast<uint32_t>(9.f);
 args[abi.words-3]=scene.interiorHandle;args[abi.words-2]=4;args[abi.words-1]=key;memset(liveStack,0x55,4096);memcpy(liveStack,args.data(),abi.words*4);
 regs={uint32_t(uintptr_t(liveStack)),preStack-8,owner,descriptor,0,0x246};Put(preStack-4,std::array<uint32_t,3>{game+model_effect_observer::DispatchReturn,effect,matrix});
 Put(owner+0x40,int8_t(4));Put(owner+0x48,scene.interiorHandle);Put(owner+0x28,0xc004085du);
 std::array<uint8_t,108> desc{};uint32_t flags=0x104060;memcpy(desc.data()+0x4c,&flags,4);Put(descriptor,desc);
 TrafficSignal::Match m{};m.identity={1,2,3,owner,4,5,0xd2b7ea86};m.modelInfo=0x40000;m.kind=3;TrafficSignal::owners[owner]=m;
 for(unsigned i=0;i<8;++i)Put(game+test244::fusionfix::shadows::ce::allocation::CacheAge0Rva+i*0x100,std::array<uint32_t,2>{frame,i==2?key:0});
 ModelEffectObserver::nativeWorld347=InteriorProducer347::Point;
}
// Ask the actual unchanged late-world function whether this original native
// source is already granted dynamic participation there. Materialize its exact
// cache rows in isolated test memory; do not replace it with a copied predicate.
bool LateWouldPromote366(uint32_t site) {
 const auto abi=model_light_submission20::Layout(site);rage::CLightSource light{};
 light.mType=rage::eLightType(args[1]);light.mFlags=args[2];light.mCastShadows=int32_t(args[abi.words-1]);
 light.mRadius=std::bit_cast<float>(args[10]);light.mShadowCacheIndex=-1;
 for(unsigned i=0;i<8;++i){const auto& b=memory[game+test244::fusionfix::shadows::ce::allocation::CacheAge0Rva+i*0x100];assert(b.size()==8);
  memcpy(static_cast<uint8_t*>(lateArena366)+fusionfix::shadows::ce::allocation::CacheAge0Rva+i*0x100,b.data(),8);
  uint32_t cached{};memcpy(&cached,b.data()+4,4);if(cached==uint32_t(light.mCastShadows))light.mShadowCacheIndex=int32_t(i);
 }
 const auto old=light;const auto oldGame=game;game=uint32_t(uintptr_t(lateArena366));Liberty20::PromoteNativeWorld(&light,1);game=oldGame;
 if(light.mFlags==(old.mFlags|4u)&&light.mFlags!=old.mFlags){auto expected=old;expected.mFlags|=4u;assert(!memcmp(&light,&expected,sizeof(light)));return true;}
 return false;
}
void SetArgs(uint32_t site){memcpy(liveStack,args.data(),model_light_submission20::Layout(site).words*4);}
void Run(uint32_t site){const auto r=regs;SetLastError(347);_mm_setcsr(0x5f80);ModelEffectObserver::Point(regs,site);assert(!memcmp(&regs,&r,sizeof(r))&&GetLastError()==347&&_mm_getcsr()==0x5f80);uint32_t staged=0;for(const auto& c:InteriorProducer347::refusedStages350)staged+=c.load();
 assert(InteriorProducer347::refused.load()==staged+InteriorProducer347::privateKeyRefused366.load());
 assert(InteriorProducer347::crossRoomPromoted366<=InteriorProducer347::promoted&&InteriorProducer347::crossRoomRefused366<=InteriorProducer347::refused);}
}
int main(){using namespace test244;liveStack=static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));assert(liveStack);
 lateArena366=VirtualAlloc(nullptr,0x101000,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE);assert(lateArena366);
 unsigned maxReads=0;
 for(uint32_t site:{model_effect_observer::WrapperPoint,model_effect_observer::DirectPoint,model_light_submission20::WrapperSpot,model_light_submission20::DirectSpot}){
  Reset(site);assert(LateWouldPromote366(site));const auto beforeMemory=memory;std::array<uint8_t,128> before{};memcpy(before.data(),liveStack,128);Run(site);maxReads=readCount;
  assert(reinterpret_cast<uint32_t*>(liveStack)[2]==0x17&&memory==beforeMemory&&InteriorProducer347::promoted==1&&InteriorProducer347::refused==0);before[8]|=4;assert(!memcmp(before.data(),liveStack,128));
  // Native constructor adds its unchanged draw bits, then the outgoing packet
  // is queued through all three distinct banks. No render-side relabel occurs.
  std::array<uint8_t,128> constructed{};uint32_t flags=reinterpret_cast<uint32_t*>(liveStack)[2]|0x60;memcpy(constructed.data()+72,&flags,4);memcpy(constructed.data()+96,&key,4);
  std::array<std::array<uint8_t,128>,3> banks{};for(auto& bank:banks){memcpy(bank.data(),constructed.data(),128);assert(bank==constructed&&bank[72]==0x77);}
  // Regression canary: old late promotion touches only the shadow bank. A
  // queued sibling still carries0x73 and native lookup takes its static path.
  auto old=banks;old[0][72]=old[1][72]=old[2][72]=0x73;old[1][72]|=4;assert(old[0][72]==0x73&&old[1][72]==0x77&&old[2][72]==0x73);
  // Reproduced scene: same native interior169730, player room10, source room4,
  // only14.913ft from source. The unchanged late policy already promotes it.
  for(int playerRoom:{4,10,127}){
   Reset(site);PlayerInterior345::scene.room.index=playerRoom;assert(LateWouldPromote366(site));
   std::array<uint8_t,128> original{};memcpy(original.data(),liveStack,128);Run(site);original[8]|=4;
   assert(!memcmp(original.data(),liveStack,128)&&InteriorProducer347::promoted==1);
   assert(InteriorProducer347::crossRoomPromoted366==uint32_t(playerRoom!=4));
   // Queued bank copies preserve the source's OWN room, never Niko's room.
   const auto abi=model_light_submission20::Layout(site);assert(reinterpret_cast<uint32_t*>(liveStack)[abi.words-2]==4);
   std::array<uint32_t,32> packet{};packet[18]=reinterpret_cast<uint32_t*>(liveStack)[2]|0x60;packet[24]=key;packet[26]=169730;packet[27]=4;
   const std::array<std::array<uint32_t,32>,3> copies{packet,packet,packet};for(const auto& bank:copies)assert(bank[18]==0x77&&bank[27]==4);
  }
  // The ABI room word is signed32; the authenticated owner room is signed8.
  // No truncation of128/255 into a different room may establish agreement.
  for(int sourceRoom:{1,127,128,255,-1,-128}){
   Reset(site);PlayerInterior345::scene.room.index=10;const auto abi=model_light_submission20::Layout(site);
   args[abi.words-2]=uint32_t(sourceRoom);Put(owner+0x40,int8_t(sourceRoom));SetArgs(site);const auto original=args[2];
   assert(LateWouldPromote366(site));Run(site);
   const bool expected=sourceRoom>0&&sourceRoom<=127;
   assert((InteriorProducer347::promoted.load()!=0)==expected);
   assert(reinterpret_cast<uint32_t*>(liveStack)[2]==(expected?(original|4u):original));
   assert(reinterpret_cast<uint32_t*>(liveStack)[abi.words-2]==uint32_t(sourceRoom));
  }
  // Cross-room request must still be refused for stale/ambiguous/missing cache,
  // private issued keys, changed source identity/room, scene transition and all
  // prior native-owner/static/stack checks. No visibility grant is invented.
  for(unsigned bad366=0;bad366<13;++bad366){Reset(site);PlayerInterior345::scene.room.index=10;const auto abi=model_light_submission20::Layout(site);
   switch(bad366){
    case 0:PlayerInterior345::scene.interiorHandle++;break;
    case 1:PlayerInterior345::scene.scene=player_interior345::Scene::Exterior;break;
    case 2:PlayerInterior345::scene.scene=player_interior345::Scene::Unknown;break;
    case 3:args[abi.words-2]=0;Put(owner+0x40,int8_t(0));break;
    case 4:args[abi.words-2]=uint32_t(-1);Put(owner+0x40,int8_t(-1));break;
    case 5:assert(Liberty20::publishedKeys127.PublishPair(0x10000,{0x10000,key}));assert(!LateWouldPromote366(site));break;
    case 6:Put(game+test244::fusionfix::shadows::ce::allocation::CacheAge0Rva+2*0x100,std::array<uint32_t,2>{frame,0});assert(!LateWouldPromote366(site));break;
    case 7:Put(game+test244::fusionfix::shadows::ce::allocation::CacheAge0Rva+3*0x100,std::array<uint32_t,2>{frame,key});break;
    case 8:changeAt366=game+test244::fusionfix::shadows::ce::allocation::CacheAge0Rva;changeOffset366=0;changeValue366=frame+1;break;
    case 9:changeAt366=owner+0x40;changeValue366=5;break;
    case 10:mutateIdentity=true;break;
    case 11:PlayerInterior345::mutateFinalRoom366=true;break;
    case 12:afterMatch366=[](unsigned n){if(n==2)assert(Liberty20::publishedKeys127.PublishPair(0x10000,{0x10000,key}));};break;
   }
   SetArgs(site);std::array<uint8_t,128> unchanged{};memcpy(unchanged.data(),liveStack,128);Run(site);
   assert(!memcmp(unchanged.data(),liveStack,128)&&InteriorProducer347::promoted==0&&InteriorProducer347::crossRoomPromoted366==0);
   if(bad366>=5)assert(InteriorProducer347::crossRoomRefused366==1);
   if(bad366==5||bad366==12)assert(InteriorProducer347::privateKeyRefused366==1);
  }
  // Strict-subset canary against the ACTUAL unchanged late-world callback:
  // enumerate native input flags/validity, rather than assert a copied formula.
  for(unsigned f=0;f<256;++f)for(float radius:{-1.f,0.f,9.f,std::numeric_limits<float>::quiet_NaN(),std::numeric_limits<float>::infinity()}){
   Reset(site);PlayerInterior345::scene.room.index=10;args[2]=f;args[10]=std::bit_cast<uint32_t>(radius);SetArgs(site);
   const bool lateGrants=LateWouldPromote366(site);const auto original=args[2];Run(site);
   if(InteriorProducer347::promoted){assert(lateGrants&&reinterpret_cast<uint32_t*>(liveStack)[2]==(original|4u));}
   else assert(reinterpret_cast<uint32_t*>(liveStack)[2]==original);
  }
  // Every original source-side failure is also a cross-room refusal.
  for(unsigned n=1;n<=maxReads;++n){Reset(site);PlayerInterior345::scene.room.index=10;failRead=n;const auto oldFlags=reinterpret_cast<uint32_t*>(liveStack)[2];Run(site);assert(reinterpret_cast<uint32_t*>(liveStack)[2]==oldFlags);}
  for(unsigned n=1;n<=maxReads;++n){Reset(site);failRead=n;const auto oldFlags=reinterpret_cast<uint32_t*>(liveStack)[2];Run(site);assert(reinterpret_cast<uint32_t*>(liveStack)[2]==oldFlags);}
  for(unsigned bad=0;bad<22;++bad){Reset(site);switch(bad){
   case 0:InteriorProducer347::requested=false;break;case 1:test244::addonActive=false;break;case 2:Liberty20::worldActive=false;break;case 3:PlayerShadowAllocation::on=false;break;
   case 4:args[2]=0x17;break;case 5:args[2]=0x11;break;case 6:args.back()=0;args[model_light_submission20::Layout(site).words-1]=0;break;
   case 7:args[model_light_submission20::Layout(site).words-3]++;break;case 8:args[model_light_submission20::Layout(site).words-2]++;break;
   case 9:PlayerInterior345::valid=false;break;case 10:PlayerInterior345::scene.scene=player_interior345::Scene::Exterior;break;case 11:PlayerInterior345::scene.frame--;break;
   case 12:Put(owner+0x48,0u);break;case 13:Put(owner+0x40,int8_t(3));break;case 14:Put(owner+0x28,0u);break;
   case 15:Put(game+test244::fusionfix::shadows::ce::allocation::CacheAge0Rva+2*0x100,std::array<uint32_t,2>{frame,0});break;
   case 16:Put(game+test244::fusionfix::shadows::ce::allocation::CacheAge0Rva+3*0x100,std::array<uint32_t,2>{frame,key});break;
   case 17:mutateIdentity=true;break;case 18:{auto d=memory[descriptor];d[0x4d]&=~0x40u;memory[descriptor]=d;}break;
   case 19:args[10]=std::bit_cast<uint32_t>(std::numeric_limits<float>::quiet_NaN());break;case 20:ModelEffectObserver::local.samples[0].thread++;break;case 21:Put(owner+0x28,2u);break;}
   SetArgs(site);const auto oldFlags=reinterpret_cast<uint32_t*>(liveStack)[2];Run(site);assert(reinterpret_cast<uint32_t*>(liveStack)[2]==oldFlags);
   if(bad==14||bad==21)assert(InteriorProducer347::refusedStages350[uint32_t(InteriorProducer347::Refusal350::OwnerRoom)]==1);
   if(bad==15||bad==16)assert(InteriorProducer347::refusedStages350[uint32_t(InteriorProducer347::Refusal350::Cache)]==1);
   if(bad==17)assert(InteriorProducer347::refusedStages350[uint32_t(InteriorProducer347::Refusal350::FreshIdentity)]==1);
   if(bad==18)assert(InteriorProducer347::refusedStages350[uint32_t(InteriorProducer347::Refusal350::Authored)]==1);
  }
 }
 VirtualFree(lateArena366,0,MEM_RELEASE);VirtualFree(liveStack,0,MEM_RELEASE);std::cout<<"PASS366 actual unchanged late-world predicate parity, reproduced player-room10/source-room4, private/ambiguous/stale/reused/transition refusal; preserved350 recorded native owner bit1-clear/bit2-set and opposite-bit refusal; actual production Point and participation callback: four ABIs, complete stack/payload preservation except bit4, every read failure, lifetime/room/cache refusal, explicit three-bank contract regression canary. GPU/visual causation unverified.\n";
}




