#include "FusionNativePriority411.hpp"
#include "ModernPriorityWeight411.hpp"
namespace ModernPriority411 {
SafetyHookInline hook;fusion_priority411::Bindings bindings;
std::atomic<bool> enabled{false};std::atomic<uint32_t> emergency{},signals{},refused{};
modern_priority411::Source Source(const rage::CLightSource* light,float& squared) noexcept {
 using Kind=modern_priority411::Source;
 if(!light||!CShadows::pFrameCounter||GetCurrentThreadId()!=ModernOwners396::ownerThread)return Kind::Other;
 const auto* bank=PlayerShadowAllocation::CurrentLights();const auto count=PlayerShadowAllocation::CurrentCount();
 const auto at=reinterpret_cast<uintptr_t>(light),base=reinterpret_cast<uintptr_t>(bank);
 if(!bank||count>640||at<base||uint64_t(at-base)>=uint64_t(count)*sizeof(*light)||(at-base)%sizeof(*light))return Kind::Other;
 const auto key=uint32_t(light->mCastShadows);if(!(light->mFlags&4u)||!key)return Kind::Other;
 Kind kind=Kind::Other;
 if(NearbyPoint(*light)){
  NearbyLock lock;if(!lock.acquired)return Kind::Other;
  const auto* owner=NearbyOwnerForKey(key);lab_siren::Identity fresh{};uint32_t model{};bool on{};
  if(owner&&owner->eligible&&owner->rank<lab_siren::NearbyPolice::Promoted&&uint32_t(*CShadows::pFrameCounter-owner->inputFrame)<=2&&
     ReadNearbyOwner(owner->identity.owner,fresh,model,on)&&on&&fresh==owner->identity&&model==owner->model)
   kind=CPlayer::findPlayerCar&&CPlayer::findPlayerCar()==fresh.owner?Kind::OccupiedEmergency:
        owner->rank==0?Kind::PrimaryEmergency:Kind::Emergency;
 }else if(TrafficSignal::LampGeneration(*light)){
  const auto index=TrafficSignal::KeyIndex(key);TrafficSignal::Match fresh{};
  if(index!=UINT32_MAX&&TrafficSignal::MatchOwner(TrafficSignal::registry.entries[index].id.owner,fresh)&&
     fresh.identity==TrafficSignal::registry.entries[index].id)kind=Kind::Signal;
 }
 if(kind==Kind::Other)return kind;
 fusionfix::shadows::Vec3 player{};if(!NearbyOrigin(player))return Kind::Other;
 const float x=light->mPosition.x-player.x,y=light->mPosition.y-player.y,z=light->mPosition.z-player.z;squared=x*x+y*y+z*z;
 if(!std::isfinite(squared)){++refused;return Kind::Other;}
 return kind;
}
float __cdecl Priority(const rage::CLightSource* light,float distance) {
 if(!modern_native450::Enabled())ModernCacheRank445::Reset();
 float adjusted=distance;
 const bool active=enabled.load(std::memory_order_acquire)&&addonActive.load(std::memory_order_acquire);
 if(active){
  const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
  if(!modern_native450::Enabled())ModernCache413::Before();
  float squared{};const auto kind=Source(light,squared);adjusted=modern_priority411::Distance(distance,kind,squared);
  if(adjusted!=distance){if(kind==modern_priority411::Source::Emergency||kind==modern_priority411::Source::OccupiedEmergency||kind==modern_priority411::Source::PrimaryEmergency)++emergency;else if(kind==modern_priority411::Source::Signal)++signals;}
 }
 // Exactly one upstream priority calculation. Its NoteShadowPriority sees the
 // same adjusted input as allocation, so native fades and handovers agree.
 const auto result=hook.ccall<float>(light,adjusted);
 if(!active||modern_native450::Enabled())return result;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 // Normalize only the cache lane of a freshly owned scenery source. The
 // authenticated insertion callback restores its exact original live rank,
 // including completed releases, so a faded live slot can still hand over.
 ModernCache413::After();return ModernCacheRank445::Normalize(light,result);
}
void PrepareHooks(const pe::Image& image){
 Require(!hook&&ModernOwners396::prepared,"modern_priority411_preparation_order");
 bindings=fusion_priority411::Discover(image);
 fusion_priority411::ValidateLive(image,bindings,[](uint32_t at,size_t n){return ReadMemory(at,n);});
 ModernCache413::PrepareBindings(image,bindings);
 Prepare(hook,ff+bindings.priority,Priority);
}
bool Enable(){if(!hook||!ModernOwners396::enabled.load(std::memory_order_acquire)||!hook.enable())return false;enabled=true;return true;}
void Close(){enabled=false;if(hook)(void)hook.disable();ModernCache413::Close();}
}
