// Exercise the production live-only stack adapter and real registry/cache
// contracts. Native cache priorities, source bank and CPU registers stay intact.
#define NOMINMAX
#include <windows.h>
#include <array>
#include <atomic>
#include <bit>
#include <chrono>
#include <cstring>
#include <cassert>
#include <limits>
#include "core/standalone-game-abi.hpp"
#include "core/ShadowFloatingPointState.hpp"
#include "ModernCacheContinuity413.hpp"
#include "ModernLiveRank428.hpp"
#include "ModelLightRegistry20.hpp"
alignas(64) std::array<uint8_t,0x20000> memory{};
alignas(64) std::array<uint32_t,32> fixtureStack{};
std::array<rage::CLightSource,2> fixtureBank{};
uintptr_t ff=reinterpret_cast<uintptr_t>(memory.data()),game=ff+0x2000000;
std::array<rage::VehiclePool,2> fixturePools430{};
void(*readInterleave428)(uintptr_t,size_t){};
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
 for(unsigned i=0;i<2;++i)if(at==game+(i?0x1232c60:0xebd0e8)&&size==4){const auto p=uint32_t(uintptr_t(&fixturePools430[i]));std::memcpy(to,&p,4);return true;}
 const auto in=[&](uintptr_t base,size_t length){return at>=base&&at-base<=length&&size<=length-(at-base);};
 if(!in(uintptr_t(fixturePools430.data()),sizeof(fixturePools430))&&!in(ff,memory.size())&&!in(uintptr_t(fixtureStack.data()),sizeof(fixtureStack))&&!in(uintptr_t(fixtureBank.data()),sizeof(fixtureBank)))return false;
 std::memcpy(to,reinterpret_cast<void*>(at),size);if(readInterleave428)readInterleave428(at,size);return true;
}
}
namespace ModelLightShadow20 {model_light20::Registry<> registry;}
namespace TrafficSignal {
struct Match {traffic_signal::Identity identity{};uint32_t modelInfo{};};
bool nativeFresh429=true;
bool MatchOwner(uintptr_t owner,Match& m){m.identity={1,2,3,4,5,6,7};m.modelInfo=88;return nativeFresh429&&owner==0x910000;}
uint32_t KeyIndex(uint32_t){return UINT32_MAX;}
}
namespace ModernOwners396 {
DWORD ownerThread=GetCurrentThreadId();bool fresh=true;
bool KnownKey(uint32_t key){return ModelLightShadow20::registry.Contains(key);}
bool directOwner430=true;
struct OwnerHook {template<class T>T ccall(uint32_t key){return T(directOwner430&&key==0x910001?0x910000:0);}}ownerHook;
}
namespace ModelLightShadow20 {
uintptr_t CurrentOwner396(uint32_t key,uint32_t){const auto* e=registry.Lookup(key);return e&&e->active&&ModernOwners396::fresh?42u:0u;}
}
namespace PlayerShadowAllocation {const rage::CLightSource* CurrentLights(){return fixtureBank.data();}uint32_t CurrentCount(){return uint32_t(fixtureBank.size());}}
#include "ModernNativeOwner444Runtime.inc"
#include "modern-cache413-runtime-extracted.inc"
#include "ModernCacheRank445Runtime.inc"
struct SafetyHookMid {};
struct SafetyHookContext {uint32_t esp{},edi{},esi{},edx{},eax{};};
namespace ModelEffectObserver {struct LastErrorScope {~LastErrorScope(){}};}
#include "modern-rank428-extracted.inc"
int main(){
 addonActive=true;bool extra=true;bExtraNightShadows.value=&extra;
 ModernCache413::bindings={0,0x1000,0x9000,0x9100,0x9200,0x9204};ModernCache413::prepared=true;ModernCache413::resourceEpoch=1;
 auto& table=*reinterpret_cast<ModernCache413::Priorities*>(ff+0x1000);
 *reinterpret_cast<uint32_t*>(ff+0x9300)=ModernAtlas397::snapshot.cacheAddress;
 assert(ModelLightShadow20::registry.Configure(0x700000));
 const traffic_signal::Identity id{1,2,3,4,5,6,7};std::array<uint8_t,0x6c> bytes{};
 auto* entry=ModelLightShadow20::registry.Observe(id,0,10,11,bytes,fixtureFrame);assert(entry&&ModelLightShadow20::registry.Publish(entry->key));
 const auto key=entry->key;const auto cell=(key*2654435761u)%1024;
 table.frame=fixtureFrame;table.waiting=27.2f;table.ids[cell]=key;table.values[cell]=11.62083435f;table.cache[cell]=2;table.staticGeometry[cell]=table.dynamic[cell]=true;
 *reinterpret_cast<uint32_t*>(ff+0x9000+2*4)=key;*reinterpret_cast<uint32_t*>(ModernAtlas397::snapshot.cacheAddress+2*0x100+0xe0)=key;
 fixtureBank[0].mCastShadows=int32_t(key);fixtureBank[0].mShadowCacheIndex=2;fixtureBank[0].mFlags=6;
 fixtureStack[0x14/4]=0;fixtureStack[0x18/4]=0;
 SafetyHookContext context{uint32_t(uintptr_t(fixtureStack.data())),uint32_t(uintptr_t(fixtureBank.data())),0,0,0x12345678};
 ModernLiveRank428::enabled=true;
 const auto invoke=[&](float returned,bool changes){
  fixtureStack[8]=std::bit_cast<uint32_t>(returned);const auto oldStack=fixtureStack;const auto oldContext=context;const auto oldMemory=memory;const auto oldBank=fixtureBank;
  const bool result=ModernLiveRank428::Apply(context);assert(result==changes);
  auto expected=oldStack;if(changes)expected[8]=std::bit_cast<uint32_t>(table.values[cell]);
  assert(fixtureStack==expected&&!std::memcmp(&context,&oldContext,sizeof(context))&&memory==oldMemory&&!std::memcmp(fixtureBank.data(),oldBank.data(),sizeof(oldBank)));
 };
 // Recorded scenery11.62 must not repeatedly pre-empt an uncached headlight
 // with a better live priority just because the scenery has a static cache.
 invoke(table.values[cell]*.1f,true);
 invoke(table.values[cell]*.001f,false); // retained live incumbent
 invoke(table.values[cell],false); // completed release or prepared cut
 invoke(0,false);invoke(std::numeric_limits<float>::quiet_NaN(),false);
 ++context.esi;invoke(table.values[cell]*.1f,false);--context.esi;
 ++context.edx;invoke(table.values[cell]*.1f,false);--context.edx;
 ++table.frame;invoke(table.values[cell]*.1f,false);--table.frame;
 ModernOwners396::fresh=false;invoke(table.values[cell]*.1f,false);ModernOwners396::fresh=true;
 ModernOwners396::ownerThread++;invoke(table.values[cell]*.1f,false);ModernOwners396::ownerThread--;
 ++ModernAtlas397::resourceEpoch;invoke(table.values[cell]*.1f,false);--ModernAtlas397::resourceEpoch;
 fixtureBank[0].mFlags=4;invoke(table.values[cell]*.1f,false);fixtureBank[0].mFlags=6;
 fixtureBank[0].mCastShadows=123;invoke(table.values[cell]*.1f,false);fixtureBank[0].mCastShadows=int32_t(key);
 *reinterpret_cast<uint32_t*>(ff+0x9000+2*4)=123;invoke(table.values[cell]*.1f,false);*reinterpret_cast<uint32_t*>(ff+0x9000+2*4)=key;
 extra=false;invoke(table.values[cell]*.1f,false);extra=true;
 // Native cached lights use fresh entity/generation proof, never an
 // unvalidated native owner-cache pointer or an arbitrary unknown key.
 const uint32_t nk=0x910001,nc=(nk*2654435761u)%1024;
 table.ids[nc]=nk;table.values[nc]=table.values[cell];table.cache[nc]=2;table.staticGeometry[nc]=table.dynamic[nc]=true;
 fixtureBank[0].mCastShadows=nk;*reinterpret_cast<uint32_t*>(ff+0x9000+2*4)=nk;*reinterpret_cast<uint32_t*>(ModernAtlas397::snapshot.cacheAddress+2*0x100+0xe0)=nk;
 invoke(table.values[nc]*.1f,true);assert(ModernLiveRank428::nativeAdjusted429==1);
 fixturePools430[0].m_aStorage=reinterpret_cast<decltype(fixturePools430[0].m_aStorage)>(0x910000);fixturePools430[0].m_nSize=4;fixturePools430[0].m_nStorageSize=0x70;
 fixturePools430[1].m_aStorage=reinterpret_cast<decltype(fixturePools430[1].m_aStorage)>(0xa10000);fixturePools430[1].m_nSize=4;fixturePools430[1].m_nStorageSize=0x320;
 ModernOwners396::directOwner430=false;invoke(table.values[nc]*.1f,true);assert(ModernLiveRank428::nativeAdjusted429==2);
 --fixturePools430[0].m_nStorageSize;invoke(table.values[nc]*.1f,false);++fixturePools430[0].m_nStorageSize;
 ModernOwners396::directOwner430=true;
 TrafficSignal::nativeFresh429=false;invoke(table.values[nc]*.1f,false);TrafficSignal::nativeFresh429=true;
 fixtureBank[0].mCastShadows=key;*reinterpret_cast<uint32_t*>(ff+0x9000+2*4)=key;*reinterpret_cast<uint32_t*>(ModernAtlas397::snapshot.cacheAddress+2*0x100+0xe0)=key;

 // Cache ranking is independent of the retained live overlay. The exact
 // native live multiplier is restored only for the same authenticated call.
 ModernCacheRank445::Reset();
 const float raw=table.values[cell],originalRank=raw*.001f;
 const float cacheRank=ModernCacheRank445::Normalize(&fixtureBank[0],originalRank);
 assert(cacheRank==raw*.1f);
 float liveRank{};
 assert(ModernCacheRank445::Live(uintptr_t(fixtureBank.data()),key,fixtureFrame,raw,cacheRank,fixtureBank[0],liveRank)&&liveRank==originalRank);
 fixtureStack[8]=std::bit_cast<uint32_t>(cacheRank);
 assert(ModernLiveRank428::Apply(context)&&fixtureStack[8]==std::bit_cast<uint32_t>(originalRank));
 auto packet=fixtureBank[0];++packet.mRadius;
 assert(!ModernCacheRank445::Live(uintptr_t(fixtureBank.data()),key,fixtureFrame,raw,cacheRank,packet,liveRank));
 assert(!ModernCacheRank445::Live(uintptr_t(fixtureBank.data()),key,fixtureFrame+1,raw,cacheRank,fixtureBank[0],liveRank));
 assert(ModernCacheRank445::Normalize(&fixtureBank[0],raw)==raw);
 // Completed live release must not evict an uncontested retained static map.
 ModernCache413::policy.Begin(fixtureFrame);
 assert(ModernCache413::policy.Admit(2,key,raw,raw+1.f,1.f,0.f));
 assert(ModernCacheRank445::Normalize(&fixtureBank[0],raw)==cacheRank);
 fixtureStack[8]=std::bit_cast<uint32_t>(cacheRank);
 assert(ModernLiveRank428::Apply(context)&&fixtureStack[8]==std::bit_cast<uint32_t>(raw));
 ModernCache413::policy.Begin(fixtureFrame);
 assert(ModernCacheRank445::Normalize(&fixtureBank[0],raw)==raw);
 ModernCacheRank445::Reset();
 assert(!ModernCacheRank445::Live(uintptr_t(fixtureBank.data()),key,fixtureFrame,raw,cacheRank,fixtureBank[0],liveRank));
 ModernOwners396::fresh=false;
 assert(ModernCacheRank445::Normalize(&fixtureBank[0],originalRank)==originalRank);ModernOwners396::fresh=true;
 // Retire between certification and the final stack read: no stale write.
 static unsigned stackReads=0;
 readInterleave428=+[](uintptr_t at,size_t){if(at==uintptr_t(fixtureStack.data())+0x20&&++stackReads==2)ModelLightShadow20::registry.Free(2,1);};
 invoke(table.values[cell]*.1f,false);readInterleave428=nullptr;
}
