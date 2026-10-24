// Original native indoor cache sources: immutable constructor lineage is only
// a lookup hint. Application requires fresh exact bank/owner/cache/scene proof.
// No native source, cache, light radius, caster or allocation is written here.
#include "core/NativeCachedIndoor368.hpp"
#include "core/NativeCacheBody368.hpp"
#include "core/NativeStoreBindingBody369.hpp"
namespace NativeCachedIndoor368 {
bool requested=false,prepared=false;
std::atomic<bool> active{false};
// Quiet integer engagement evidence only; no lease, trace, GPU timing or I/O.
std::atomic<uint32_t> observed{},published{},authorized{},refused{};
std::atomic<uint32_t> completionCalls369{},bindingAccepted369{},lastBindingReason369{},lastCompletionReason369{};
uint32_t privateBegin{},privateEnd{};
native_cached368::Store records;
struct Pending {
 native_cached368::Pending binding{};
 native_cached368::Owner owner{};
};
thread_local std::array<Pending,model_effect_observer::MaxDepth> pending;
bool Enabled() noexcept {
 return requested&&prepared&&active.load(std::memory_order_acquire)&&
  addonActive.load(std::memory_order_acquire)&&NativeProjection66::active.load(std::memory_order_acquire)&&
  ModelEffectObserver::enabled.load(std::memory_order_acquire)&&PlayerShadowAllocation::Enabled();
}
bool NativeKey(uint32_t key) noexcept {
 // Every locally issued family resides in our authenticated image. This is
 // exclusion only; neither a key's address nor its cache cell grants authority.
 return key&&key!=UINT32_MAX&&privateBegin&&privateEnd>privateBegin&&
  !(key>=privateBegin&&key<privateEnd)&&!TailLight20::Contains(key)&&
  !Liberty20::publishedKeys127.Contains(uint32_t(reinterpret_cast<uintptr_t>(Liberty20::keyStorage)),key)&&
  !NativeProjection66::OwnKey(key);
}
bool ReadScene(uint32_t frame,player_interior345::Witness& out) noexcept {
 const auto read=[](uint64_t at,void* p,size_t n) noexcept {
  return player_interior345::Range(at,n)&&Liberty20::Copy(uintptr_t(at),p,n);
 };
 return PlayerInterior345::requested&&PlayerInterior345::prepared&&
  player_interior345::Capture(read,PlayerInterior345::inputs,out)&&out.frame==frame&&
  out.scene==player_interior345::Scene::Interior&&out.room.index>0;
}
bool ReadOwner(uint32_t owner,uint32_t descriptor,native_cached368::Owner& out) noexcept {
 out={};TrafficSignal::Match match{};bool copied{};
 if(!TrafficSignal::MatchOwnerWithDescriptor48(owner,match,descriptor,out.bytes.data(),out.bytes.size(),copied)||
    !copied||match.identity.owner!=owner||match.kind>3)return false;
 InteriorProducer347::SourceRoom room{};std::array<float,16> pose{};uint32_t authored{};
 if(!InteriorProducer347::ReadRoom(owner,room)||!(room.flags&4u)||
    int32_t(room.interior)<=0||room.room<=0||!FixtureShadow244::Pose(owner,pose))return false;
 // Native entity types2/3 are vehicles/peds. Only the already authenticated
 // building/object/dummy/instance pool match can reach this static-source path.
 const auto kind=(room.flags>>6)&15u;
 if(kind!=1&&kind!=4&&kind!=5)return false;
 std::memcpy(&authored,out.bytes.data()+0x4c,4);if(!(authored&0x4000u))return false;
 out.identity=match.identity;out.modelInfo=match.modelInfo;out.descriptor=descriptor;out.kind=match.kind;
 out.ownerPose=match.ownerPose109;std::memcpy(out.pose.data(),pose.data(),sizeof(pose));
 out.interior=room.interior;out.flags=room.flags;out.room=room.room;return true;
}
bool ReadCache(uint32_t key,native_cached368::Cache& out,unsigned& cell) noexcept {
 InteriorProducer347::CacheRows rows{};
 if(!InteriorProducer347::ReadCache(rows,key))return false;
 const auto index=native_cached368::UniqueCache(rows.rows,key);if(index<0)return false;
 out=rows.rows;cell=unsigned(index);return true;
}
void ObservePoint(SafetyHookContext& regs,uint32_t site,std::array<uint32_t,18>& words,
 const ModelEffectObserver::Invocation& invocation,ModelEffectObserver::Sample& sample) noexcept {
 const auto depth=ModelEffectObserver::local.state.Depth();
 if(!depth||depth>pending.size())return;
 auto& slot=pending[depth-1];slot={};
 const auto abi=model_light_submission20::Layout(site);
 if(!Enabled()||!abi||words[1]!=abi.type||(words[2]&6u)!=6u||(words[2]&0x500u)||
    int32_t(words[abi.words-3])<=0||int32_t(words[abi.words-2])<=0||
    int32_t(words[abi.words-2])>127||!NativeKey(words[abi.words-1]))return;
 const auto* current=ModelEffectObserver::local.state.Current();const auto thread=GetCurrentThreadId();
 if(current!=&invocation||&sample!=&ModelEffectObserver::local.samples[depth-1]||sample.thread!=thread||
    invocation.invalid||!invocation.sampled||!invocation.resolved||!invocation.submitted||!invocation.nonce||
    invocation.frame!=ModelEffectObserver::Frame()||invocation.owner>UINT32_MAX-invocation.ordinal||
    invocation.owner+invocation.ordinal!=invocation.proposedKey||words[abi.words-1]!=invocation.proposedKey||
    words[0]!=invocation.effect||regs.edi!=invocation.descriptor)return;
 // The exact existing native Point establishes this boundary, not a guessed
 // first-caller lease. Refresh345 even when native347 correctly had no work.
 PlayerInterior345::CaptureAtBoundary(thread,invocation.frame);
 player_interior345::Witness hint{};
 if(!PlayerInterior345::TryCurrent(invocation.frame,hint)||hint.scene!=player_interior345::Scene::Interior||
    hint.interiorHandle!=words[abi.words-3])return;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 const traffic_signal::fresh_page::Operation44 pages(32);const immediate_region33::Scope regions;
 native_cached368::Owner first{},last{};native_cached368::Cache cache{},again{};unsigned cell{},lastCell{};
 player_interior345::Witness scene{},finalScene{};std::array<uint32_t,18> outgoing{};
 if(!ReadScene(invocation.frame,scene)||scene.interiorHandle!=words[abi.words-3]||
    !ReadOwner(invocation.owner,invocation.descriptor,first)||first.modelInfo!=invocation.modelInfo||
    first.interior!=words[abi.words-3]||uint32_t(first.room)!=words[abi.words-2]||
    !ReadCache(invocation.proposedKey,cache,cell)||
    !ReadOwner(invocation.owner,invocation.descriptor,last)||last!=first||
    !ReadCache(invocation.proposedKey,again,lastCell)||cache!=again||cell!=lastCell||
    !ReadScene(invocation.frame,finalScene)||finalScene!=scene||
    !Liberty20::Copy(regs.esp,outgoing.data(),abi.words*4)||outgoing!=words||
    ModelEffectObserver::local.state.Current()!=&invocation||invocation.frame!=ModelEffectObserver::Frame()||
    !NativeKey(invocation.proposedKey)||!Enabled())return;
 Pending next{};next.binding.armed=true;next.binding.site=site;next.binding.thread=thread;
 next.binding.arguments=regs.esp;next.binding.invocation=invocation;next.binding.words=words;next.owner=first;
 slot=next;++observed;
}
void Point(SafetyHookContext& regs,uint32_t site,std::array<uint32_t,18>& words,
 const ModelEffectObserver::Invocation& invocation,ModelEffectObserver::Sample& sample) noexcept {
 // Keep366's earlier participation write and its flags EXACT. This observer
 // records that resulting submission; it never replays or duplicates it.
 InteriorProducer347::Point(regs,site,words,invocation,sample);
 ObservePoint(regs,site,words,invocation,sample);
}
void Completed(const native_projection66::ConstructorContext& context) noexcept {
 if(!Enabled())return;++completionCalls369;const auto depth=ModelEffectObserver::local.state.Depth();
 const auto* current=ModelEffectObserver::local.state.Current();
 if(!current||!depth||depth>pending.size()){lastCompletionReason369=1;return;}
 auto& slot=pending[depth-1];
 const auto binding=native_cached368::Binding369(slot.binding,*current,context,uint32_t(game),ModelEffectObserver::Frame(),GetCurrentThreadId());
 lastBindingReason369=uint32_t(binding);
 if(binding!=native_cached368::BindingReason369::Accepted){lastCompletionReason369=2;return;}
 ++bindingAccepted369;
 // Consume before any possibly nested read; a repeated/nested constructor
 // cannot republish or attach itself to the same exact Point invocation.
 const auto selected=slot;slot.binding.consumed=true;slot.binding.armed=false;
 const auto abi=model_light_submission20::Layout(selected.binding.site);
 const auto frame=current->frame;const auto invocation=*current;
 const traffic_signal::fresh_page::Operation44 pages(32);const immediate_region33::Scope regions;
 native_cached368::Record record{};record.key=context.key;record.ordinal=invocation.ordinal;
 record.ctorFrame=frame;record.nonce=invocation.nonce;record.owner=selected.owner;
 std::array<uint32_t,18> outgoing{};native_cached368::Owner first{},last{};
 native_cached368::Cache cache{},again{};unsigned cell{},lastCell{};
 player_interior345::Witness scene{},finalScene{};native_cached368::Packet packetAgain{};
 if(!NativeKey(context.key)||!Liberty20::Copy(context.destination,record.packet.data(),sizeof(record.packet))||
    !native_cached368::Valid(record)){lastCompletionReason369=3;return;}
 if(!ReadScene(frame,scene)||scene.interiorHandle!=record.owner.interior){lastCompletionReason369=4;return;}
 if(!ReadOwner(invocation.owner,invocation.descriptor,first)||first!=record.owner){lastCompletionReason369=5;return;}
 if(!ReadCache(context.key,cache,cell)){lastCompletionReason369=6;return;}
 if(!ReadOwner(invocation.owner,invocation.descriptor,last)||last!=first){lastCompletionReason369=7;return;}
 if(!ReadCache(context.key,again,lastCell)||cache!=again||cell!=lastCell){lastCompletionReason369=8;return;}
 if(!ReadScene(frame,finalScene)||finalScene!=scene){lastCompletionReason369=9;return;}
 if(!Liberty20::Copy(selected.binding.arguments,outgoing.data(),abi.words*4)||
    !native_cached368::CompletedStack369(selected.binding,outgoing,context)){lastCompletionReason369=10;return;}
 if(!Liberty20::Copy(context.destination,packetAgain.data(),sizeof(packetAgain))||packetAgain!=record.packet){lastCompletionReason369=11;return;}
 if(ModelEffectObserver::local.state.Current()!=current||!native_cached368::SameInvocation(invocation,*current)||
    ModelEffectObserver::Frame()!=frame||!NativeKey(context.key)||!Enabled()){lastCompletionReason369=12;return;}
 const auto result=records.Publish(cell,record);
 if(result==native_cached368::PublishResult::Changed||result==native_cached368::PublishResult::Refreshed)++published;
 lastCompletionReason369=13+uint32_t(result);
}
bool Fresh(const native_cached368::Record& record,rage::CLightSource* bank,uint32_t count,unsigned index,
 uint32_t frame,native_cached368::Snapshot& out) noexcept {
 out={};
 // Existing audited getter, before our read scopes and with no publication
 // pin/lock held. Full scene and bank validation follows it on every pass.
 if(!Enabled()||!CPlayer::findPlayerCar||CPlayer::findPlayerCar()||!NativeKey(record.key))return false;
 const traffic_signal::fresh_page::Operation44 pages(32);const immediate_region33::Scope regions;
 if(!CShadows::pFrameCounter||*CShadows::pFrameCounter!=frame||
    PlayerShadowAllocation::CurrentLights()!=bank||PlayerShadowAllocation::CurrentCount()!=count||
    !bank||!count||count>640||index>=count)return false;
 // Local numeric copy only. No copied key grants permission; the whole bank
 // is recounted on BOTH fresh passes and the selected120 bytes remain exact.
 static_assert(std::is_trivially_default_constructible_v<rage::CLightSource>&&std::is_trivially_copyable_v<rage::CLightSource>);
 std::array<rage::CLightSource,640> snapshot;
 if(!Liberty20::Copy(reinterpret_cast<uintptr_t>(bank),snapshot.data(),count*sizeof(rage::CLightSource)))return false;
 uint32_t multiplicity=0;for(unsigned i=0;i<count;++i)multiplicity+=uint32_t(snapshot[i].mCastShadows)==record.key;
 if(multiplicity!=1||uint32_t(snapshot[index].mCastShadows)!=record.key)return false;
 out.context={frame,GetCurrentThreadId(),uint32_t(reinterpret_cast<uintptr_t>(bank)),count,index,multiplicity};
 std::memcpy(out.packet.data(),&snapshot[index],sizeof(out.packet));unsigned cell{};
 if(!ReadOwner(record.owner.identity.owner,record.owner.descriptor,out.owner)||
    !ReadCache(record.key,out.cache,cell)||out.packet[25]!=cell||
    !ReadScene(frame,out.scene)||!NativeKey(record.key)||!Enabled()||
    *CShadows::pFrameCounter!=frame||PlayerShadowAllocation::CurrentLights()!=bank||
    PlayerShadowAllocation::CurrentCount()!=count)return false;
 out.domain=native_cached368::Domain::Native;return true;
}
bool Source(const rage::CLightSource& light,unsigned index,rage::CLightSource* bank,uint32_t count,uint32_t frame) noexcept {
 if(!Enabled()||!bank||!count||count>640||index>=count||
    uint64_t(reinterpret_cast<uintptr_t>(&light))!=uint64_t(reinterpret_cast<uintptr_t>(bank))+uint64_t(index)*sizeof(light))return false;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 native_cached368::Packet expected{};
 if(!Liberty20::Copy(reinterpret_cast<uintptr_t>(&light),expected.data(),sizeof(expected))||
    (expected[17]!=0&&expected[17]!=2)||(expected[18]&6u)!=6u||(expected[18]&0x500u)||
    expected[25]>=8||int32_t(expected[26])<=0||int32_t(expected[27])<=0||int32_t(expected[27])>127||
    !NativeKey(expected[24]))return false;
 const bool allowed=native_cached368::Authorize(records,expected[25],expected[24],expected,frame,
  [&](const native_cached368::Record& record,native_cached368::Snapshot& snapshot) noexcept {
   return Fresh(record,bank,count,index,frame,snapshot);
  });
 if(allowed)++authorized;else ++refused;return allowed;
}
void Disable() noexcept {
 active.store(false,std::memory_order_release);
 NativeProjection66::nativeObserved368.store(nullptr,std::memory_order_release);
 if(ModelEffectObserver::nativeWorld347==Point)ModelEffectObserver::nativeWorld347=InteriorProducer347::Point;
 // Never reset shared publication storage while an in-flight reader may own a
 // pin. With active false it grants no authority; reenable still needs Fresh.
 pending={};
}
void Enable() noexcept {
 if(!requested||!prepared||!NativeProjection66::active.load(std::memory_order_acquire)||
    !ModelEffectObserver::enabled.load(std::memory_order_acquire))return;
 if(ModelEffectObserver::nativeWorld347&&ModelEffectObserver::nativeWorld347!=InteriorProducer347::Point&&
    ModelEffectObserver::nativeWorld347!=Point)return;
 ModelEffectObserver::nativeWorld347=Point;
 NativeProjection66::nativeObserved368.store(Completed,std::memory_order_release);
 active.store(true,std::memory_order_release);
}
#ifndef NATIVE_CACHED368_RUNTIME_TEST
void Prepare(std::span<const uint8_t> image) noexcept {
 if(!requested)return;
 try {
  Require(NativeProjection66::authenticated&&PlayerInterior345::prepared&&original&&
   native_cache_body368::Bind(image,uint32_t(game))&&native_store_body369::Bind(image),"native_indoor368_cache_translation_changed");
  for(const auto [rva,size]:std::array<std::pair<uint32_t,size_t>,3>{{
   {native_cache_body368::LookupRva,native_cache_body368::LookupSize},
   {native_cache_body368::StoreRva,native_cache_body368::StoreSize},
   {native_cache_body368::ConstructorCacheRva,native_cache_body368::ConstructorCacheSize}}}){
   const auto live=ReadMemory(game+rva,size);
   Require(live.size()==size&&!std::memcmp(live.data(),original->bytes.data()+rva,size),"native_indoor368_live_translation_changed");
  }
  const auto address=reinterpret_cast<uintptr_t>(self);
  Require(address>=0x10000&&reinterpret_cast<uintptr_t>(pe::ModuleAt(address))==address,"native_indoor368_private_image_missing");
  const auto raw=pe::Read(pe::ModulePath(self));const pe::Image own(raw,address);
  Require(!own.bytes.empty()&&uint64_t(address)+own.bytes.size()<=UINT32_MAX,"native_indoor368_private_image_range");
  privateBegin=uint32_t(address);privateEnd=uint32_t(address+own.bytes.size());prepared=true;
 }catch(...){prepared=false;privateBegin=privateEnd=0;Event(1,"NATIVE_INDOOR368_REFUSED","cache_or_private_image_binding_unavailable");}
}
#endif
}
