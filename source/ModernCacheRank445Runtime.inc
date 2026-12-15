// FusionFix integration, GPL-3.0; upstream credits are retained in ATTRIBUTION.md.
// Cache residency must not become 100 times weaker merely because its live
// overlay changed slots. Preserve upstream live ranking through a same-call
// certificate consumed at the separately authenticated live-list insertion.
namespace ModernCacheRank445 {
struct Witness {
 uintptr_t address{};uint32_t frame{},key{};float value{},original{},cached{};
 rage::CLightSource packet{};
};
thread_local Witness witness;
void Reset() noexcept {witness={};}
float Normalize(const rage::CLightSource* source,float returned) noexcept {
 if(!CShadows::pFrameCounter||GetCurrentThreadId()!=ModernOwners396::ownerThread||
    !ModernCache413::prepared||!ModernAtlas397::metadataAdmitted)return returned;
 const auto* bank=PlayerShadowAllocation::CurrentLights();const auto count=PlayerShadowAllocation::CurrentCount();
 const auto address=uintptr_t(source),base=uintptr_t(bank);
 if(!bank||count>640||address<base||uint64_t(address-base)>=uint64_t(count)*sizeof(*source)||(address-base)%sizeof(*source))return returned;
 const auto frame=*CShadows::pFrameCounter;
 rage::CLightSource light{};
 if(!Liberty20::Copy(address,&light,sizeof(light))||(light.mFlags&6u)!=6u)return returned;
 const auto key=uint32_t(light.mCastShadows);const int cache=light.mShadowCacheIndex;
 const auto& table=ModernCache413::Table();const int at=ModernCache413::Find(table,key);
 if(!key||cache<0||cache>=16||at<0||table.frame!=frame||table.cache[at]!=cache||
    !table.staticGeometry[at]||!table.dynamic[at])return returned;
 const float value=table.values[at];
 // Keep a retained live overlay from changing static-cache rank. A completed
 // live release can retain an independently protected, uncontested cache too;
 // its original raw rank is still restored for live-list insertion.
 if(!std::isfinite(value)||value<=0||!std::isfinite(returned)||returned<=0)return returned;
 const bool retained=std::bit_cast<uint32_t>(returned)==std::bit_cast<uint32_t>(value*.001f);
 const bool released=std::bit_cast<uint32_t>(returned)==std::bit_cast<uint32_t>(value)&&
  ModernCache413::policy.frame==frame&&ModernCache413::policy.Find(key,cache);
 if(!retained&&!released)return returned;
 const auto lifetime=ModelLightShadow20::registry.BeginLifetime389();
 ModernCache413::SourceProof444 proof{};rage::CLightSource again{};
 if(!lifetime.valid||!ModernCache413::CacheKey(cache,key)||!ModernCache413::CaptureOwner444(key,frame,proof)||
    !Liberty20::Copy(address,&again,sizeof(again))||std::memcmp(&again,&light,sizeof(light))||
    !ModernCache413::CurrentOwner444(proof,frame)||!ModelLightShadow20::registry.Current389(lifetime)||
    PlayerShadowAllocation::CurrentLights()!=bank||PlayerShadowAllocation::CurrentCount()!=count||
    *CShadows::pFrameCounter!=frame||!ModernCache413::CacheKey(cache,key))return returned;
 const float cached=value*.1f;
 witness={address,frame,key,value,returned,cached,light};
 return cached;
}
bool Live(uintptr_t address,uint32_t key,uint32_t frame,float value,float returned,
          const rage::CLightSource& packet,float& rank) noexcept {
 if(witness.address!=address||witness.key!=key||witness.frame!=frame||
    std::bit_cast<uint32_t>(witness.value)!=std::bit_cast<uint32_t>(value)||
    std::bit_cast<uint32_t>(witness.cached)!=std::bit_cast<uint32_t>(returned)||
    std::memcmp(&witness.packet,&packet,sizeof(packet)))return false;
 rank=witness.original;return true;
}
}
