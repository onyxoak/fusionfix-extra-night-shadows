// Current-interior native static sources already receive dynamic participation
// in the late world pass. Apply that same request before native packet copies.
// This does not select maps or grant a private key, light or cache row.
#include "core/PlayerInterior345.hpp"
namespace InteriorProducer347 {
bool requested=false;
std::atomic<uint32_t> considered{},promoted{},refused{};
// Existing native Point only; integers identify cross-room parity engagement.
std::atomic<uint32_t> crossRoomPromoted366{},crossRoomRefused366{},privateKeyRefused366{};
// Failure-only integer counters in the existing callback; no trace or hooks.
enum class Refusal350:uint32_t {OwnerMatch,OwnerMetadata,OwnerRoom,Authored,Cache,FreshOwnerMatch,FreshIdentity,FreshRoom,FreshCache,Stack,Frame,FinalScene,Write,Count};
std::array<std::atomic<uint32_t>,uint32_t(Refusal350::Count)> refusedStages350{};
void Refuse350(Refusal350 reason) noexcept {++refusedStages350[uint32_t(reason)];++refused;}
struct CacheRows {std::array<std::array<uint32_t,2>,8> rows{};bool operator==(const CacheRows&)const noexcept=default;};
bool ReadCache(CacheRows& rows,uint32_t key) noexcept {
 unsigned matches=0;
 for(unsigned i=0;i<8;++i){
  if(!Liberty20::Copy(game+fusionfix::shadows::ce::allocation::CacheAge0Rva+i*0x100,rows.rows[i].data(),8))return false;
  matches+=rows.rows[i][1]==key;
 }
 return matches==1;
}
bool StoreFlags(uintptr_t at,uint32_t oldFlags) noexcept {
 __try {auto* word=reinterpret_cast<uint32_t*>(at);if(*word!=oldFlags)return false;*word=oldFlags|4u;return true;}
 __except(EXCEPTION_EXECUTE_HANDLER){return false;}
}
struct SourceRoom {int8_t room{};uint32_t interior{},flags{};bool operator==(const SourceRoom&)const noexcept=default;};
bool ReadRoom(uint32_t owner,SourceRoom& r) noexcept {
 return owner<=UINT32_MAX-0x4c&&Liberty20::Copy(owner+0x40,&r.room,1)&&
  Liberty20::Copy(owner+0x48,&r.interior,4)&&Liberty20::Copy(owner+0x28,&r.flags,4);
}
void Point(SafetyHookContext& regs,uint32_t site,std::array<uint32_t,18>& arguments,
 const ModelEffectObserver::Invocation& invocation,ModelEffectObserver::Sample& sample) noexcept {
 // Existing Point already preserves incoming FP/LastError and contains all
 // reads in the same immediate native-store scope. Retain that contract even
 // when this callback is exercised independently.
 if(!requested||!addonActive.load(std::memory_order_acquire)||!Liberty20::worldActive.load(std::memory_order_acquire)||
    !ModelEffectObserver::enabled.load(std::memory_order_acquire)||!PlayerShadowAllocation::Enabled())return;
 const auto abi=model_light_submission20::Layout(site);
 if(!abi||arguments[1]!=abi.type||(arguments[2]&6u)!=2u||!arguments[abi.words-1]||arguments[abi.words-1]==UINT32_MAX)return;
 const auto* current=ModelEffectObserver::local.state.Current();
 const auto depth=ModelEffectObserver::local.state.Depth();const uint32_t thread=GetCurrentThreadId();
 if(current!=&invocation||!depth||&sample!=&ModelEffectObserver::local.samples[depth-1]||sample.thread!=thread||
    invocation.invalid||!invocation.sampled||!invocation.resolved||!invocation.submitted||invocation.frame!=ModelEffectObserver::Frame()||
    invocation.owner>UINT32_MAX-invocation.ordinal||invocation.proposedKey!=invocation.owner+invocation.ordinal||
    arguments[abi.words-1]!=invocation.proposedKey||arguments[0]!=invocation.effect||regs.edi!=invocation.descriptor)return;
 // The thread comes from this exact native Pre->Resolve->Point invocation.
 // The provider does not treat an arbitrary first caller as an owner lease.
 PlayerInterior345::CaptureAtBoundary(thread,invocation.frame);
 player_interior345::Witness scene{};
 if(!PlayerInterior345::TryCurrent(invocation.frame,scene)||scene.scene!=player_interior345::Scene::Interior||
    arguments[abi.words-3]!=scene.interiorHandle||int32_t(arguments[abi.words-2])<=0)return;
 // The source keeps its OWN native room. Late PromoteNativeWorld already makes
 // this request for a cached source regardless of the player room. Early parity
 // prevents sibling banks from disagreeing; it grants no portal visibility.
 const int32_t sourceRoom=int32_t(arguments[abi.words-2]);
 const bool crossRoom366=sourceRoom!=scene.room.index;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 const float radius=std::bit_cast<float>(arguments[10]),intensity=std::bit_cast<float>(arguments[7]);
 if(!std::isfinite(radius)||radius<=0||!std::isfinite(intensity)||intensity<0)return;
 ++considered;
 const auto refuse366=[&](Refusal350 reason) noexcept {if(crossRoom366)++crossRoomRefused366;Refuse350(reason);};
 // Match the old late-world private-key branch before its native-key policy.
 const auto private366=[&]() noexcept {
  if(!Liberty20::publishedKeys127.Contains(uint32_t(reinterpret_cast<uintptr_t>(Liberty20::keyStorage)),arguments[abi.words-1]))return false;
  ++privateKeyRefused366;if(crossRoom366)++crossRoomRefused366;++refused;return true;
 };
 if(private366())return;
 const traffic_signal::fresh_page::Operation44 pages347(32);const immediate_region33::Scope regions347;
 TrafficSignal::Match first{},last{};std::array<uint8_t,0x6c> descriptor{},again{};bool copied=false;
 SourceRoom room{},roomAgain{};CacheRows cache{},cacheAgain{};std::array<uint32_t,18> outgoing{};
 // Native81e16e pushes owner+28 bit2; inner81e5be consumes EBP+34.
 // Bit1 reaches EBP+30 (effect activation), not the static-shadow request.
 const auto sameSourceRoom=[&](const SourceRoom& r) noexcept {return r.interior==scene.interiorHandle&&int32_t(r.room)==sourceRoom&&(r.flags&4u);};
 if(!TrafficSignal::MatchOwnerWithDescriptor48(invocation.owner,first,invocation.descriptor,descriptor.data(),descriptor.size(),copied)){
  refuse366(Refusal350::OwnerMatch);return;}
 if(!copied||first.identity.owner!=invocation.owner||first.modelInfo!=invocation.modelInfo){refuse366(Refusal350::OwnerMetadata);return;}
 if(!ReadRoom(invocation.owner,room)||!sameSourceRoom(room)){refuse366(Refusal350::OwnerRoom);return;}
 uint32_t authored{};std::memcpy(&authored,descriptor.data()+0x4c,4);
 // This is authored static participation, not an invented dynamic author bit.
 if(!(authored&0x4000u)){refuse366(Refusal350::Authored);return;}
 if(!ReadCache(cache,invocation.proposedKey)){refuse366(Refusal350::Cache);return;}
 copied=false;
 if(!TrafficSignal::MatchOwnerWithDescriptor48(invocation.owner,last,invocation.descriptor,again.data(),again.size(),copied)||!copied){
  refuse366(Refusal350::FreshOwnerMatch);return;}
 if(last.identity!=first.identity||last.kind!=first.kind||last.modelInfo!=first.modelInfo||last.ownerPose109!=first.ownerPose109||again!=descriptor){
  refuse366(Refusal350::FreshIdentity);return;}
 if(!ReadRoom(invocation.owner,roomAgain)||roomAgain!=room){refuse366(Refusal350::FreshRoom);return;}
 if(!ReadCache(cacheAgain,invocation.proposedKey)||cacheAgain!=cache){refuse366(Refusal350::FreshCache);return;}
 if(!Liberty20::Copy(regs.esp,outgoing.data(),abi.words*4)||outgoing!=arguments){refuse366(Refusal350::Stack);return;}
 if(invocation.frame!=ModelEffectObserver::Frame()){refuse366(Refusal350::Frame);return;}
 player_interior345::Witness finalScene{};
 if(!PlayerInterior345::TryCurrent(invocation.frame,finalScene)||finalScene.scene!=scene.scene||
    finalScene.interiorHandle!=scene.interiorHandle||finalScene.room.index!=scene.room.index||finalScene.player.ped!=scene.player.ped){
  refuse366(Refusal350::FinalScene);return;}
 // Publication is monotone; recheck after every potentially nested read.
 if(private366())return;
 if(regs.esp>UINT32_MAX-12||!StoreFlags(uintptr_t(regs.esp)+8,arguments[2])){refuse366(Refusal350::Write);return;}
 arguments[2]|=4u;sample.flags=arguments[2];++promoted;if(crossRoom366)++crossRoomPromoted366;
}
void Enable() noexcept {
 if(requested&&PlayerInterior345::prepared&&ModelEffectObserver::enabled.load(std::memory_order_acquire)&&Liberty20::worldActive.load(std::memory_order_acquire))
  ModelEffectObserver::nativeWorld347=Point;
}
void Disable() noexcept {ModelEffectObserver::nativeWorld347=nullptr;}
}
