#include "ModernLiveRank428.hpp"
namespace ModernLiveRank428 {
SafetyHookMid hook;bool prepared{};std::atomic<bool> enabled{false};
std::atomic<uint32_t> adjusted{},nativeAdjusted429{},refused{};
bool WriteStack(uintptr_t address,float value) noexcept {
 __try {*reinterpret_cast<float*>(address)=value;return true;}
 __except(GetExceptionCode()==EXCEPTION_ACCESS_VIOLATION||GetExceptionCode()==EXCEPTION_GUARD_PAGE?EXCEPTION_EXECUTE_HANDLER:EXCEPTION_CONTINUE_SEARCH){return false;}
}
// Native IDs are entity address plus an ordinal below64, as in upstream
// FindOwner. Its cached pointer is only a candidate: fresh pool generation
// and model identity are checked here and again immediately before the write.
uintptr_t BuildingOwner430(uint32_t key) noexcept {
 // Upstream's owner resolver covers objects/dummies, but its cached zero is
 // not authority for our native building lights. Derive at most one candidate
 // from each already-supported pool; MatchOwner supplies the fresh identity.
 constexpr uint32_t roots[]{0xebd0e8,0x1232c60},strides[]{0x70,0x320};
 uint32_t addresses[2]{};modern_rank428::Pool430 pools[2]{};
 for(unsigned i=0;i<2;++i){rage::VehiclePool h{};
  if(!Liberty20::Copy(game+roots[i],&addresses[i],4)||!addresses[i]||
     !Liberty20::Copy(addresses[i],&h,sizeof(h))||h.m_nStorageSize!=int32_t(strides[i])||h.m_nSize<=0)return 0;
  pools[i]={uint32_t(uintptr_t(h.m_aStorage)),uint32_t(h.m_nSize),strides[i]};
 }
 const auto candidate=modern_rank428::Owner430(key,pools[0],pools[1]);
 for(unsigned i=0;i<2;++i){uint32_t again{};if(!Liberty20::Copy(game+roots[i],&again,4)||again!=addresses[i])return 0;}
 return candidate;
}
uintptr_t NativeOwner429(uint32_t key,TrafficSignal::Match& proof) noexcept {
 if(ModernOwners396::KnownKey(key)||TrafficSignal::KeyIndex(key)!=UINT32_MAX)return 0;
 auto owner=ModernOwners396::ownerHook.ccall<uintptr_t>(key);
 if(!owner)owner=BuildingOwner430(key);
 return owner&&owner<=key&&key-owner<64&&TrafficSignal::MatchOwner(owner,proof)?owner:0;
}
bool Apply(SafetyHookContext& regs) noexcept {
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
 float rank{};if(!modern_rank428::LiveRank(table.values[at],returned,rank))return false;
 const auto lifetime=ModelLightShadow20::registry.BeginLifetime389();
 TrafficSignal::Match nativeProof{};
 const auto nativeOwner=privateModel?0:NativeOwner429(key,nativeProof);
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
