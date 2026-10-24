#define NOMINMAX
#include "core/ProxyCapture278.hpp"
#include <cassert>
#include <cstring>
#include <iostream>
#include <memory>
using namespace proxy278;
namespace {
Light Lamp(uint32_t key=9){Light l{};l.position={0,0,8};l.radius=30;l.key=key;l.source.packet[24]=key;
 l.source.issuer={0x80000,1,1,0x10000,7,0x80000,0x90000,0x320,20};return l;}
std::array<Ped,5> Scene(bool crossed=false){std::array<Ped,5> p{};
 for(unsigned n=0;n<5;++n)p[n]={{2.f+float(n),0,1},{0x20000+n*0x400,n,1,0x11000,7,0x20000,0x41000,0x400,20}};
 p[4].position.x=crossed?4.95f:5.05f;return p;}
bool Has(const Selection& s,const auto& p,unsigned slot){for(unsigned n=0;n<s.pedCount;++n)if(p[s.peds[n]].id.slot==slot)return true;return false;}
Selection Select(Selector& s,const Light& l,bool crossed,uint32_t tick){const auto p=Scene(crossed);return s.Select(l,{},p,{}, {},tick);}
unsigned Bucket(uint32_t key){key^=key>>16;key*=0x7feb352du;key^=key>>15;key*=0x846ca68bu;key^=key>>16;return key&255u;}
void Initial(Selector& s,const Light& l,uint32_t tick=100){const auto p=Scene();const auto chosen=Select(s,l,false,tick);assert(chosen.pedCount==4);
 for(unsigned n=0;n<4;++n)assert(chosen.peds[n]==n);assert(!Has(chosen,p,4));}
}
int main(int argc,char** argv){
 const auto l=Lamp();
 if(argc==2&&std::strcmp(argv[1],"--expect-baseline-churn")==0){
  auto s=std::make_unique<Selector>();Initial(*s,l);const auto p=Scene(true);const auto next=Select(*s,l,true,116);
  assert(Has(next,p,4)&&!Has(next,p,3));std::cout<<"Actual332 selector drops incumbent on near-tie rank crossing.\n";return 0;
 }
 // Reproduce the actual nearest-four discontinuity, then prove current-only
 // hysteresis retains that fourth identity across a tiny rank crossing.
 {auto s=std::make_unique<Selector>();Initial(*s,l);const auto p=Scene(true);const auto next=Select(*s,l,true,116);
  assert(next.pedCount==4&&Has(next,p,3)&&!Has(next,p,4));
  auto fresh=std::make_unique<Selector>();const auto nearest=fresh->Select(l,{},p,{}, {},116);
  assert(nearest.pedCount==4&&!Has(nearest,p,3)&&Has(nearest,p,4));
  assert(nearest.peds[0]==0&&nearest.peds[1]==1&&nearest.peds[2]==2&&nearest.peds[3]==4);
 }
 // A clearly better current entrant replaces the held boundary identity.
 {auto s=std::make_unique<Selector>();Initial(*s,l);auto p=Scene(true);p[4].position.x=1;
  const auto next=s->Select(l,{},p,{}, {},116);assert(Has(next,p,4)&&!Has(next,p,3)&&next.pedCount==4);}
 // Every new source/projection/room word must drop the bonus; authenticated
 // RGB/intensity/cache changes retain only ranking, never old light packets.
 for(unsigned word=0;word<32;++word){auto s=std::make_unique<Selector>();Initial(*s,l);auto other=l;other.source.packet[word]^=1;
  const auto p=Scene(true);const auto next=s->Select(other,{},p,{}, {},116);
  const bool photometry=word==12||word==13||word==14||word==16||word==25;
  assert(Has(next,p,3)==photometry&&Has(next,p,4)!=photometry);}
 {auto s=std::make_unique<Selector>();auto unknown=l;unknown.source.issuer={};Initial(*s,unknown);unknown.source.packet[16]^=1;
  const auto p=Scene(true);const auto next=s->Select(unknown,{},p,{}, {},116);assert(!Has(next,p,3)&&Has(next,p,4));}
 {auto s=std::make_unique<Selector>();Initial(*s,l);auto other=l;++other.source.issuer.generation;
  const auto p=Scene(true);const auto next=s->Select(other,{},p,{}, {},116);assert(!Has(next,p,3)&&Has(next,p,4));}
 {auto s=std::make_unique<Selector>();Initial(*s,l);auto other=Lamp(10);
  const auto p=Scene(true);const auto next=s->Select(other,{},p,{}, {},116);assert(!Has(next,p,3)&&Has(next,p,4));}
 {auto s=std::make_unique<Selector>();Initial(*s,l);const auto p=Scene(true);const auto next=Select(*s,l,true,600);
  assert(!Has(next,p,3)&&Has(next,p,4));}
 {auto s=std::make_unique<Selector>();Initial(*s,l,UINT32_MAX-15);const auto p=Scene(true);const auto next=Select(*s,l,true,32);
  assert(Has(next,p,3)&&!Has(next,p,4));}
 // Recycled/currently invalid/missing/outside/cone-rejected people never gain
 // authority from the old identities; mapped native coverage remains a veto.
 for(unsigned change=0;change<6;++change){auto s=std::make_unique<Selector>();Initial(*s,l);auto p=Scene(true);auto source=l;
  if(change==0)++p[3].id.generation;if(change==1)p[3].id.generation=0x80;
  if(change==2)p[3].position.x=1000;if(change==3)p[3].position={0,0,1};
  if(change==4){source.type=2;source.direction={0,0,-1};source.outer=.999f;}
  if(change==5)source.mapped=true;
  const auto next=s->Select(source,{},p,{}, {},116);
  if(change<4)assert(!Has(next,p,3)&&Has(next,p,4)&&next.pedCount==4);
  else if(change==4)assert(!Has(next,p,3)&&!Has(next,p,4)&&next.pedCount<=4);
  else assert(!next.pedCount);
 }
 {auto s=std::make_unique<Selector>();Initial(*s,l);auto p=Scene(true);std::array<Ped,4> remaining{p[0],p[1],p[2],p[4]};
  const auto next=s->Select(l,{},remaining,{}, {},116);assert(next.pedCount==4&&!Has(next,remaining,3)&&Has(next,remaining,4));}
 {auto s=std::make_unique<Selector>();Initial(*s,l);auto mapped=l;mapped.mapped=true;assert(!Select(*s,mapped,true,116).pedCount);
  const auto p=Scene(true);const auto next=Select(*s,l,true,132);assert(!Has(next,p,3)&&Has(next,p,4));}
 // Array reorder retains lifetime identity, not yesterday's index. Upload
 // copies the CURRENT positions of the selected peds, never previous poses.
 {auto s=std::make_unique<Selector>();Initial(*s,l);auto p=Scene(true);p[3].position.x=5.01f;std::reverse(p.begin(),p.end());
  const auto next=s->Select(l,{},p,{}, {},116);assert(next.pedCount==4&&Has(next,p,3)&&!Has(next,p,4));
  Snapshot snapshot{};snapshot.pedCount=unsigned(p.size());std::copy(p.begin(),p.end(),snapshot.peds.begin());Upload output{};
  assert(MakeUpload(snapshot,next,{}, {},output));
  for(unsigned n=0;n<next.pedCount;++n){const auto& now=p[next.peds[n]].position;
   assert(output.rows[n][0]==now.x&&output.rows[n][1]==now.y&&output.rows[n][2]==now.z-1.f);}
 }
 // Cached lights preserve existing eligibility. Retention does not turn an
 // allocated native map into absence proof, and never creates fifth capsules.
 {auto s=std::make_unique<Selector>();Initial(*s,l);auto cached=l;cached.cached=true;const auto p=Scene(true);
  const auto next=s->Select(cached,{},p,{}, {},116);assert(next.pedCount==4&&Has(next,p,3));}
 // Same bounded16-probe collision table: saturation cannot evict live
 // incumbents, borrow another source's identities or remove eligible peds.
 std::array<uint32_t,17> collisions{};unsigned used=0;
 for(uint32_t key=1;used<collisions.size();++key)if(Bucket(key)==0)collisions[used++]=key;
 {auto s=std::make_unique<Selector>();for(unsigned n=0;n<16;++n)Initial(*s,Lamp(collisions[n]));
  Initial(*s,Lamp(collisions[16]),108);const auto p=Scene(true);
  for(unsigned n=0;n<16;++n){const auto next=Select(*s,Lamp(collisions[n]),true,116);assert(Has(next,p,3)&&!Has(next,p,4));}
  const auto overflow=Select(*s,Lamp(collisions[16]),true,124);assert(!Has(overflow,p,3)&&Has(overflow,p,4)&&overflow.pedCount==4);
  Initial(*s,Lamp(collisions[16]),700);const auto after=Select(*s,Lamp(collisions[16]),true,716);assert(Has(after,p,3)&&!Has(after,p,4));
 }
 std::cout<<"Actual selector ped retention: near ties stable, clearly better entrant, fresh-source rank order, generation/projection/expiry isolation, native-map precedence, collision bound and current-only uploads passed.\n";
}
