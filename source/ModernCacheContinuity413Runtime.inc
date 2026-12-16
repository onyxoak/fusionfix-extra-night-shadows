#include "ModernCacheContinuity413.hpp"
#include "ModernNativeScheduling450.hpp"
#include "FusionCacheContinuity413.hpp"
#include <chrono>
namespace ModernCache413 {
fusion_cache413::Bindings bindings;
modern_cache413::Policy policy;
uint32_t seenFrame{};bool prepared{},pending{},warm=true;
uint64_t resourceEpoch{};
std::chrono::steady_clock::time_point last{};
model_light20::Registry<>::Lifetime389 lifetime{};
std::atomic<uint32_t> admitted{},refused{};
// A cached native source needs its own fresh pool generation and model proof;
// a private registry lifetime does not authenticate an engine-issued key.
struct SourceProof444 {
 uint32_t key{};bool privateModel{};traffic_signal::Identity identity{};uint32_t modelInfo{};
};
std::array<SourceProof444,16> sourceProofs444{};
bool PublishedOwner444(const SourceProof444& proof) noexcept {
 if(!proof.key)return false;
 if(proof.privateModel)return ModelLightShadow20::registry.ActivePublished420(proof.key);
 TrafficSignal::Match fresh{};
 return proof.identity.owner&&TrafficSignal::MatchOwner(proof.identity.owner,fresh)&&
  fresh.identity==proof.identity&&fresh.modelInfo==proof.modelInfo;
}
bool CurrentOwner444(const SourceProof444& proof,uint32_t frame) noexcept {
 return proof.privateModel?bool(ModelLightShadow20::CurrentOwner396(proof.key,frame)):PublishedOwner444(proof);
}
bool CaptureOwner444(uint32_t key,uint32_t frame,SourceProof444& proof) noexcept {
 proof={};
 if(ModelLightShadow20::registry.Contains(key)){
  if(!ModelLightShadow20::CurrentOwner396(key,frame))return false;
  proof.key=key;proof.privateModel=true;return true;
 }
 TrafficSignal::Match fresh{};
 if(!ModernNativeOwner444::Owner(key,fresh))return false;
 proof={key,false,fresh.identity,fresh.modelInfo};return PublishedOwner444(proof);
}

// Exact upstream ShadowPriorities layout, admitted through all four native
// references and the complete validated helper. Never copied from an owner.
struct Priorities {
 uint32_t frame;float waiting,cached[16];
 uint32_t ids[1024];float values[1024],cone[1024],tangents[1024][3];
 bool spot[1024],dynamic[1024],staticGeometry[1024];int cache[1024];
};
static_assert(sizeof(Priorities)==0x7c48&&offsetof(Priorities,values)==0x1048&&offsetof(Priorities,cache)==0x6c48);
const Priorities& Table() noexcept {return *reinterpret_cast<const Priorities*>(ff+bindings.priorities);}
int Find(const Priorities& table,uint32_t key) noexcept {
 for(uint32_t probe=0;probe<1024;++probe){const auto i=(key*2654435761u+probe)%1024;
  if(table.ids[i]==key)return int(i);if(!table.ids[i])break;
 }return -1;
}
bool CacheKey(int index,uint32_t key) noexcept {
 if(index<0||index>=16||!key)return false;
 uint32_t cache{},actual{};
 return ModernAtlas397::metadataAdmitted&&Liberty20::Copy(ff+ModernAtlas397::bindings.cache,&cache,4)&&cache&&cache==ModernAtlas397::snapshot.cacheAddress&&
  Liberty20::Copy(uintptr_t(cache)+uint32_t(index)*0x100+0xe0,&actual,4)&&actual==key&&
  reinterpret_cast<const uint32_t*>(ff+bindings.owners)[index]==key;
}
void Before() noexcept {
 if(GetCurrentThreadId()!=ModernOwners396::ownerThread)return;
 pending=false;
 if(modern_native450::Enabled())return;
 if(!prepared||!ModernAtlas397::metadataAdmitted||!CShadows::pFrameCounter)return;
 const auto frame=*CShadows::pFrameCounter;if(frame==seenFrame)return;seenFrame=frame;
 if(resourceEpoch!=ModernAtlas397::resourceEpoch){policy.Clear();warm=true;resourceEpoch=ModernAtlas397::resourceEpoch;}
 const auto now=std::chrono::steady_clock::now();
 const float seconds=last.time_since_epoch().count()?std::chrono::duration<float>(now-last).count():1.f/60.f;last=now;
 policy.Begin(frame);sourceProofs444={};
 // 415: track the actual native resource separately from source admission.
 // Native bank rotation or a transient failed owner read must not restart a
 // retained map's arrival envelope. New/retired owners still require every
 // fresh validator below before either a fade write before publication.
 uint32_t residentCache{};
 if(Liberty20::Copy(ff+ModernAtlas397::bindings.cache,&residentCache,4)&&residentCache==ModernAtlas397::snapshot.cacheAddress){
  for(uint32_t index=0;index<16;++index){uint32_t key{};
   if(Liberty20::Copy(uintptr_t(residentCache)+index*0x100+0xe0,&key,4)&&key)policy.KeepResident(key);
  }
 }
 // Leave both the prepared cut and its one-frame recovery entirely upstream.
 if(*reinterpret_cast<const bool*>(ff+bindings.haveCut)&&uint32_t(frame-*reinterpret_cast<const uint32_t*>(ff+bindings.cutFrame))<=1){policy.Clear();warm=true;return;}
 const auto& table=Table();if(uint32_t(frame-table.frame)!=1)return;
 lifetime=ModelLightShadow20::registry.BeginLifetime389();if(!lifetime.valid)return;
 const auto* bank=PlayerShadowAllocation::CurrentLights();const auto count=PlayerShadowAllocation::CurrentCount();
 if(!bank||count>640)return;
 for(uint32_t n=0;n<count;++n){const auto& light=bank[n];const auto key=uint32_t(light.mCastShadows);
  if((light.mFlags&6u)!=6u||!key)continue;
  const int at=Find(table,key);if(at<0||!table.staticGeometry[at])continue;
  // At the first priority callback, later sources have not passed the native
  // cache lookup yet. Their queued packet's index is not residency evidence.
  // Resolve the previous complete table's candidate against BOTH current
  // native cache owner tags, then freshly authenticate the current source.
  const int index=table.cache[at];
  if(index<0||index>=16||policy.Find(key,index)||!CacheKey(index,key))continue;
  SourceProof444 proof{};
  if(!CaptureOwner444(key,frame,proof)||!ModelLightShadow20::registry.Current389(lifetime))continue;
  const auto initial=warm?reinterpret_cast<const float*>(ff+bindings.fades)[index]:1.f;
  if(policy.Admit(index,key,table.values[at],table.waiting,seconds,initial)){sourceProofs444[size_t(index)]=proof;++admitted;}
 }
 warm=false;
 pending=true;
}
void After() noexcept {
 if(GetCurrentThreadId()!=ModernOwners396::ownerThread)return;
 if(modern_native450::Enabled()){pending=false;return;}
 if(!pending)return;pending=false;
 if(!prepared||!ModernAtlas397::metadataAdmitted||resourceEpoch!=ModernAtlas397::resourceEpoch||!CShadows::pFrameCounter||policy.frame!=*CShadows::pFrameCounter||!ModelLightShadow20::registry.Current389(lifetime))return;
 auto* fades=reinterpret_cast<float*>(ff+bindings.fades);
 for(const auto& p:policy.protectedEntries)if(p.key){
  if(!CacheKey(p.index,p.key)||sourceProofs444[size_t(p.index)].key!=p.key||!CurrentOwner444(sourceProofs444[size_t(p.index)],policy.frame)){++refused;continue;}
  // Only this freshly owned static cache entry's published fade is adapted. Its
  // live overlay keeps the complete upstream fade, selection and caster path.
  fades[p.index]=p.fade;
 }
}
void PrepareBindings(const pe::Image& image,const fusion_priority411::Bindings& priority){
 Require(!prepared,"modern_cache413_preparation_order");
 bindings=fusion_cache413::Discover(image,priority);
 fusion_cache413::ValidateLive(image,bindings,[](uint32_t at,size_t n){return ReadMemory(at,n);});prepared=true;
}
void Close() noexcept {prepared=false;pending=false;warm=true;seenFrame=0;resourceEpoch=0;policy.Clear();last={};}
}
