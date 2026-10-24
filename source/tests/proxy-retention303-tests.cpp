#include "core/ProxyShadowShapes278.hpp"
#include <cassert>
#include <iostream>
using namespace proxy278;
namespace {
Pose At(float x){Pose p{};p[0]=p[5]=p[10]=p[15]=1;p[12]=x;return p;}
std::array<Prop,2> Scene(bool moved=false){
 std::array<Prop,2> p{};
 for(unsigned n=0;n<2;++n){
  const Identity id{0x30000+n*0x320,n,1,0x12000,7,0x30000,0x42000,0x320,20};
  assert(Build(p[n],At(2.f+float(moved?1-n:n)),{-1,-1,0},{1,1,2},0,id,false));
 }
 return p;
}
Light SourceLight(uint32_t key=9){
 Light l{};l.position={0,0,8};l.radius=30;l.key=key;l.source.packet[24]=key;
 l.source.packet[16]=std::bit_cast<uint32_t>(1.f);
 l.source.issuer={0x20000,1,1,0x11000,7,0x20000,0x40000,0x320,20};
 return l;
}
unsigned Choose(Selector& selector,const Light& l,bool moved,uint32_t tick){
 const auto props=Scene(moved);Settings settings;settings.perLight=1;
 const auto result=selector.Select(l,props,{}, {},{},tick,settings);
 assert(result.propCount==1&&result.shapeCount==1);return result.props[0];
}
unsigned Bucket(uint32_t key){
 key^=key>>16;key*=0x7feb352du;key^=key>>15;key*=0x846ca68bu;key^=key>>16;
 return key&255u;
}
}
int main(){
 const auto a=SourceLight();
 // Regression: the previously preferred prop survives rank crossover while
 // this authenticated emitter changes only RGB, intensity or cache slot.
 for(unsigned word:{12u,13u,14u,16u,25u}){
  Selector selector;assert(Choose(selector,a,false,100)==0);
  auto animated=a;animated.source.packet[word]^=1;
  assert(SameRetentionSource279(a.source,animated.source));
  assert(Choose(selector,animated,true,116)==0);
 }
 // Geometry, projection, room, flags, colour alpha and unknown words remain
 // exact; this ranking cache never substitutes for current packet authority.
 for(unsigned word=0;word<32;++word){
  if(word==12||word==13||word==14||word==16||word==25)continue;
  Selector selector;assert(Choose(selector,a,false,100)==0);
  auto changed=a;changed.source.packet[word]^=1;
  assert(!SameRetentionSource279(a.source,changed.source));
  assert(Choose(selector,changed,true,116)==1);
 }
 // Every issuer witness component is significant, including exact generation,
 // pool, slot, model and storage geometry. No recycled issuer inherits a bonus.
 for(unsigned component=0;component<9;++component){
  auto changed=a;auto& id=changed.source.issuer;
  switch(component){case 0:++id.owner;break;case 1:++id.slot;break;
   case 2:++id.generation;break;case 3:++id.pool;break;case 4:++id.model;break;
   case 5:++id.storage;break;case 6:++id.flags;break;case 7:++id.stride;break;
   default:++id.size;break;}
  Selector selector;assert(Choose(selector,a,false,100)==0);
  assert(!SameRetentionSource279(a.source,changed.source));
  assert(Choose(selector,changed,true,116)==1);
 }
 for(unsigned word:{12u,13u,14u,16u,25u}){
  auto unknown=a;unknown.source.issuer={};Selector selector;
  assert(Choose(selector,unknown,false,100)==0);
  auto changed=unknown;changed.source.packet[word]^=1;
  assert(!SameRetentionSource279(unknown.source,changed.source));
  assert(Choose(selector,changed,true,116)==1);
 }
 // Captured synthetic regression: keys9/265 previously shared a direct-mapped
 // cell. Rendering a different source must not evict key9's live retention.
 {
  Selector selector;assert(Choose(selector,a,false,100)==0);
  const auto b=SourceLight(265);assert(Choose(selector,b,true,108)==1);
  assert(Choose(selector,a,true,116)==0);
 }
 // More sources than a bucket's bounded probe set may retain must preserve
 // all incumbent live sources. New unretained sources still get full selection.
 std::array<uint32_t,17> collisions{};unsigned used=0;
 for(uint32_t key=1;used<collisions.size();++key)
  if(Bucket(key)==0)collisions[used++]=key;
 {
  Selector selector;
  for(unsigned i=0;i<16;++i)assert(Choose(selector,SourceLight(collisions[i]),false,100)==0);
  assert(Choose(selector,SourceLight(collisions[16]),false,108)==0);
  for(unsigned i=0;i<16;++i)assert(Choose(selector,SourceLight(collisions[i]),true,116)==0);
  // Overflow was not stored, so it gets a fresh decision instead of borrowing
  // an incumbent's identities. No eligible shadow is removed by saturation.
  assert(Choose(selector,SourceLight(collisions[16]),true,124)==1);
  for(unsigned i=0;i<16;++i)assert(Choose(selector,SourceLight(collisions[i]),true,132)==0);
  // Expired entries can be reused, and the newly retained source then holds.
  assert(Choose(selector,SourceLight(collisions[16]),false,700)==0);
  assert(Choose(selector,SourceLight(collisions[16]),true,716)==0);
 }
 {
  Selector selector;assert(Choose(selector,a,false,100)==0);
  assert(Choose(selector,a,true,600)==1); // Exact expiry boundary.
 }
 {
  Selector selector;assert(Choose(selector,a,false,UINT32_MAX-15)==0);
  assert(Choose(selector,a,true,32)==0); // Short elapsed time across tick wrap.
 }
 std::cout<<"Production retention: authenticated photometry, key collision isolation, full geometry/room/lifetime rejection, unknown issuer strictness and no live eviction on saturation passed.\n";
}
