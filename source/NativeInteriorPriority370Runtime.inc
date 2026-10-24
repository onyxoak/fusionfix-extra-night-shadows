// Selection-only native interior priority. No hooks, writes to source packets,
// map permissions, radius changes, constructor observers or allocation added.
namespace NativeInteriorPriority370 {
bool requested=false,prepared=false;
uint32_t privateBegin{},privateEnd{};
std::atomic<uint32_t> captures{},protectedCandidates{},revoked{};
thread_local player_interior345::Witness scene;
bool Copy(uintptr_t address,void* out,size_t n) noexcept {return Liberty20::CopyLocal(address,out,n);}
bool Key(uint32_t key) noexcept {
 return key&&key!=UINT32_MAX&&privateBegin&&privateEnd>privateBegin&&
  !(key>=privateBegin&&key<privateEnd)&&!NativeProjection66::OwnKey(key)&&
  !TailLight20::Contains(key)&&!Liberty20::publishedKeys127.Contains(
   uint32_t(reinterpret_cast<uintptr_t>(Liberty20::keyStorage)),key);
}
bool Revoke(native_interior370::Scope& s) noexcept {if(s.valid){s.valid=false;++revoked;}return false;}
bool IdentityCurrent(uint32_t global,uint32_t owner,const player_interior345::Identity& id) noexcept {
 uint32_t root{};player_interior345::Header h{};uint8_t age{};
 return Copy(global,&root,4)&&root==id.root&&Copy(root,&h,sizeof(h))&&
  h.storage==id.header.storage&&h.flags==id.header.flags&&h.size==id.header.size&&h.stride==id.header.stride&&
  h.size>0&&id.slot<uint32_t(h.size)&&uint64_t(h.storage)+uint64_t(id.slot)*uint32_t(h.stride)==owner&&
  Copy(h.flags+id.slot,&age,1)&&age==id.generation&&!(age&0x80u);
}
bool Context(native_interior370::Scope& s) noexcept {
 using namespace PlayerShadowAllocation;
 if(!prepared||!requested||!addonActive.load(std::memory_order_acquire)||!Enabled()||state.depth!=1||
    unsupportedThread.load(std::memory_order_relaxed)||state.occupiedCar||!state.pass.Active()||
    !CShadows::pFrameCounter||!native_interior370::Context(s,*CShadows::pFrameCounter,GetCurrentThreadId(),
      uint32_t(reinterpret_cast<uintptr_t>(CurrentLights())),CurrentCount())||
    ownerThread.load(std::memory_order_relaxed)!=s.thread)return Revoke(s);
 // Revalidate the captured scene's identities/room without recapturing345 or
 // querying page permissions for every insertion comparison.
 player_interior345::Player p{};player_interior345::Room room{};uint32_t type{};uint16_t pedModel{},interiorModel{};

 const auto read=[](uint64_t at,void* out,size_t n)noexcept{return player_interior345::Range(at,n)&&Copy(uintptr_t(at),out,n);};
 if(!player_interior345::PlayerNow(read,PlayerInterior345::inputs,p)||p!=scene.player||
    !Copy(uintptr_t(p.ped)+0xb0,&room,sizeof(room))||room!=scene.room||
    !IdentityCurrent(PlayerInterior345::inputs.pedPool,p.ped,scene.ped)||
    !IdentityCurrent(PlayerInterior345::inputs.interiorPool,room.object,scene.interior)||
    !Copy(uintptr_t(p.ped)+0x28,&type,4)||((type>>6)&15u)!=3u||
    !Copy(uintptr_t(p.ped)+0x2e,&pedModel,2)||pedModel!=scene.pedModel||
    !Copy(uintptr_t(room.object)+0x2e,&interiorModel,2)||interiorModel!=scene.interiorModel)
    return Revoke(s);
 return true;
}
bool Cache(native_interior370::Cache& out) noexcept {
 for(unsigned i=0;i<8;++i)if(!Copy(game+PlayerShadowAllocation::allocation::CacheAge0Rva+i*0x100,out[i].data(),8))return false;
 return true;
}
bool CurrentKey(const native_interior370::Packet& p,const native_interior370::Cache& cache) noexcept {
 if(p[25]>=8||cache[p[25]][1]!=p[24])return false;
 unsigned matches=0;for(const auto& row:cache)matches+=row[1]==p[24];return matches==1;
}
bool Capture(native_interior370::Scope& s) noexcept {
 using namespace PlayerShadowAllocation;s={};scene={};
 if(!requested||!prepared||!PlayerInterior345::prepared||!Enabled()||state.depth!=1||state.occupiedCar||
    unsupportedThread.load(std::memory_order_relaxed)||!state.pass.Active()||
    ownerThread.load(std::memory_order_relaxed)!=GetCurrentThreadId())return false;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 const traffic_signal::fresh_page::Operation44 pages(32);const immediate_region33::Scope regions;
 const auto read=[](uint64_t at,void* out,size_t n)noexcept{return player_interior345::Range(at,n)&&Liberty20::Copy(uintptr_t(at),out,n);};
 if(!player_interior345::Capture(read,PlayerInterior345::inputs,scene)||scene.frame!=state.frame||
    scene.player.ped!=state.ped||scene.scene!=player_interior345::Scene::Interior||
    scene.room.index<=0||scene.room.index>127||!Cache(s.cache))return false;
 s.frame=state.frame;s.thread=GetCurrentThreadId();s.ped=uint32_t(state.ped);s.interior=scene.interiorHandle;
 s.room=uint32_t(scene.room.index);s.bank=uint32_t(reinterpret_cast<uintptr_t>(CurrentLights()));s.count=CurrentCount();s.valid=true;
 if(!Context(s))return false;++captures;return true;
}
bool Original(native_interior370::Scope& s,unsigned index,bool ambiguous) noexcept {
 if(!s.valid||index>=s.count||ambiguous)return false;
 const ModelEffectObserver::LastErrorScope error;
 if(!Context(s))return false;
 native_interior370::Packet p{},again{};const auto at=uintptr_t(s.bank)+index*128;
 if(!Copy(at,p.data(),sizeof(p))||!native_interior370::Qualifies(s,p,index,!Key(p[24]),ambiguous))return false;
 // All numeric source values come from the fault-contained captured-bank copy,
 // after current frame/bank/count validation; never dereference a changed bank.
 using namespace PlayerShadowAllocation;
 if(!state.view.valid)return false;
 const fusionfix::shadows::Vec3 position{std::bit_cast<float>(p[8]),std::bit_cast<float>(p[9]),std::bit_cast<float>(p[10])};
 const float radius=std::bit_cast<float>(p[21]);
 const int feet=fusionfix::shadows::ShadowReachFeet(FusionFixSettings.Get("PREF_LAMP_REACH"));
 const float reach=feet>0?feet*.3048f:60.f;
 const float distance=fusionfix::shadows::EvaluateGeometry(state.player,position).distanceSquared;
 if(!std::isfinite(distance)||distance>reach*reach||!fusionfix::shadows::ShadowVolumeMayReachView(state.volumeFrustum,position,radius))return false;
 native_interior370::Cache cache{};
 if(!Cache(cache)||!CurrentKey(p,cache)||!Copy(at,again.data(),sizeof(again))||again!=p||!Context(s))return Revoke(s);
 const bool first=!s.proofs[p[25]].valid;
 if(!native_interior370::Remember(s,p,index,false,false)){if(!s.valid)++revoked;return false;}
 if(first)++protectedCandidates;return true;
}
bool Current(native_interior370::Scope& s,int32_t ai,int32_t bi) noexcept {
 const ModelEffectObserver::LastErrorScope error;
 if(!s.valid||!Context(s))return false;
 native_interior370::Cache before{},after{};if(!Cache(before))return Revoke(s);
 for(const int32_t index:{ai,bi})if(index>=0){
  if(uint32_t(index)>=s.count)return Revoke(s);
  native_interior370::Packet p{},again{};const auto at=uintptr_t(s.bank)+uint32_t(index)*128;
  if(!Copy(at,p.data(),sizeof(p))||!native_interior370::SameProof(s,p,uint32_t(index))||!Key(p[24])||
     !CurrentKey(p,before)||!Copy(at,again.data(),sizeof(again))||again!=p)return Revoke(s);
 }
 if(!Cache(after)||!Context(s))return Revoke(s);
 // Cache ages and unrelated rows may change legitimately. Only each protected
 // request's current unique index/key identity is a reservation condition.
 for(const int32_t index:{ai,bi})if(index>=0){
  const auto found=std::find_if(s.proofs.begin(),s.proofs.end(),[&](const auto& p){return p.valid&&p.index==uint32_t(index);});
  if(found==s.proofs.end()||!CurrentKey(found->packet,after))return Revoke(s);
 }
 return true;
}
void Prepare(std::span<const uint8_t> image) noexcept {
 if(!requested)return;
 try {
  Require(PlayerInterior345::prepared&&native_cache_body368::Bind(image,uint32_t(game)),"native_priority370_native_binding_changed");
  for(const auto [rva,size]:std::array<std::pair<uint32_t,size_t>,3>{{
   {native_cache_body368::LookupRva,native_cache_body368::LookupSize},
   {native_cache_body368::StoreRva,native_cache_body368::StoreSize},
   {native_cache_body368::ConstructorCacheRva,native_cache_body368::ConstructorCacheSize}}}){
   const auto live=ReadMemory(game+rva,size);Require(live.size()==size&&
    !std::memcmp(live.data(),original->bytes.data()+rva,size),"native_priority370_live_cache_body_changed");
  }
  const auto address=reinterpret_cast<uintptr_t>(self);
  Require(address>=0x10000&&reinterpret_cast<uintptr_t>(pe::ModuleAt(address))==address,"native_priority370_private_image_missing");
  const auto raw=pe::Read(pe::ModulePath(self));const pe::Image own(raw,address);
  Require(!own.bytes.empty()&&uint64_t(address)+own.bytes.size()<=UINT32_MAX,"native_priority370_private_image_range");
  privateBegin=uint32_t(address);privateEnd=uint32_t(address+own.bytes.size());prepared=true;
  PlayerShadowAllocation::captureInterior370=Capture;
  PlayerShadowAllocation::originalInterior370=Original;
  PlayerShadowAllocation::currentInterior370=Current;
 }catch(...){prepared=false;Event(1,"NATIVE_PRIORITY370_REFUSED","native_or_private_image_binding_unavailable");}
}
}
