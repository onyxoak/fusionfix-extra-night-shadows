#define NOMINMAX
#include <windows.h>
#include <array>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstring>
#include <cassert>
#include <cstdio>
#include <thread>
#include "ModernFadeMailbox420.hpp"
#include "core/standalone-game-abi.hpp"
#include "core/ModernMapProjection398.hpp"
#include "ModernCacheContinuity413.hpp"
#include "ModernNativeScheduling450.hpp"
#include "core/ShadowFloatingPointState.hpp"
#include "ModelLightRegistry20.hpp"
alignas(64) std::array<uint8_t,0x20000> memory{};
alignas(64) std::array<uint8_t,0xe00000> gameMemory{};
uintptr_t ff=reinterpret_cast<uintptr_t>(memory.data()),game=reinterpret_cast<uintptr_t>(gameMemory.data());
namespace fusion_cache413 {struct Bindings {uint32_t consumer{},priorities{},owners{},fades{},haveCut{},cutFrame{};};}
namespace fusion_live419 {struct Bindings {uint32_t slotFades{},bankBinding{},copiesBinding{};};}
uint32_t fixtureFrame=2;
namespace CShadows {uint32_t* pFrameCounter=&fixtureFrame;}
namespace ModernAtlas397 {
 bool metadataAdmitted=true;uint64_t resourceEpoch=1;
 struct {uint32_t cache=0x9300;}bindings;
 struct {uint32_t cacheAddress=uint32_t(ff)+0x10000;}snapshot;
}
namespace Liberty20 {
 bool Copy(uintptr_t at,void* to,size_t size){
  if(!((at>=ff&&at-ff+size<=memory.size())||(at>=game&&at-game+size<=gameMemory.size())))return false;
  std::memcpy(to,reinterpret_cast<void*>(at),size);return true;
 }
}
namespace ModelLightShadow20 {model_light20::Registry<> registry;}
bool mutateGeometry{},changeFrameAtDevice{},failUpload{};
uintptr_t copiedRow{};
namespace ModernOwners396 {DWORD ownerThread=GetCurrentThreadId();bool fresh=true;}
namespace ModelLightShadow20 {
 uintptr_t CurrentOwner396(uint32_t key,uint32_t){
  const auto* entry=registry.Lookup(key);
  return entry&&entry->active&&ModernOwners396::fresh?42u:0u;
 }
}
std::array<rage::CLightSource,2> fixtureBank{};
namespace PlayerShadowAllocation {const rage::CLightSource* CurrentLights(){return fixtureBank.data();}uint32_t CurrentCount(){return uint32_t(fixtureBank.size());}}
namespace TrafficSignal {
 struct Match {traffic_signal::Identity identity{};uint32_t modelInfo{};};
 inline bool nativeFresh444=true;inline uint32_t generation444=7;
 bool MatchOwner(uintptr_t owner,Match& match){if(!nativeFresh444||owner!=0x600000)return false;match={{1,2,3,0x600000,5,generation444,8},11};return true;}
}
namespace ModernNativeOwner444 {
 uintptr_t Owner(uint32_t key,TrafficSignal::Match& match){return key==0x600001&&TrafficSignal::MatchOwner(0x600000,match)?0x600000:0;}
}
#include "modern-cache413-runtime-extracted.inc"
struct SafetyHookContext {std::array<uint8_t,0xa0> saved{};uint32_t esp{};};
struct FixtureDevice {
 std::array<float,4> constant{};unsigned uploads{};
 HRESULT SetPixelShaderConstantF(unsigned index,const float* data,unsigned count){
  assert(index==205&&count==1);++uploads;if(failUpload)return E_FAIL;
  std::copy_n(data,4,constant.begin());return S_OK;
 }
} fixtureDevice;
namespace VehicleBoxes216 {
 std::atomic<bool> active{true};
 std::atomic<uint64_t> atlasResourceEpoch317{1};
 FixtureDevice* Device(){if(changeFrameAtDevice)++fixtureFrame;if(mutateGeometry)*reinterpret_cast<float*>(copiedRow+0x40)=2.f;return &fixtureDevice;}
}
namespace ProxyShadows278 {std::atomic<bool> active{true};}
namespace ModelEffectObserver {struct LastErrorScope {~LastErrorScope(){}};}
// The real floating-state scope is provided by the production headers above.
unsigned originalCalls{};float nativeFade=.8f,nativeProjection{};
SafetyHookContext* expectedContext{};
struct SafetyHookInline {
 template<class Result> void ccall(SafetyHookContext* context){
  static_assert(std::is_void_v<Result>);assert(context==expectedContext);
  ++originalCalls;fixtureDevice.constant={nativeFade,nativeProjection,0.f,0.f};
 }
};
#include "modern-live419-runtime-extracted.inc"
int main(){
 addonActive=true;
 bool extra=true;bExtraNightShadows.value=&extra;
 auto& table=*reinterpret_cast<ModernCache413::Priorities*>(ff+0x1000);
 ModernCache413::bindings={0,0x1000,0x9000,0x9100,0x9200,0x9204};ModernCache413::prepared=true;
 *reinterpret_cast<uint32_t*>(ff+ModernAtlas397::bindings.cache)=ModernAtlas397::snapshot.cacheAddress;
 assert(ModelLightShadow20::registry.Configure(0x700000));
 const traffic_signal::Identity id{1,2,3,4,5,6,7};std::array<uint8_t,0x6c> bytes{};
 auto* registered=ModelLightShadow20::registry.Observe(id,0,10,11,bytes,fixtureFrame);assert(registered&&ModelLightShadow20::registry.Publish(registered->key));
 const auto key=registered->key;const auto cell=(key*2654435761u)%1024;
 table.frame=1;table.waiting=12;table.ids[cell]=key;table.values[cell]=6;table.cache[cell]=2;table.staticGeometry[cell]=table.dynamic[cell]=true;
 *reinterpret_cast<uint32_t*>(ff+0x9000+2*4)=key;*reinterpret_cast<uint32_t*>(ModernAtlas397::snapshot.cacheAddress+2*0x100+0xe0)=key;
 fixtureBank[0].mCastShadows=int32_t(key);fixtureBank[0].mShadowCacheIndex=2;fixtureBank[0].mFlags=6;
 ModernCache413::Before();table.frame=fixtureFrame;ModernCache413::After();assert(ModernCache413::policy.Find(key,2));
 ModernLiveFade419::bindings={0x9400,0x9500,0x9504};ModernLiveFade419::enabled=true;
 *reinterpret_cast<uint32_t*>(ff+0x9500)=uint32_t(game)+vehicle_map317::ReadBankRva;
 *reinterpret_cast<uint32_t*>(ff+0x9504)=uint32_t(game)+vehicle_map317::DeferredRowsRva;
 copiedRow=game+vehicle_map317::DeferredRowsRva+3*vehicle_map317::MapStride;
 const auto word=[&](size_t offset,uint32_t value){std::memcpy(reinterpret_cast<void*>(copiedRow+offset),&value,4);};
 word(0xc,std::bit_cast<uint32_t>(1.f));word(0x14,std::bit_cast<uint32_t>(20.f));word(0xe0,std::bit_cast<uint32_t>(20.f));
 word(0xf0,2);word(0xf8,key);word(0xfc,4);*reinterpret_cast<uint8_t*>(copiedRow+0xed)=1;
 for(unsigned i=0;i<4;++i){word(0x40+i*20,std::bit_cast<uint32_t>(1.f));word(0x80+i*20,std::bit_cast<uint32_t>(1.f));}
 SafetyHookContext context;context.esp=uint32_t(game)+0x1000;expectedContext=&context;
 *reinterpret_cast<int*>(game+0x1004)=3;
 const auto invoke=[&](bool changes,float target,bool publish=true){
  if(publish)ModernLiveFade419::Publish420();
  *reinterpret_cast<float*>(ff+0x9400+3*4)=nativeFade;
  const auto old=context;const auto uploads=fixtureDevice.uploads;const auto calls=originalCalls;
  ModernLiveFade419::Consume(context);
  if(originalCalls!=calls+1||fixtureDevice.uploads!=uploads+unsigned(changes))std::fprintf(stderr,"invoke %u: expected upload %u got %u, applied %u foreign %u\n",originalCalls,unsigned(changes),fixtureDevice.uploads-uploads,unsigned(ModernLiveFade419::applied.load()),unsigned(ModernLiveFade419::foreign.load()));
  assert(originalCalls==calls+1&&fixtureDevice.uploads==uploads+unsigned(changes));
  assert(fixtureDevice.constant[0]==target&&fixtureDevice.constant[1]==nativeProjection&&fixtureDevice.constant[2]==0&&fixtureDevice.constant[3]==0);
  assert(!std::memcmp(&context,&old,sizeof(context)));
 };
 // Native release state/rank/fades remain unchanged: only the draw-local
 // constant changes while a freshly validated static base is still resident.
 *reinterpret_cast<float*>(ff+0x9400+3*4)=nativeFade;
 const auto nativeMemory=memory;
 invoke(true,0);assert(memory==nativeMemory);
 modern_native450::requested=true;invoke(false,nativeFade);modern_native450::requested=false;
 nativeFade=1;invoke(true,0);assert(*reinterpret_cast<float*>(ff+0x9400+3*4)==1);
 nativeFade=0;invoke(false,0);nativeFade=.8f;
 table.values[cell]=70;table.waiting=90;invoke(true,.5f);table.values[cell]=6;table.waiting=12;
 table.waiting=5;invoke(false,.8f);table.waiting=12;
 ++ModernAtlas397::resourceEpoch;invoke(false,.8f);--ModernAtlas397::resourceEpoch;
 ++ModernCache413::policy.frame;invoke(false,.8f);--ModernCache413::policy.frame;
 extra=false;invoke(false,.8f);extra=true;
 ProxyShadows278::active=false;invoke(false,.8f);ProxyShadows278::active=true;
 // The draw thread deliberately differs from the owner. It consumes only the
 // synchronized certificate, never the owner's mutable table/policy/registry.
 ModernLiveFade419::Publish420();
 std::thread renderer([&]{invoke(true,0,false);});renderer.join();
 const auto thread=ModernOwners396::ownerThread;ModernOwners396::ownerThread=0;invoke(true,0,false);ModernOwners396::ownerThread=thread;
 ModernOwners396::fresh=false;invoke(false,.8f);ModernOwners396::fresh=true;
 word(0xf8,key+64);invoke(false,.8f);word(0xf8,key);
 word(0,2);nativeProjection=1;invoke(false,.8f);nativeProjection=0;word(0,0);
 *reinterpret_cast<uint32_t*>(game+vehicle_map317::ReadBankRva)=2;invoke(false,.8f);*reinterpret_cast<uint32_t*>(game+vehicle_map317::ReadBankRva)=0;
 *reinterpret_cast<bool*>(ff+0x9200)=true;*reinterpret_cast<uint32_t*>(ff+0x9204)=fixtureFrame;invoke(false,.8f);*reinterpret_cast<bool*>(ff+0x9200)=false;
 mutateGeometry=true;invoke(false,.8f);mutateGeometry=false;word(0x40,std::bit_cast<uint32_t>(1.f));
 changeFrameAtDevice=true;invoke(false,.8f);changeFrameAtDevice=false;--fixtureFrame;
 failUpload=true;invoke(true,.8f);failUpload=false;
 ModernLiveFade419::Publish420();
 ++fixtureFrame;invoke(false,.8f,false);--fixtureFrame;
 ++VehicleBoxes216::atlasResourceEpoch317;invoke(false,.8f,false);--VehicleBoxes216::atlasResourceEpoch317;
 registered->active=false;invoke(false,.8f,false);registered->active=true;
 ModelLightShadow20::registry.Free(id.pool,id.owner);invoke(false,.8f,false);

 // The same cache/live handoff supports native lamps without accepting a
 // stale native owner certificate on the consuming render thread.
 const uint32_t nativeKey=0x600001,nativeCell=(nativeKey*2654435761u)%1024;
 table.ids[cell]=0;table.ids[nativeCell]=nativeKey;table.values[nativeCell]=6;
 table.cache[nativeCell]=2;table.staticGeometry[nativeCell]=table.dynamic[nativeCell]=true;
 *reinterpret_cast<uint32_t*>(ff+0x9000+2*4)=nativeKey;*reinterpret_cast<uint32_t*>(ModernAtlas397::snapshot.cacheAddress+2*0x100+0xe0)=nativeKey;
 fixtureBank[0].mCastShadows=nativeKey;word(0xf8,nativeKey);
 ModernCache413::policy.Clear();ModernCache413::warm=true;++fixtureFrame;table.frame=fixtureFrame-1;
 *reinterpret_cast<float*>(ff+0x9100+2*4)=0;ModernCache413::Before();table.frame=fixtureFrame;ModernCache413::After();
 invoke(true,0);ModernLiveFade419::Publish420();
 ++TrafficSignal::generation444;invoke(false,.8f,false);--TrafficSignal::generation444;
 std::thread nativeRenderer([&]{invoke(true,0,false);});nativeRenderer.join();
 TrafficSignal::nativeFresh444=false;invoke(false,.8f,false);TrafficSignal::nativeFresh444=true;
 // Exercise the actual handoff under concurrent reader/writer contention.
 struct Packet {uint32_t generation{};std::array<uint32_t,256> cells{};};
 modern_fade420::Mailbox<Packet> handoff;std::atomic<bool> done{false};std::atomic<unsigned> reads{};
 std::thread writer([&]{for(uint32_t n=1;n<=20000;++n){Packet p{};p.generation=n;p.cells.fill(n);(void)handoff.Publish(p);}done=true;});
 do {Packet p{};if(handoff.Read(p)){for(auto cellValue:p.cells)assert(cellValue==p.generation);++reads;}}while(!done);
 writer.join();assert(reads>0);
}
