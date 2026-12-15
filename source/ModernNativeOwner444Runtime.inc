// Shared fresh native owner proof for ranking and static-cache continuity.
#include "ModernLiveRank428.hpp"
namespace ModernNativeOwner444 {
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
uintptr_t Owner(uint32_t key,TrafficSignal::Match& proof) noexcept {
 if(ModernOwners396::KnownKey(key)||TrafficSignal::KeyIndex(key)!=UINT32_MAX)return 0;
 auto owner=ModernOwners396::ownerHook.ccall<uintptr_t>(key);
 if(!owner)owner=BuildingOwner430(key);
 return owner&&owner<=key&&key-owner<64&&TrafficSignal::MatchOwner(owner,proof)?owner:0;
}
}
