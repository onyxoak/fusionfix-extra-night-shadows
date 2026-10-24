#include "core/NativeCachedIndoor368.hpp"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <thread>
#include <vector>

using namespace native_cached368;
static unsigned checks;
#define CHECK(value) do {++checks;if(!(value)){std::fprintf(stderr,"line %d: %s\n",__LINE__,#value);std::abort();}}while(false)
static uint32_t F(float value){return std::bit_cast<uint32_t>(value);}
static Record Make(uint32_t sequence=1,uint32_t frame=10){
 Record r{};r.ordinal=9;r.ctorFrame=frame;r.nonce=sequence;
 auto& o=r.owner;o.identity={0x120000,0x25000000,0x130000,0x25000000+sequence*128,sequence,26,4256};
 o.modelInfo=0x210000;o.descriptor=0x220000;o.kind=109;o.interior=12550;o.room=4;o.flags=0xc004085d;
 o.bytes.fill(uint8_t(sequence));o.ownerPose.fill(uint8_t(sequence));o.pose.fill(sequence);
 r.key=o.identity.owner+r.ordinal;r.packet[0]=F(float(sequence%100));r.packet[16]=F(18.f);
 r.packet[17]=0;r.packet[18]=0x67;r.packet[21]=F(3.8f);r.packet[24]=r.key;r.packet[25]=UINT32_MAX;
 r.packet[26]=o.interior;r.packet[27]=uint32_t(o.room);return r;
}
static Snapshot Now(const Record& r,unsigned cell,uint32_t frame){
 Snapshot s{};s.context={frame,77,0x300000,15,4,1};s.packet=r.packet;s.packet[25]=cell;
 s.owner=r.owner;s.cache[cell]={0,r.key};s.domain=Domain::Native;
 s.scene.frame=frame;s.scene.scene=player_interior345::Scene::Interior;
 s.scene.player={0,0x500000,0x600000};s.scene.room={0x700000,0,10};s.scene.interiorHandle=r.owner.interior;
 return s;
}
static bool Accept(Store& store,const Record& r,unsigned cell=3,uint32_t frame=10){
 const auto s=Now(r,cell,frame);return Authorize(store,cell,r.key,s.packet,frame,[&](const Record&,Snapshot& out){out=s;return true;});
}
// Exact pre371 decision, retained only as a differential oracle. The production
// prefilter must change work for impossible packets, never a permission result.
template<class Fresh>
static bool Before371(Store& store,unsigned cell,uint32_t key,const Packet& expected,uint32_t frame,Fresh&& fresh){
 Record record{};uint64_t token{};
 if(!store.SelectCopy(cell,key,record,token)||uint32_t(frame-record.ctorFrame)>=0x80000000u)return false;
 Snapshot first{},last{};
 if(!fresh(record,first)||!Matches(record,first,expected,cell,frame)||
    !fresh(record,last)||!Matches(record,last,expected,cell,frame)||first!=last)return false;
 return store.StillCurrent(cell,token,record.ctorFrame,frame);
}
static void ImmutablePrefilter371(){
 const auto record=Make();Store store;CHECK(store.Publish(3,record)==PublishResult::Changed);
 const auto current=Now(record,3,10);
 for(unsigned word=0;word<30;++word)if(word!=25)for(unsigned bit=0;bit<32;++bit){
  auto changed=current;changed.packet[word]^=uint32_t(1)<<bit;unsigned oldCalls=0,newCalls=0;
  const bool before=Before371(store,3,record.key,changed.packet,10,[&](const Record&,Snapshot& out){++oldCalls;out=changed;return true;});
  const bool after=Authorize(store,3,record.key,changed.packet,10,[&](const Record&,Snapshot& out){++newCalls;out=changed;return true;});
  CHECK(!before&&after==before);CHECK(oldCalls==1);CHECK(newCalls==0);
 }
 // Every legitimate constructor -1 -> cache0..7 assignment remains accepted
 // with BOTH complete fresh snapshots; the omitted word is not permission.
 for(unsigned cell=0;cell<8;++cell){Store translated;CHECK(translated.Publish(cell,record)==PublishResult::Changed);
  const auto s=Now(record,cell,10);unsigned oldCalls=0,newCalls=0;
  CHECK(Before371(translated,cell,record.key,s.packet,10,[&](const Record&,Snapshot& out){++oldCalls;out=s;return true;}));
  CHECK(Authorize(translated,cell,record.key,s.packet,10,[&](const Record&,Snapshot& out){++newCalls;out=s;return true;}));
  CHECK(oldCalls==2&&newCalls==2);
 }
 // Cache-index mismatch still reaches ordinary Fresh/MatchPacket and refuses.
 auto wrongCell=current;wrongCell.packet[25]=2;unsigned calls=0;
 CHECK(!Authorize(store,3,record.key,wrongCell.packet,10,[&](const Record&,Snapshot& out){++calls;out=wrongCell;return true;}));CHECK(calls==1);
 // Original key/frame and first/second Fresh failures retain their work bounds.
 for(unsigned kind=0;kind<4;++kind){unsigned oldCalls=0,newCalls=0;
  const auto key=record.key+uint32_t(kind==0),frame=kind==1?9u:10u;
  auto run=[&](unsigned& n,Snapshot& out){++n;out=current;return kind<2||n!=(kind==2?1u:2u);};
  const bool before=Before371(store,3,key,current.packet,frame,[&](const Record&,Snapshot& out){return run(oldCalls,out);});
  const bool after=Authorize(store,3,key,current.packet,frame,[&](const Record&,Snapshot& out){return run(newCalls,out);});
  CHECK(!before&&before==after);CHECK(oldCalls==newCalls);CHECK(newCalls==(kind<2?0u:kind-1));
 }
 // Replacing the publication during the second Fresh still defeats the final
 // token check; no early positive permission was introduced by this change.
 Store replaced;CHECK(replaced.Publish(3,record)==PublishResult::Changed);calls=0;
 CHECK(!Authorize(replaced,3,record.key,current.packet,10,[&](const Record&,Snapshot& out){out=current;
  if(++calls==2)CHECK(replaced.Publish(3,Make(2,11))==PublishResult::Changed);return true;}));CHECK(calls==2);
}
static void PacketAndFreshness(){
 const auto a=Make();CHECK(Valid(a));Store store;CHECK(!Accept(store,a));
 CHECK(store.Publish(3,a)==PublishResult::Changed);CHECK(Accept(store,a));
 auto s=Now(a,3,10);CHECK(Matches(a,s,s.packet,3,10));
 for(unsigned word=0;word<30;++word){if(word==25)continue;auto changed=s;changed.packet[word]^=1;
  CHECK(!Authorize(store,3,a.key,changed.packet,10,[&](const Record&,Snapshot& out){out=changed;return true;}));}
 auto badCtor=a;badCtor.packet[25]=3;CHECK(!Valid(badCtor));CHECK(store.Publish(3,badCtor)==PublishResult::Invalid);
 auto checkBad=[&](Snapshot changed){CHECK(!Authorize(store,3,a.key,changed.packet,10,[&](const Record&,Snapshot& out){out=changed;return true;}));};
 auto changed=s;changed.packet[25]=2;checkBad(changed);
 changed=s;changed.cache[2][1]=a.key;checkBad(changed);
 changed=s;changed.cache[3][1]++;checkBad(changed);
 changed=s;changed.domain=Domain::Private;checkBad(changed);
 changed=s;changed.domain=Domain::Unknown;checkBad(changed);
 changed=s;changed.context.multiplicity=2;checkBad(changed);
 changed=s;changed.context.thread=0;checkBad(changed);
 changed=s;changed.context.bank=0xffffffc0;checkBad(changed);
 changed=s;changed.context.index=15;checkBad(changed);
 changed=s;changed.context.count=641;checkBad(changed);
 changed=s;changed.scene.scene=player_interior345::Scene::Exterior;checkBad(changed);
 changed=s;changed.scene.scene=player_interior345::Scene::Unknown;checkBad(changed);
 changed=s;changed.scene.interiorHandle++;checkBad(changed);
 changed=s;changed.scene.room.index=0;checkBad(changed);
 changed=s;changed.scene.frame--;checkBad(changed);
 changed=s;changed.scene.player.ped=0;checkBad(changed);
 changed=s;changed.owner.identity.reference++;checkBad(changed);
 changed=s;changed.owner.identity.pool++;checkBad(changed);
 changed=s;changed.owner.identity.storage++;checkBad(changed);
 changed=s;changed.owner.identity.model++;checkBad(changed);
 changed=s;changed.owner.descriptor++;checkBad(changed);
 changed=s;changed.owner.room++;checkBad(changed);
 for(auto& byte:changed.owner.bytes){byte^=1;checkBad(changed);byte^=1;}
 changed=s;for(auto& byte:changed.owner.ownerPose){byte^=1;checkBad(changed);byte^=1;}
 changed=s;for(auto& word:changed.owner.pose){word^=1;checkBad(changed);word^=1;}
 // The second full read catches cache-age churn, a newly duplicated bank key,
 // owner retirement and frame/scene changes after the first successful read.
 for(unsigned mutation=0;mutation<6;++mutation){unsigned calls=0;
  CHECK(!Authorize(store,3,a.key,s.packet,10,[&](const Record&,Snapshot& out){out=s;if(++calls==2){
   if(mutation==0)out.cache[3][0]++;
   if(mutation==1)out.context.multiplicity=2;
   if(mutation==2)out.owner.identity.reference++;
   if(mutation==3)out.context.frame++;
   if(mutation==4)out.scene.room.index++;
   if(mutation==5)out.domain=Domain::Private;
  }return true;}));CHECK(calls==2);
 }
 unsigned calls=0;CHECK(!Authorize(store,3,a.key,s.packet,10,[&](const Record&,Snapshot&){++calls;return false;}));CHECK(calls==1);
 // Earlier completed lineage is a candidate only; every current fact is still
 // re-read. This accommodates queued producer->bank timing without a lease.
 CHECK(Accept(store,a,3,11));CHECK(Accept(store,a,3,100000));CHECK(!Accept(store,a,3,9));
 auto prior=Make(1,UINT32_MAX);Store wrap;CHECK(wrap.Publish(3,prior)==PublishResult::Changed);CHECK(Accept(wrap,prior,3,0));
 auto future=Make(1,11);Store next;CHECK(next.Publish(3,future)==PublishResult::Changed);CHECK(!Accept(next,future,3,10));
 auto illegal=a;illegal.owner.room=128;illegal.packet[27]=128;CHECK(!Valid(illegal));
 illegal=a;illegal.packet[18]|=0x100;CHECK(!Valid(illegal));
 illegal=a;illegal.packet[21]=F(0.f);CHECK(!Valid(illegal));
 illegal=a;illegal.packet[0]=0x7fc00000;CHECK(!Valid(illegal));
}
static void Publication(){
 const auto a=Make(1,10),b=Make(2,11),c=Make(3,12),d=Make(4,13);
 Store store;CHECK(store.Publish(3,a)==PublishResult::Changed);Record out{};uint64_t token{};
 CHECK(store.SelectCopy(3,a.key,out,token));CHECK(out==a);const auto firstToken=token;
 auto refresh=a;refresh.ctorFrame=11;refresh.nonce++;
 CHECK(store.Publish(3,refresh)==PublishResult::Refreshed);CHECK(!store.StillCurrent(3,firstToken,10));
 CHECK(store.SelectCopy(3,a.key,out,token));CHECK(token==firstToken&&out.ctorFrame==11&&out.nonce==a.nonce);
 CHECK(store.StillCurrent(3,token,11,12));
 auto conflict=refresh;conflict.owner.identity.reference++;
 CHECK(store.Publish(3,conflict)==PublishResult::Ambiguous);CHECK(!store.StillCurrent(3,token,11,12));
 auto older=a;older.ctorFrame=9;CHECK(store.Publish(3,older)==PublishResult::Invalid);
 CHECK(!store.SelectCopy(3,a.key,out,token));conflict.ctorFrame=12;
 CHECK(store.Publish(3,conflict)==PublishResult::Changed);CHECK(Accept(store,conflict,3,12));
 Store delayed;CHECK(delayed.Publish(3,a)==PublishResult::Changed);bool once=false;
 CHECK(!delayed.SelectCopy(3,a.key,out,token,[&](Phase phase){if(phase==Phase::ReaderLoaded&&!once){once=true;
  CHECK(delayed.Publish(3,b)==PublishResult::Changed);CHECK(delayed.Publish(3,c)==PublishResult::Changed);}}));
 CHECK(once);CHECK(delayed.SelectCopy(3,c.key,out,token));CHECK(out==c);
 // A pinned old publication remains immutable while both other banks cycle.
 Store pinned;CHECK(pinned.Publish(3,a)==PublishResult::Changed);uint64_t outer{};
 CHECK(pinned.SelectCopy(3,a.key,out,outer,[&](Phase phase){if(phase==Phase::ReaderPinned){
  CHECK(pinned.Publish(3,b)==PublishResult::Changed);Record middle{};uint64_t middleToken{};
  CHECK(pinned.SelectCopy(3,b.key,middle,middleToken,[&](Phase inner){if(inner==Phase::ReaderPinned){
   CHECK(pinned.Publish(3,c)==PublishResult::Changed);CHECK(pinned.Publish(3,d)==PublishResult::Pinned);}}));CHECK(middle==b);
 }}));CHECK(out==a);CHECK(!pinned.StillCurrent(3,outer,10));
 // Reentrant publication is refused without blocking current immutable reads.
 Store nested;CHECK(nested.Publish(3,a)==PublishResult::Changed);bool checked=false;
 CHECK(nested.Publish(3,b,[&](Phase phase){if(phase==Phase::WriterReserved){
  CHECK(nested.Publish(3,c)==PublishResult::Busy);Record old{};uint64_t oldToken{};
  CHECK(nested.SelectCopy(3,a.key,old,oldToken));CHECK(old==a);checked=true;}})==PublishResult::Changed);CHECK(checked);
 Store limit(UINT64_MAX>>2);CHECK(limit.Publish(3,a)==PublishResult::Exhausted);
 // Finite cache cells recycle by native cache identity, rather than filling a
 // monotone citywide table during long play.
 Store city;for(uint32_t i=1;i<=2000;++i){const auto r=Make(i,i);CHECK(city.Publish(i%8,r)==PublishResult::Changed);
  CHECK(city.SelectCopy(i%8,r.key,out,token));CHECK(out==r);}
 // A different publication revokes the local copy even though both external
 // snapshots themselves remain identical. Same-lineage refresh is admissible
 // only while both selected/latest stamps are nonfuture and not ambiguous.
 Store replaced;CHECK(replaced.Publish(3,a)==PublishResult::Changed);auto s=Now(a,3,10);unsigned n=0;
 CHECK(!Authorize(replaced,3,a.key,s.packet,10,[&](const Record&,Snapshot& fresh){fresh=s;
  if(++n==2)CHECK(replaced.Publish(3,b)==PublishResult::Changed);return true;}));
 Store stamped;CHECK(stamped.Publish(3,a)==PublishResult::Changed);s=Now(a,3,11);n=0;
 CHECK(Authorize(stamped,3,a.key,s.packet,11,[&](const Record&,Snapshot& fresh){fresh=s;
  if(++n==2)CHECK(stamped.Publish(3,refresh)==PublishResult::Refreshed);return true;}));
 CHECK(Accept(stamped,refresh,3,11));
 Store futureRefresh;CHECK(futureRefresh.Publish(3,a)==PublishResult::Changed);s=Now(a,3,10);n=0;
 CHECK(!Authorize(futureRefresh,3,a.key,s.packet,10,[&](const Record&,Snapshot& fresh){fresh=s;
  if(++n==2)CHECK(futureRefresh.Publish(3,refresh)==PublishResult::Refreshed);return true;}));
 Store ambiguous;CHECK(ambiguous.Publish(3,a)==PublishResult::Changed);s=Now(a,3,10);n=0;
 auto ambiguousOwner=a;ambiguousOwner.owner.identity.reference++;
 CHECK(!Authorize(ambiguous,3,a.key,s.packet,10,[&](const Record&,Snapshot& fresh){fresh=s;
  if(++n==2)CHECK(ambiguous.Publish(3,ambiguousOwner)==PublishResult::Ambiguous);return true;}));
 Store monotone;auto beforeWrap=Make(1,UINT32_MAX);CHECK(monotone.Publish(3,beforeWrap)==PublishResult::Changed);
 auto afterWrap=beforeWrap;afterWrap.ctorFrame=0;CHECK(monotone.Publish(3,afterWrap)==PublishResult::Refreshed);
 CHECK(monotone.Publish(3,beforeWrap)==PublishResult::Invalid);
 auto halfRange=afterWrap;halfRange.ctorFrame=0x80000000u;CHECK(monotone.Publish(3,halfRange)==PublishResult::Invalid);
}
static void Wait(const std::atomic<unsigned>& value,unsigned target){
 const auto end=std::chrono::steady_clock::now()+std::chrono::seconds(5);
 while(value.load()<target){if(std::chrono::steady_clock::now()>end)std::abort();std::this_thread::yield();}
}
static void DelayedPinRace(){
 Store store;const auto a=Make(1,10),b=Make(2,11),c=Make(3,12);CHECK(store.Publish(3,a)==PublishResult::Changed);
 std::atomic<unsigned> phase{};std::atomic<bool> wronglyCopied{};
 std::thread reader([&]{Record out{};uint64_t token{};bool stopped=false;
  const bool result=store.SelectCopy(3,a.key,out,token,[&](Phase p){if(p==Phase::ReaderLoaded&&!stopped){
   stopped=true;phase.store(1);Wait(phase,2);}});wronglyCopied.store(result);phase.store(3);});
 Wait(phase,1);CHECK(store.Publish(3,b)==PublishResult::Changed);
 CHECK(store.Publish(3,c,[&](Phase p){if(p==Phase::WriterReserved){phase.store(2);Wait(phase,3);}})==PublishResult::Changed);
 reader.join();CHECK(!wronglyCopied.load());
}
static void ConcurrentStress(){
 Store store;const auto first=Make(1,1);CHECK(store.Publish(3,first)==PublishResult::Changed);
 std::atomic<bool> done{},bad{};std::atomic<unsigned> copies{};std::vector<std::thread> readers;
 for(unsigned i=0;i<4;++i)readers.emplace_back([&]{while(!done.load()){
  // Key hints can be stale; only successful complete copies are inspected.
  for(uint32_t seq=1;seq<=128;++seq){const auto expected=Make(seq,seq);Record out{};uint64_t token{};
   if(store.SelectCopy(3,expected.key,out,token)){copies.fetch_add(1);
    if(!Valid(out)||out.owner.identity.reference!=26||out.packet[0]!=F(float(out.nonce%100))||
       out.owner.bytes[0]!=uint8_t(out.nonce)||out.owner.ownerPose[67]!=uint8_t(out.nonce)||
       out.owner.pose[15]!=out.nonce||out.key!=out.owner.identity.owner+9)bad.store(true);}
  }
 }});
 for(uint32_t cycle=0;cycle<80;++cycle)for(uint32_t seq=1;seq<=128;++seq){auto record=Make(seq,cycle*128+seq);
  const auto result=store.Publish(3,record);if(result!=PublishResult::Changed&&result!=PublishResult::Refreshed&&result!=PublishResult::Pinned)bad.store(true);}
 done.store(true);for(auto& reader:readers)reader.join();CHECK(!bad.load());CHECK(copies.load()>0);
}
int main(){ImmutablePrefilter371();PacketAndFreshness();Publication();DelayedPinRace();ConcurrentStress();
 std::printf("native-cached368: %u checks passed\n",checks);}
