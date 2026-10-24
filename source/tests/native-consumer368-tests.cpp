#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <cstdio>
#include "core/standalone-game-abi.hpp"
#include "DualIssuedKeys127.hpp"
namespace TailLight20 {bool Contains(uint32_t key)noexcept{return key>=0x500000&&key<0x510000;}}
namespace Liberty20 {alignas(64) uint8_t keyStorage[128]{};dual_keys127::PublishedKeys<2> publishedKeys127;}
namespace Fixture368 {
bool oldAccept{},nativeAccept{};unsigned oldCalls{},nativeCalls{};
const rage::CLightSource* observed{};unsigned index{};rage::CLightSource* bank{};uint32_t count{},frame{};
void Observe(const rage::CLightSource& l,unsigned i,rage::CLightSource* b,uint32_t n,uint32_t f)noexcept{
 observed=&l;index=i;bank=b;count=n;frame=f;
}
}
bool VisibleReceiverSource133(const rage::CLightSource& l,unsigned i,rage::CLightSource* b,uint32_t n,uint32_t f)noexcept{
 ++Fixture368::oldCalls;Fixture368::Observe(l,i,b,n,f);return Fixture368::oldAccept;
}
namespace NativeCachedIndoor368 {
bool Source(const rage::CLightSource& l,unsigned i,rage::CLightSource* b,uint32_t n,uint32_t f)noexcept{
 ++Fixture368::nativeCalls;Fixture368::Observe(l,i,b,n,f);return Fixture368::nativeAccept;
}
}
#include "native-consumer368-extracted.inc"
int main(){
 using namespace Fixture368;
 std::array<rage::CLightSource,2> sources{};auto& light=sources[1];
 const auto reset=[&]{oldAccept=nativeAccept=false;oldCalls=nativeCalls=0;observed=nullptr;
  light={};light.mCastShadows=642854336;light.mFlags=0x6f;light.mType=rage::LT_POINT;};
 const auto invoke=[&]{return VisibleConsumerSource368(light,1,sources.data(),2,19);};
 reset();const auto before=light;assert(!invoke()&&oldCalls==1&&nativeCalls==1);
 assert(observed==&light&&index==1&&bank==sources.data()&&count==2&&frame==19);
 assert(!std::memcmp(&before,&light,sizeof(light)));
 reset();oldAccept=true;assert(invoke()&&oldCalls==1&&nativeCalls==0);
 reset();nativeAccept=true;assert(invoke()&&oldCalls==1&&nativeCalls==1);
 assert(observed==&light&&index==1&&bank==sources.data()&&count==2&&frame==19);
 // Existing model/traffic/private projection successes never visit the new
 // native family. Their actual old predicate remains separately extracted.
 for(uint32_t key:{0x400000u,0x600000u,0x700000u}){
  reset();light.mCastShadows=int32_t(key);oldAccept=true;assert(invoke()&&nativeCalls==0);
 }
 for(uint32_t flags:{0x104u,0x400u,0x500u,0x504u,0x564u}){
  reset();oldAccept=nativeAccept=true;light.mFlags=flags;assert(!invoke()&&oldCalls==0&&nativeCalls==0);
 }
 for(uint32_t key:{0u,0x500000u,0x500001u,0x50ffffu}){
  reset();oldAccept=nativeAccept=true;light.mCastShadows=int32_t(key);assert(!invoke()&&oldCalls==0&&nativeCalls==0);
 }
 const auto base=uint32_t(reinterpret_cast<uintptr_t>(Liberty20::keyStorage));
 assert(Liberty20::publishedKeys127.PublishPair(base,{base,base+64}));
 for(uint32_t key:{base,base+64}){
  reset();oldAccept=nativeAccept=true;light.mCastShadows=int32_t(key);assert(!invoke()&&oldCalls==0&&nativeCalls==0);
 }
 reset();oldAccept=nativeAccept=true;
 assert(!VisibleConsumerSource368(light,0,sources.data(),2,19));
 assert(!VisibleConsumerSource368(light,1,nullptr,2,19));
 assert(!VisibleConsumerSource368(light,1,sources.data(),1,19));
 assert(!VisibleConsumerSource368(light,1,sources.data(),641,19));
 assert(!VisibleConsumerSource368(light,0,sources.data(),0,19));
 assert(oldCalls==0&&nativeCalls==0);
 puts("PASS368 actual consumer wrapper: conservative defaults; native/original forwarding; original shortcircuit; bank/index/address,500,tail,dual exclusions; no packet mutation.");
}
