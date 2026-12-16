// Execute the actual runtime body against bounded native-data fixtures. Owner
// authentication is a controllable service here; the real validator is unchanged.
#define NOMINMAX
#include <windows.h>
#include <array>
#include <atomic>
#include <chrono>
#include <cstring>
#include <cassert>
#include "core/standalone-game-abi.hpp"
#include "ModernCacheContinuity413.hpp"
#include "ModernNativeScheduling450.hpp"
#include "ModelLightRegistry20.hpp"
alignas(64) std::array<uint8_t,0x20000> memory{};
uintptr_t ff=reinterpret_cast<uintptr_t>(memory.data());
namespace fusion_cache413 {struct Bindings {uint32_t consumer{},priorities{},owners{},fades{},haveCut{},cutFrame{};};}
uint32_t fixtureFrame=2;
namespace CShadows {uint32_t* pFrameCounter=&fixtureFrame;}
namespace ModernAtlas397 {
 bool metadataAdmitted=true;uint64_t resourceEpoch=1;
 struct {uint32_t cache=0x9300;}bindings;
 struct {uint32_t cacheAddress=uint32_t(ff)+0x10000;}snapshot;
}
namespace Liberty20 {
 bool Copy(uintptr_t at,void* to,size_t size){
  if(at<ff||at-ff+size>memory.size())return false;
  std::memcpy(to,reinterpret_cast<void*>(at),size);return true;
 }
}
namespace ModelLightShadow20 {model_light20::Registry<> registry;}
namespace ModernOwners396 {DWORD ownerThread=GetCurrentThreadId();bool fresh=true;}
namespace ModelLightShadow20 {uintptr_t CurrentOwner396(uint32_t key,uint32_t){return registry.Contains(key)&&ModernOwners396::fresh?42u:0u;}}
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
int main(){
 using namespace ModernCache413;
 bindings={0,0x1000,0x9000,0x9100,0x9200,0x9204};prepared=true;
 auto& table=*reinterpret_cast<Priorities*>(ff+bindings.priorities);
 auto* owners=reinterpret_cast<uint32_t*>(ff+bindings.owners);auto* fades=reinterpret_cast<float*>(ff+bindings.fades);
 *reinterpret_cast<uint32_t*>(ff+ModernAtlas397::bindings.cache)=ModernAtlas397::snapshot.cacheAddress;
 assert(ModelLightShadow20::registry.Configure(0x700000));
 const traffic_signal::Identity id{1,2,3,4,5,6,7};std::array<uint8_t,0x6c> bytes{};
 auto* entry=ModelLightShadow20::registry.Observe(id,0,10,11,bytes,fixtureFrame);assert(entry&&ModelLightShadow20::registry.Publish(entry->key));
 const auto key=entry->key;const auto cell=(key*2654435761u)%1024;
 table.frame=1;table.waiting=11.4f;table.ids[cell]=key;table.values[cell]=6.24f;table.cache[cell]=2;table.staticGeometry[cell]=true;
 owners[2]=key;*reinterpret_cast<uint32_t*>(ModernAtlas397::snapshot.cacheAddress+2*0x100+0xe0)=key;
 fixtureBank[0].mCastShadows=int32_t(key);fixtureBank[0].mShadowCacheIndex=2;fixtureBank[0].mFlags=6;fixtureBank[0].mColor={1,2,3,4};fixtureBank[0].mIntensity=7;
 const auto original=fixtureBank;
 std::fill(fades,fades+16,.8f);Before();assert(pending&&policy.Find(key,2));table.frame=fixtureFrame;After();
 assert(fades[2]<.8f&&fades[3]==.8f);
 assert(std::memcmp(fixtureBank.data(),original.data(),sizeof(fixtureBank))==0);
 Before();assert(!pending);fades[2]=.75f;After();assert(fades[2]==.75f);
 // Invalidation between the snapshot and publication must prevent every write.
 ++fixtureFrame;Before();table.frame=fixtureFrame;assert(pending);ModernAtlas397::metadataAdmitted=false;After();assert(fades[2]==.75f);ModernAtlas397::metadataAdmitted=true;
 // Genuine native camera cuts and recovery remain authoritative. Re-entry
 // adopts an already visible map rather than introducing a new blackout.
 *reinterpret_cast<bool*>(ff+bindings.haveCut)=true;*reinterpret_cast<uint32_t*>(ff+bindings.cutFrame)=++fixtureFrame;
 Before();assert(!policy.Find(key,2));table.frame=fixtureFrame;
 ++fixtureFrame;Before();assert(!policy.Find(key,2));table.frame=fixtureFrame;
 ++fixtureFrame;fades[2]=0;Before();table.frame=fixtureFrame;After();assert(policy.Find(key,2)&&fades[2]==0);
 // A real cache contender or stale cache-owner tag gets native behavior.
 ++fixtureFrame;table.waiting=5;Before();table.frame=fixtureFrame;assert(!policy.Find(key,2));
 ++fixtureFrame;table.waiting=12;owners[2]=key+64;Before();table.frame=fixtureFrame;assert(!policy.Find(key,2));owners[2]=key;
 ++fixtureFrame;ModernOwners396::fresh=false;Before();table.frame=fixtureFrame;assert(!policy.Find(key,2));ModernOwners396::fresh=true;
 ++fixtureFrame;Before();table.frame=fixtureFrame;assert(pending);assert(policy.Find(key,2)&&policy.Find(key,2)->fade==0);
 // A foreign caller cannot cancel or publish the owner thread's pending state.
 const auto ownerThread=ModernOwners396::ownerThread;ModernOwners396::ownerThread=0;
 fades[2]=.7f;Before();After();assert(pending&&fades[2]==.7f);ModernOwners396::ownerThread=ownerThread;
 ModelLightShadow20::registry.Free(id.pool,id.owner);After();assert(fades[2]==.7f);
 // An ordinary engine-issued lamp now retains its valid static map through
 // live-slot releases. Recycled owners invalidate the pending publication.
 const uint32_t nativeKey=0x600001,nativeCell=(nativeKey*2654435761u)%1024;
 table.ids[cell]=0;table.ids[nativeCell]=nativeKey;table.values[nativeCell]=6;
 table.cache[nativeCell]=2;table.staticGeometry[nativeCell]=true;table.waiting=12;
 owners[2]=nativeKey;*reinterpret_cast<uint32_t*>(ModernAtlas397::snapshot.cacheAddress+2*0x100+0xe0)=nativeKey;
 fixtureBank[0].mCastShadows=nativeKey;policy.Clear();warm=true;fades[2]=.8f;++fixtureFrame;Before();table.frame=fixtureFrame;After();
 assert(policy.Find(nativeKey,2)&&fades[2]<.8f);
 // The queue has been freshly constructed, but native per-light cache
 // lookup has not run yet. A validated resident map must not restart arrival.
 fixtureBank[0].mShadowCacheIndex=-1;++fixtureFrame;Before();table.frame=fixtureFrame;
 assert(policy.Find(nativeKey,2));After();assert(fades[2]<.8f);
 // A completed-table index alone grants no ownership: both live native tags
 // and the fresh source proof remain required before every publication.
 ++fixtureFrame;owners[2]=nativeKey+1;Before();table.frame=fixtureFrame;
 assert(!policy.Find(nativeKey,2));owners[2]=nativeKey;
 ++fixtureFrame;Before();table.frame=fixtureFrame;fades[2]=.9f;++TrafficSignal::generation444;After();assert(fades[2]==.9f);
 ++fixtureFrame;TrafficSignal::nativeFresh444=false;Before();table.frame=fixtureFrame;assert(!policy.Find(nativeKey,2));
 modern_native450::requested=true;fades[2]=.65f;++fixtureFrame;Before();table.frame=fixtureFrame;After();assert(fades[2]==.65f);modern_native450::requested=false;

}

