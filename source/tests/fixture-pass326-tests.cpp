#define main fixture_regression244_main
#include "fixture-shadow244-tests.cpp"
#undef main
#include <thread>
using namespace test244;
bool changeFrame327{},changeDeferred327{};
bool TraceRead327(uintptr_t a,void* out,size_t n) noexcept {
 const bool ok=test244::Read(a,out,n);
 if(ok&&a==test244::game+0xD9F100+0xC0&&n==64){
  if(changeFrame327){changeFrame327=false;++test244::frame;test244::Put(0x70000,test244::frame);}
  if(changeDeferred327){changeDeferred327=false;test244::Put(test244::game+0x1193312,uint8_t(1));}
 }
 return ok;
}
int main(){
 assert(fixture_regression244_main()==0);
 namespace ft=fixture_trace326;
 static std::atomic<bool> lease{false};ft::lease.store(&lease);
 const auto run=[&](bool tracing,unsigned fail){Reset();Publish();lease=tracing;frames326=reads326=matches326=0;
  FixtureShadow244::Observe(64,1,4,true);fault=fail==1;if(fail==2)memory.at(0x60000)[0]=1;const auto result=FixtureShadow244::Exclude(64,0x10000,1);
  return std::array<uint32_t,4>{frames326,reads326,matches326,uint32_t(result)};};
 const auto quiet=run(false,false);assert(quiet[3]);const auto enabled=run(true,false);assert(quiet==enabled);
 const auto quietFailure=run(false,true);const auto enabledFailure=run(true,true);assert(quietFailure==enabledFailure&&!quietFailure[3]);
 const auto quietFresh=run(false,2);const auto enabledFresh=run(true,2);assert(quietFresh==enabledFresh&&!quietFresh[3]);
 // Diagnostic lookup uses exactly the existing compared frame, and stale
 // numeric hints cannot authorize a record from the prior frame.
 Reset();Publish();lease=true;++frame;frames326=reads326=matches326=0;
 FixtureShadow244::Observe(64,1,4,true);assert(frames326==1&&!reads326&&!matches326);
 auto n=ft::published.load();auto e=ft::ring[(n-1)%512].event;
 assert(e.reason==uint32_t(ft::Reason::FindMiss)&&e.lookupFrame==frame&&e.hintFrame==frame-1&&e.hintOwner==0x10000&&!e.selectedOwner);
 // Unrelated per-entity keys must not overwrite the useful Observe result.
 const auto kept=ft::published.load(),filtered=ft::filtered.load();
 for(unsigned i=0;i<10000;++i)FixtureShadow244::Exclude(999,0x30000,1);
 assert(ft::published==kept&&ft::filtered==filtered+10000);
 // Initial rejection preserves short-circuit authority query count.
 frames326=reads326=matches326=0;FixtureShadow244::Exclude(65,0x10000,1);assert(!frames326&&!reads326&&!matches326);
 // A real Find miss also retains Observe and just one own-key failure.
 Reset();Publish();++frame;
 {ft::Scope missing(7);FixtureShadow244::Observe(64,1,4,true);const auto observed=ft::published.load();
  for(unsigned i=0;i<10000;++i)assert(!FixtureShadow244::Exclude(64,0x10000+i*4,1));
  assert(ft::published==observed+1&&ft::ring[(observed-1)%512].version==observed*2);
  assert(ft::ring[(observed-1)%512].event.reason==uint32_t(ft::Reason::FindMiss));}
 // Nested pass scopes trace the existing selected-state loss; they restore
 // diagnostic nesting only and do not repair or change fixture selection.
 Reset();Publish();uint64_t outer{};
 {ft::Scope pass(7);outer=ft::pass;assert(ft::depth==1);FixtureShadow244::Observe(64,1,4,true);
  {ft::Scope nested(7);assert(ft::depth==2&&ft::pass!=outer);FixtureShadow244::Observe(0,0,0,false);}
  assert(ft::depth==1&&ft::pass==outer&&ft::observedKey==64);
  const auto count=ft::published.load();assert(!FixtureShadow244::Exclude(64,0x10000,1));
  assert(ft::published==count+1);const auto lost=ft::ring[count%512].event;
  for(unsigned i=0;i<10000;++i)assert(!FixtureShadow244::Exclude(64,0x10000+i*4,1));
  assert(ft::published==count+1); // One actual own-key witness per Scope.
  assert(lost.reason==uint32_t(ft::Reason::Key)&&lost.key==64&&lost.pass==outer&&lost.depth==1);}
 assert(ft::depth==0&&ft::pass==0);
 auto before=ft::published.load();for(unsigned i=0;i<1100;++i){ft::Event x{};x.key=i;ft::Push(x);}
 n=ft::published.load();assert(n==before+1100&&ft::ring[(n-1)%512].version==n*2&&ft::ring[(n-1)%512].event.key==1099);
 const auto dropped=ft::drops.load();ft::writing.test_and_set();ft::Push({});ft::writing.clear();assert(ft::drops==dropped+1&&ft::published==n);
 lease=false;const auto passCount=ft::passes.load();{ft::Scope off(7);ft::Push({});}assert(ft::published==n&&ft::passes==passCount&&!ft::depth);
 // Lease-only numeric metadata includes native slot0 without granting
 // functional exclusion authority. Unknown slots/read failures stay labelled.
 lease=true;Reset();ft::reader327.store(TraceRead327);ft::game327.store(game);ft::frame327.store(0x70000);ft::deferred327.store(game+0x1193312);Put(game+0x1193312,uint8_t(0));
 Put(0x70000,frame);const uintptr_t renderPass=0x90000;Put(renderPass+0x938,uint32_t(5));Put(renderPass+0x940,uint32_t(0));
 std::array<uint8_t,64> row{};const auto word=[&](unsigned at,uint32_t v){std::memcpy(row.data()+at,&v,4);};
 word(0,0x42ee0000);word(4,0x44550000);word(8,0x41b60000);word(0x20,0x41a00000);word(0x30,3);word(0x38,640389604);word(0x3c,3);row[0x2d]=1;
 Put(game+0xD9F100+0xC0,row);FixtureShadow244::selected.key=123;
 auto start=ft::published.load();{ft::Scope pass(7,renderPass);assert(FixtureShadow244::selected.key==123);}
 auto raw=ft::ring[start%512].event;assert(raw.phase==uint32_t(ft::Phase::Enter)&&raw.rawSlot==0&&raw.rawKind==3&&raw.rawKey==640389604&&raw.rawCache==3&&raw.rawActive==1&&raw.metaStatus==383&&raw.rawFrameBefore==frame&&raw.rawFrameAfter==frame&&raw.rawX==0x42ee0000&&raw.rawRadius==0x41a00000);
 Put(game+0x1193312,uint8_t(1));start=ft::published.load();{ft::Scope pass(7,renderPass);}raw=ft::ring[start%512].event;assert(raw.metaStatus==1023);
 Put(game+0x1193312,uint8_t(0));
 changeFrame327=true;start=ft::published.load();{ft::Scope pass(7,renderPass);}raw=ft::ring[start%512].event;
 assert(!(raw.metaStatus&32)&&(raw.metaStatus&16)&&raw.rawFrameBefore+1==raw.rawFrameAfter);
 changeDeferred327=true;start=ft::published.load();{ft::Scope pass(7,renderPass);}raw=ft::ring[start%512].event;
 assert(!(raw.metaStatus&32)&&(raw.metaStatus&64)&&(raw.metaStatus&256)&&!(raw.metaStatus&128)&&(raw.metaStatus&512));
 Put(game+0x1193312,uint8_t(0));
 Put(renderPass+0x940,uint32_t(8));start=ft::published.load();reads326=0;{ft::Scope pass(7,renderPass);}raw=ft::ring[start%512].event;assert(raw.metaStatus==67&&raw.rawSlot==8&&reads326==4);
 fault=true;start=ft::published.load();{ft::Scope pass(7,renderPass);}raw=ft::ring[start%512].event;assert(raw.metaStatus==1);fault=false;
 lease=false;reads326=0;{ft::Scope off(7,renderPass);}assert(!reads326);
 std::cout<<"PASS327 bounded512 ring, own-key witness saturation, raw slot0 metadata/no admission, unknown/fault/OFF reads and identical authority query counts.\n";
}
