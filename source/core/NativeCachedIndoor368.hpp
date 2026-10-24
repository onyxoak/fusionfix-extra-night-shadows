#pragma once
#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
#include <limits>
#include <type_traits>
#include "TrafficSignalIdentity.hpp"
#include "ModelLightSubmission20.hpp"
#include "ModelNativeAssociation77.hpp"
#include "NativeProjectionRegistry66.hpp"
#include "PlayerInterior345.hpp"

// Read-only authority for an original native cached light. No native call,
// allocation, key issuance, source/map/cache write or caster decision lives here.
namespace native_cached368 {
using Packet=std::array<uint32_t,30>;
using Cache=std::array<std::array<uint32_t,2>,8>; // native age,key pairs
struct Owner {
 traffic_signal::Identity identity{};
 uint32_t modelInfo{},descriptor{},kind{};
 std::array<uint8_t,108> bytes{};
 std::array<uint8_t,68> ownerPose{};
 std::array<uint32_t,16> pose{}; // canonical affine bits, or authenticated inline pose
 uint32_t interior{},flags{};int32_t room{};
 bool operator==(const Owner&)const=default;
};
struct Record {
 uint32_t key{},ordinal{},ctorFrame{},nonce{};
 Owner owner{};Packet packet{};
 bool operator==(const Record&)const=default;
};
struct Pending {
 bool armed{},consumed{};uint32_t site{},thread{};uintptr_t arguments{};
 model_effect_observer::Invocation invocation{};
 std::array<uint32_t,18> words{};
};
inline bool SameInvocation(const model_effect_observer::Invocation& a,
 const model_effect_observer::Invocation& b) noexcept {
 return a.frame==b.frame&&a.nonce==b.nonce&&a.preStack==b.preStack&&a.owner==b.owner&&
  a.effect==b.effect&&a.descriptor==b.descriptor&&a.matrix==b.matrix&&a.ordinal==b.ordinal&&
  a.modelInfo==b.modelInfo&&a.proposedKey==b.proposedKey&&a.sampled&&b.sampled&&
  a.resolved&&b.resolved&&a.submitted&&b.submitted&&!a.invalid&&!b.invalid;
}
enum class BindingReason369:uint32_t {
 Accepted,Pending,Site,Invocation,Frame,Thread,Caller,ReturnSlot,Destination,
 Position,Color,Type,Flags,Key,Interior,Room,Count
};
// This is the same association predicate as368, split into quiet reason codes.
// It grants no owner/packet authority and does not relax any pointer equality.
// Runtime separately re-reads the argument stack/owner before publication.
inline BindingReason369 Binding369(const Pending& p,const model_effect_observer::Invocation& current,
 const native_projection66::ConstructorContext& c,uint32_t game,uint32_t frame,uint32_t thread) noexcept {
 using R=BindingReason369;
 const auto abi=model_light_submission20::Layout(p.site);
 if(!p.armed||p.consumed)return R::Pending;
 if(!abi)return R::Site;
 if(!p.invocation.nonce||!SameInvocation(p.invocation,current))return R::Invocation;
 if(p.invocation.frame!=frame)return R::Frame;
 if(p.thread!=thread||!thread)return R::Thread;
 if(p.invocation.owner>UINT32_MAX-p.invocation.ordinal||
    p.invocation.owner+p.invocation.ordinal!=p.invocation.proposedKey)return R::Key;
 const auto slot=model_native_association77::ReturnSlot(p.arguments,abi.words==16);
 if(uint64_t(game)+0x6bd194>UINT32_MAX||c.caller!=uintptr_t(game)+0x6bd194)return R::Caller;
 if(!slot||slot>UINTPTR_MAX-0xa8||c.returnSlot!=slot)return R::ReturnSlot;
 if(c.destination!=slot+0xa8)return R::Destination;
 if(c.position!=p.words[5])return R::Position;
 if(c.color!=p.words[6])return R::Color;
 if(c.type!=abi.type||c.type!=p.words[1])return R::Type;
 if((p.words[2]&6u)!=6u||!model_native_association77::SameFlags(p.words[2],c.flags,abi.words==16))return R::Flags;
 if(!c.key||c.key==UINT32_MAX||c.key!=p.words[abi.words-1]||c.key!=p.invocation.proposedKey)return R::Key;
 if(c.interior!=p.words[abi.words-3]||!c.interior||int32_t(c.interior)<=0)return R::Interior;
 if(c.room!=p.words[abi.words-2]||int32_t(c.room)<=0||int32_t(c.room)>127)return R::Room;
 return R::Accepted;
}
inline bool BindingMatches(const Pending& p,const model_effect_observer::Invocation& current,
 const native_projection66::ConstructorContext& c,uint32_t game,uint32_t frame,uint32_t thread) noexcept {
 return Binding369(p,current,c,game,frame,thread)==BindingReason369::Accepted;
}
// Only used after Binding369 accepted the completed constructor. Native6BCFB3
// stores classified flags into direct18's ORIGINAL argument word2;6BD099 loads
// that word into ESI, then6BD18D pushes it to this constructor. Wrapper16 owns a
// separate direct frame, so its original16-word argument array stays unchanged.
// This proves only the copied argument transition, not owner/packet authority.
inline bool CompletedStack369(const Pending& p,const std::array<uint32_t,18>& outgoing,
 const native_projection66::ConstructorContext& c) noexcept {
 const auto abi=model_light_submission20::Layout(p.site);
 if(!abi||p.words[1]!=abi.type||c.type!=abi.type||(p.words[2]&6u)!=6u||
    !model_native_association77::SameFlags(p.words[2],c.flags,abi.words==16))return false;
 auto expected=p.words;
 if(abi.words==18)expected[2]=c.flags;
 return outgoing==expected;
}
inline bool Finite(uint32_t bits) noexcept {return (bits&0x7f800000u)!=0x7f800000u;}
inline bool Valid(const Record& r) noexcept {
 const auto& p=r.packet;const auto& o=r.owner;
 if(!r.key||r.key==UINT32_MAX||!r.nonce||r.key!=p[24]||p[25]!=UINT32_MAX||
    (p[17]!=0&&p[17]!=2)||(p[18]&6u)!=6u||(p[18]&0x500u)||
    !o.identity.pool||!o.identity.storage||!o.identity.flags||!o.identity.owner||
    !o.identity.model||o.modelInfo<0x10000||o.descriptor<0x10000||
    o.identity.owner>UINT32_MAX-r.ordinal||o.identity.owner+r.ordinal!=r.key||
    !o.interior||int32_t(o.interior)<=0||o.interior!=p[26]||
    o.room<=0||o.room>127||uint32_t(o.room)!=p[27]||
    !Finite(p[21])||(p[21]&0x80000000u)||!(p[21]&0x7fffffffu)||
    !Finite(p[16])||(p[16]&0x80000000u))return false;
 for(unsigned i:{0u,1u,2u,4u,5u,6u,8u,9u,10u,12u,13u,14u,22u,23u})
  if(!Finite(p[i]))return false;
 return true;
}
inline int UniqueCache(const Cache& c,uint32_t key) noexcept {
 int result=-1;for(unsigned i=0;i<c.size();++i)if(c[i][1]==key){if(result!=-1)return -1;result=int(i);}
 return result;
}
inline bool MatchPacket(const Record& r,const Packet& packet,const Cache& cache,unsigned cell) noexcept {
 if(cell>=8||!Valid(r)||packet[25]!=cell||UniqueCache(cache,r.key)!=int(cell))return false;
 // Original ctor writes -1; audited post-ctor528170 lookup assigns only25.
 for(unsigned i=0;i<packet.size();++i)if(i!=25&&packet[i]!=r.packet[i])return false;
 return true;
}
enum class PublishResult:uint32_t {Changed,Refreshed,Invalid,Busy,Pinned,Ambiguous,Exhausted};
enum class Phase:uint32_t {ReaderLoaded,ReaderPinned,WriterReserved,WriterWritten,WriterPublished};
struct NoHook {void operator()(Phase)const noexcept{}};

// Eight cache rows are lookup hints only. Every authority check follows a full
// immutable copy plus CURRENT external owner/bank/cache/scene validation.
class Store {
 static constexpr uint32_t Writing=0x80000000u;
 static constexpr uint64_t MaximumGeneration=UINT64_MAX>>2;
 struct Bank {std::atomic<uint32_t> pins{},seenFrame{};Record value{};};
 struct Cell {
  std::atomic_flag writer=ATOMIC_FLAG_INIT;
  std::atomic<uint64_t> published{},deniedFrame{};
  uint64_t generation{};std::array<Bank,3> banks{};
 };
 std::array<Cell,8> cells_{};
 static unsigned Index(uint64_t token) noexcept {return unsigned(token&3u)-1u;}
 static bool SameLineage(const Record& a,const Record& b) noexcept {
  return a.key==b.key&&a.ordinal==b.ordinal&&a.owner==b.owner&&a.packet==b.packet;
 }
 static bool Denied(const Cell& c,uint32_t frame) noexcept {
  return c.deniedFrame.load()==((uint64_t(frame)<<1)|1u);
 }
public:
 Store() noexcept=default;
 // A separate constructor permits exhaustive no-wrap tests without billions
 // of writes. Production uses the zero-initialized default constructor.
 explicit Store(uint64_t initialGeneration) noexcept {for(auto& c:cells_)c.generation=initialGeneration;}
 Store(const Store&)=delete;Store& operator=(const Store&)=delete;
 template<class Hook=NoHook>
 PublishResult Publish(unsigned cell,const Record& record,Hook hook={}) noexcept {
  if(cell>=cells_.size()||!Valid(record))return PublishResult::Invalid;
  auto& c=cells_[cell];if(c.writer.test_and_set())return PublishResult::Busy;
  struct Release {Cell& c;~Release(){c.writer.clear();}}release{c};
  const auto old=c.published.load();const unsigned current=old?Index(old):3;
  if(old){
   auto& bank=c.banks[current];const auto seen=bank.seenFrame.load();
   // A delayed/reentrant completion cannot regress the last observation or
   // overwrite a newer ambiguity stamp. Ordinary uint32 frame wrap is valid.
   if(uint32_t(record.ctorFrame-seen)>=0x80000000u)return PublishResult::Invalid;
   if(Denied(c,record.ctorFrame))return PublishResult::Ambiguous;
   if(SameLineage(bank.value,record)){bank.seenFrame.store(record.ctorFrame);return PublishResult::Refreshed;}
   if(bank.value.key==record.key&&seen==record.ctorFrame){
    // A delayed reader of the previous immutable bank must also lose permission.
    c.deniedFrame.store((uint64_t(record.ctorFrame)<<1)|1u);return PublishResult::Ambiguous;
   }
  }
  if(c.generation>=MaximumGeneration)return PublishResult::Exhausted;
  for(unsigned i=0;i<c.banks.size();++i){
   if(i==current)continue;auto& b=c.banks[i];uint32_t expected=0;
   // Reservation closes the delayed-pin race before any plain-POD write.
   if(!b.pins.compare_exchange_strong(expected,Writing))continue;
   hook(Phase::WriterReserved);b.value=record;b.seenFrame.store(record.ctorFrame);
   hook(Phase::WriterWritten);
   const auto token=(++c.generation<<2)|(i+1u);
   b.pins.store(0);c.published.store(token);hook(Phase::WriterPublished);
   return PublishResult::Changed;
  }
  return PublishResult::Pinned;
 }
 template<class Hook=NoHook>
 bool SelectCopy(unsigned cell,uint32_t key,Record& out,uint64_t& token,Hook hook={}) noexcept {
  token=0;out={};if(cell>=cells_.size()||!key)return false;auto& c=cells_[cell];
  for(unsigned attempt=0;attempt<4;++attempt){
   const auto published=c.published.load();if(!published)return false;
   const auto index=Index(published);if(index>=c.banks.size())return false;
   hook(Phase::ReaderLoaded);auto& b=c.banks[index];auto pins=b.pins.load();bool pinned=false;
   for(unsigned retry=0;retry<4&&pins<Writing-1u;++retry)
    if(b.pins.compare_exchange_weak(pins,pins+1u)){pinned=true;break;}
   if(!pinned)continue;
   struct Unpin {Bank& b;~Unpin(){b.pins.fetch_sub(1);}}unpin{b};
   if(c.published.load()!=published)continue;
   hook(Phase::ReaderPinned);
   const auto seen=b.seenFrame.load();
   if(b.value.key!=key||Denied(c,seen))return false;
   out=b.value;out.ctorFrame=seen;token=published;return true;
  }
  return false;
 }
 bool StillCurrent(unsigned cell,uint64_t token,uint32_t seenFrame,uint32_t requestedFrame)const noexcept {
  if(cell>=cells_.size()||!token)return false;const auto& c=cells_[cell];const auto i=Index(token);
  if(i>=3||c.published.load()!=token)return false;
  const auto latest=c.banks[i].seenFrame.load();
  // Refreshing an identical immutable lineage must not flicker the gate. Both
  // observed stamps must still be nonfuture; no refreshed permission is cached.
  return uint32_t(requestedFrame-seenFrame)<0x80000000u&&
   uint32_t(requestedFrame-latest)<0x80000000u&&uint32_t(latest-seenFrame)<0x80000000u&&
   !Denied(c,seenFrame)&&!Denied(c,latest)&&!Denied(c,requestedFrame)&&c.published.load()==token;
 }
 bool StillCurrent(unsigned cell,uint64_t token,uint32_t frame)const noexcept {
  return StillCurrent(cell,token,frame,frame);
 }
};

enum class Domain:uint32_t {Unknown,Native,Private};
struct Context {
 uint32_t frame{},thread{},bank{},count{},index{},multiplicity{};
 bool operator==(const Context&)const=default;
};
struct Snapshot {
 Context context{};Packet packet{};Cache cache{};Owner owner{};
 player_interior345::Witness scene{};Domain domain=Domain::Unknown;
 bool operator==(const Snapshot&)const=default;
};
inline bool Matches(const Record& r,const Snapshot& s,const Packet& expected,unsigned cell,uint32_t frame) noexcept {
 const auto& c=s.context;
 // A completed earlier constructor is only a lookup candidate. Current authority
 // comes from both complete fresh snapshots; queued bank use need not share the
 // producer frame. Reject future/ambiguous half-range stamps, including wrap.
 return uint32_t(frame-r.ctorFrame)<0x80000000u&&c.frame==frame&&c.thread&&c.bank>=0x10000&&c.count&&c.count<=640&&
  c.index<c.count&&c.multiplicity==1&&uint64_t(c.bank)+uint64_t(c.count)*128<=0x100000000ull&&
  s.domain==Domain::Native&&s.packet==expected&&s.owner==r.owner&&
  s.scene.frame==frame&&s.scene.scene==player_interior345::Scene::Interior&&s.scene.player.ped&&
  s.scene.room.index>0&&s.scene.interiorHandle==r.owner.interior&&
  MatchPacket(r,s.packet,s.cache,cell);
}
// Fresh must build its complete snapshot from the authenticated current native
// boundary, including unique-bank-key recount and full owner/cache/scene proof.
// Both callbacks run AFTER the publication pin was released; no lock or positive
// page permission is carried across a native call or borrowed from history.
template<class Fresh>
bool Authorize(Store& store,unsigned cell,uint32_t key,const Packet& expected,uint32_t frame,Fresh&& fresh) noexcept {
 Record record{};uint64_t token{};
 if(!store.SelectCopy(cell,key,record,token)||uint32_t(frame-record.ctorFrame)>=0x80000000u)return false;
 // Both packets are immutable local copies. A non-cache mismatch cannot pass
 // the mandatory later MatchPacket, irrespective of any fresh engine state.
 // Keep25 for the audited native -1 -> current cache-index translation.
 for(unsigned i=0;i<expected.size();++i)if(i!=25&&expected[i]!=record.packet[i])return false;
 Snapshot first{},last{};
 if(!fresh(record,first)||!Matches(record,first,expected,cell,frame)||
    !fresh(record,last)||!Matches(record,last,expected,cell,frame)||first!=last)return false;
 return store.StillCurrent(cell,token,record.ctorFrame,frame);
}
static_assert(sizeof(Packet)==120&&std::is_trivially_copyable_v<Record>);
}
