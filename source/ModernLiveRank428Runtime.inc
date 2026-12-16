#include "ModernLiveRank428.hpp"
namespace ModernLiveRank428 {
SafetyHookMid hook;bool prepared{};std::atomic<bool> enabled{false};
std::atomic<uint32_t> adjusted{},nativeAdjusted429{},refused{};
bool WriteStack(uintptr_t address,float value) noexcept {
 __try {*reinterpret_cast<float*>(address)=value;return true;}
 __except(GetExceptionCode()==EXCEPTION_ACCESS_VIOLATION||GetExceptionCode()==EXCEPTION_GUARD_PAGE?EXCEPTION_EXECUTE_HANDLER:EXCEPTION_CONTINUE_SEARCH){return false;}
}
bool Apply(SafetyHookContext& regs) noexcept {
 if(modern_native450::Enabled())return false;
 if(!enabled.load(std::memory_order_acquire)||!addonActive.load(std::memory_order_acquire)||
    !bExtraNightShadows||!CShadows::pFrameCounter||GetCurrentThreadId()!=ModernOwners396::ownerThread||
    !ModernCache413::prepared||!ModernAtlas397::metadataAdmitted||
    ModernCache413::resourceEpoch!=ModernAtlas397::resourceEpoch)return false;
 const uint32_t frame=*CShadows::pFrameCounter;
 const auto* bank=PlayerShadowAllocation::CurrentLights();const auto count=PlayerShadowAllocation::CurrentCount();
 if(!bank||count>640||regs.esp<0x10000||regs.esp>UINT32_MAX-0x24||regs.edi!=uintptr_t(bank))return false;
 uint32_t index{},offset{};float returned{};
 if(!Liberty20::Copy(uintptr_t(regs.esp)+0x14,&index,4)||index>=count||index!=regs.edx||
    !Liberty20::Copy(uintptr_t(regs.esp)+0x18,&offset,4)||offset!=index*sizeof(*bank)||offset!=regs.esi||
    !Liberty20::Copy(uintptr_t(regs.esp)+0x20,&returned,4))return false;
 rage::CLightSource light{};
 if(!Liberty20::Copy(uintptr_t(bank)+offset,&light,sizeof(light))||(light.mFlags&6u)!=6u)return false;
 const uint32_t key=uint32_t(light.mCastShadows);const int cache=light.mShadowCacheIndex;
 if(!key||cache<0||cache>=16)return false;
 const bool privateModel=ModelLightShadow20::registry.Contains(key);
 const auto& table=ModernCache413::Table();const int at=ModernCache413::Find(table,key);
 if(table.frame!=frame||at<0||table.cache[at]!=cache||!table.dynamic[at]||!table.staticGeometry[at])return false;
 float rank{};
 if(!ModernCacheRank445::Live(uintptr_t(bank)+offset,key,frame,table.values[at],returned,light,rank)&&
    !modern_rank428::LiveRank(table.values[at],returned,rank))return false;
 const auto lifetime=ModelLightShadow20::registry.BeginLifetime389();
 TrafficSignal::Match nativeProof{};
 const auto nativeOwner=privateModel?0:ModernNativeOwner444::Owner(key,nativeProof);
 if(!ModernCache413::CacheKey(cache,key)||
    (privateModel?(!lifetime.valid||!ModelLightShadow20::CurrentOwner396(key,frame)):!nativeOwner))return false;
 rage::CLightSource again{};float rankAgain{};
 if(!Liberty20::Copy(uintptr_t(bank)+offset,&again,sizeof(again))||std::memcmp(&again,&light,sizeof(light))||
    !Liberty20::Copy(uintptr_t(regs.esp)+0x20,&rankAgain,4)||std::bit_cast<uint32_t>(rankAgain)!=std::bit_cast<uint32_t>(returned)||
    PlayerShadowAllocation::CurrentLights()!=bank||PlayerShadowAllocation::CurrentCount()!=count||*CShadows::pFrameCounter!=frame||
    (privateModel&&!ModelLightShadow20::registry.Current389(lifetime))||!ModernCache413::CacheKey(cache,key))return false;
 if(!privateModel){TrafficSignal::Match fresh{};
  if(!TrafficSignal::MatchOwner(nativeOwner,fresh)||fresh.identity!=nativeProof.identity||fresh.modelInfo!=nativeProof.modelInfo)return false;
 }
 // Cache priority was already stored at527CF6. This native stack local is
 // consumed only by the subsequent live-list insertion, beginning527D5C.
 // Preserve native cache ownership, priority inputs, fades and all registers.
 if(!WriteStack(uintptr_t(regs.esp)+0x20,rank)){++refused;return false;}
 ++adjusted;if(!privateModel)++nativeAdjusted429;return true;
}
void Collect(SafetyHookContext& regs) noexcept {
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;(void)Apply(regs);
}
void PrepareHooks(){
 static_assert(offsetof(SafetyHookContext,esp)==0xa0);
 using namespace fusionfix::shadows::ce;
 Require(!prepared&&!hook&&!PlayerShadowAllocation::collectHook&&ModernCache413::prepared&&ModernPriority411::hook,
         "modern_rank428_preparation_order");
 constexpr uint32_t at=allocation::CollectRva;constexpr size_t length=31;
 const auto live=ReadMemory(game+at,length);
 Require(original&&at+length<=original->bytes.size()&&!std::memcmp(live.data(),original->bytes.data()+at,length),
         "modern_rank428_live_selection_body_changed");
 constexpr uint8_t entry[]{0x8b,0x7c,0x24,0x1c,0x89,0x54,0x24,0x24};
 Require(!std::memcmp(live.data(),entry,sizeof(entry)),"modern_rank428_live_selection_entry_changed");
 Prepare(hook,game+at,Collect);
 const auto stolen=hook.original_bytes();
 Require(stolen.size()==sizeof(entry)&&!std::memcmp(stolen.data(),entry,sizeof(entry)),"modern_rank428_stolen_span_changed");
 prepared=true;
}
bool Enable(){
 if(!prepared||!hook||!ModernPriority411::enabled.load(std::memory_order_acquire)||!hook.enable())return false;
 enabled.store(true,std::memory_order_release);return true;
}
void Close() noexcept {enabled=false;if(hook)(void)hook.disable();}
}
