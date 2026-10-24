#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <array>
#include <atomic>
#include <cassert>
#include <cstring>
#include <functional>
#include <map>
#include <vector>
#include <iostream>
#include "core/PlayerInterior345.hpp"
#include "core/PlayerInteriorBinding345.hpp"
#include "PlayerInteriorFixture345.hpp"
#include "core/ShadowFloatingPointState.hpp"
namespace fixture345 {
constexpr uint32_t frameAt=0x10000,indexAt=0x10010,infos=0x10100,pedGlobal=0x10200,interiorGlobal=0x10210,
 info=0x20000,pedRoot=0x30000,interiorRoot=0x30100,ped=0x40000,interior=0x90000,pedFlags=0xa0000,interiorFlags=0xa1000;
std::map<uint64_t,std::vector<uint8_t>> memory;unsigned reads{};std::function<void(uint64_t,unsigned)> observe;
void Bytes(uint64_t at,size_t n){memory[at]=std::vector<uint8_t>(n);}
template<class T>void Put(uint64_t at,const T& value){for(auto& [base,b]:memory)if(at>=base&&at+sizeof(T)<=base+b.size()){
 std::memcpy(b.data()+at-base,&value,sizeof(value));return;}assert(false);}
bool Read(uint64_t at,void* out,size_t n) noexcept {
 ++reads;SetLastError(999);_mm_setcsr(_mm_getcsr()|0x2000);
 if(observe)observe(at,reads);
 for(const auto& [base,b]:memory)if(at>=base&&at+n<=base+b.size()){std::memcpy(out,b.data()+at-base,n);return true;}
 return false;
}
player_interior345::Inputs input{frameAt,indexAt,infos,pedGlobal,interiorGlobal};
void Reset(){
 memory.clear();reads=0;observe={};Bytes(0x10000,0x300);Bytes(info,0x59c);Bytes(pedRoot,24);Bytes(interiorRoot,24);
 Bytes(ped,0xbc);Bytes(interior,0x50);Bytes(pedFlags,120);Bytes(interiorFlags,1000);
 Put(frameAt,uint32_t(100));Put(indexAt,uint32_t(0));Put(infos,info);Put(uint64_t(info)+0x598,ped);Put(pedGlobal,pedRoot);Put(interiorGlobal,interiorRoot);
 Put(pedRoot,player_interior345::Header{ped,pedFlags,120,0xef0,4,30});
 // Reproduce the observed hospital interior slot663/gen2 without capturing
 // any proprietary model/room payload or using a hardcoded hospital predicate.
 Put(interiorRoot,player_interior345::Header{interior-663u*0x160u,interiorFlags,1000,0x160,31,42});
 Put(pedFlags,uint8_t(2));Put(interiorFlags+663,uint8_t(2));Put(ped+0x28,uint32_t(3<<6));Put(ped+0x2e,uint16_t(7));
 Put(interior+0x2e,uint16_t(4369));Put(ped+0xb0,player_interior345::Room{interior,ped,4});
}
}
namespace ModelEffectObserver {struct LastErrorScope{DWORD error=GetLastError();~LastErrorScope(){SetLastError(error);}};}
namespace traffic_signal::fresh_page {struct Operation44{static inline unsigned entries{};explicit Operation44(unsigned) noexcept{++entries;}};}
namespace immediate_region33 {struct Scope{static inline unsigned entries{};Scope()noexcept{++entries;}~Scope()noexcept{}};}
namespace Liberty20 {bool Copy(uintptr_t at,void* out,size_t n) noexcept{return fixture345::Read(at,out,n);}}
std::atomic<bool> addonActive{true};
namespace PlayerShadowAllocation {std::atomic<bool> unsupportedThread{false};std::atomic<uint32_t> ownerThread{};bool Enabled(){return true;}}
#define PLAYER_INTERIOR345_CALLBACK_TEST
#include "PlayerInterior345Runtime.inc"
using namespace fixture345;
static void RuntimeReset(){Reset();PlayerInterior345::inputs=input;PlayerInterior345::requested=true;PlayerInterior345::prepared=true;
 PlayerInterior345::lock.clear();PlayerInterior345::valid=PlayerInterior345::seenFrame=false;PlayerInterior345::cached={};
 PlayerInterior345::captures=PlayerInterior345::refused=0;addonActive=true;PlayerShadowAllocation::unsupportedThread=false;
 PlayerShadowAllocation::ownerThread=GetCurrentThreadId();}
int main(){
 using namespace player_interior345;Witness w{};
 // Replay the actual relocated native-body capture rather than accepting
 // a matching filename/version. Any changed byte in an authenticated body,
 // wrong relocation base/frame or incomplete image fails closed.
 auto image=NativeImage();Inputs bound{};constexpr uint32_t capturedBase=9895936;
 assert(Bind(image,capturedBase,capturedBase+0xd73604,bound)&&bound.playerIndex==capturedBase+0xc36f14&&
  bound.playerInfoArray==capturedBase+0xda8808&&bound.pedPool==capturedBase+0x14b6f1c&&bound.interiorPool==capturedBase+0xefb214);
 for(const auto [at,n]:std::array<std::pair<unsigned,unsigned>,6>{{{0x53f050,31},{0x7a71f0,61},{0x7a7270,62},{0x5e00d0,26},{0x5d38a0,30},{0xb7110,13}}})
  for(unsigned off=0;off<n;++off){image[at+off]^=1;assert(!Bind(image,capturedBase,capturedBase+0xd73604,bound)&&!bound.frame);image[at+off]^=1;}
 assert(!Bind(image,capturedBase+1,capturedBase+0xd73604,bound));
 assert(!Bind(image,capturedBase,capturedBase+0xd73608,bound));
 assert(!Bind(std::span<const uint8_t>(image.data(),0x800000),capturedBase,capturedBase+0xd73604,bound));
 image.clear();image.shrink_to_fit();
 Reset();assert(Capture(Read,input,w)&&w.scene==Scene::Interior&&w.frame==100&&w.player.ped==ped&&w.room.index==4&&
  w.interior.slot==663&&w.interior.generation==2&&w.interiorHandle==169730&&w.interiorModel==4369);
 Reset();Put(ped+0xb0,Room{});assert(Capture(Read,input,w)&&w.scene==Scene::Exterior&&!w.interiorHandle);
 // All eight coherent current41536 exterior captures use null interior and
 // native room sentinel-1; it must not require an interior pool read.
 Reset();Put(ped+0xb0,Room{0,ped,-1});memory.erase(interiorRoot);memory.erase(interior);
 assert(Capture(Read,input,w)&&w.scene==Scene::Exterior&&w.room.index==-1&&!w.interiorHandle);
 for(auto room:std::array<Room,4>{{{0,ped,4},{interior,ped,0},{interior,ped,-1},{0,ped,-2}}}){
  Reset();Put(ped+0xb0,room);assert(Capture(Read,input,w)&&w.scene==Scene::Unknown&&!w.interiorHandle);}
 for(unsigned bad=0;bad<14;++bad){
  Reset();
  if(bad==0)Put(indexAt,UINT32_MAX);
  if(bad==1)Put(indexAt,uint32_t(32));
  if(bad==2)Put(info+0x598,uint32_t(ped+1));
  if(bad==3)Put(pedFlags,uint8_t(0x82));
  if(bad==4)Put(interiorFlags+663,uint8_t(0x82));
  if(bad==5)Put(pedRoot+8,int32_t(0));
  if(bad==6)Put(interiorRoot+8,int32_t(663));
  if(bad==7)Put(interiorRoot+12,int32_t(0));
  if(bad==8)Put(ped+0x28,uint32_t(4<<6));
  if(bad==9)Put(ped+0x2e,UINT16_MAX);
  if(bad==10)Put(interior+0x2e,UINT16_MAX);
  if(bad==11)Put(pedRoot,uint32_t(0xffff0000));
  if(bad==12)Put(pedGlobal,uint32_t(0));
  if(bad==13)Put(interiorGlobal,uint32_t(0));
  w.frame=999;assert(!Capture(Read,input,w)&&w==Witness{});
 }
 // Mutate a current lifetime, native field or frame after its initial read.
 for(unsigned changed=0;changed<9;++changed){
  Reset();bool changedOnce=false;
  observe=[&](uint64_t at,unsigned){if(changedOnce||at!=interior+0x2e)return;changedOnce=true;
   if(changed==0)Put(frameAt,uint32_t(101));
   if(changed==1)Put(pedFlags,uint8_t(3));
   if(changed==2)Put(interiorFlags+663,uint8_t(3));
   if(changed==3)Put(ped+0xb8,int32_t(5));
   if(changed==4)Put(info+0x598,uint32_t(ped+0xef0));
   if(changed==5)Put(pedRoot+20,int32_t(31));
   if(changed==6)Put(interiorRoot+20,int32_t(43));
   if(changed==7)Put(ped+0x2e,uint16_t(8));
   if(changed==8)Put(ped+0x28,uint32_t((3<<6)|1));};
  assert(!Capture(Read,input,w)&&w==Witness{}&&changedOnce);
 }
 // Fail any individual copy: no partial witness or stale previous-room result.
 Reset();assert(Capture(Read,input,w));const unsigned count=reads;
 for(unsigned failure=1;failure<=count;++failure){Reset();unsigned n=0;
  const auto failing=[&](uint64_t at,void* out,size_t bytes) noexcept {return ++n!=failure&&Read(at,out,bytes);};
  assert(!Capture(failing,input,w)&&w==Witness{});}
 // Actual boundary/cache callbacks: disabled means zero memory reads, no
 // foreign owner, once-per-frame only, and query never reads native memory.
 RuntimeReset();PlayerInterior345::requested=false;PlayerInterior345::CaptureSelectionBoundary();assert(!reads);
 PlayerInterior345::requested=true;PlayerInterior345::CaptureAtBoundary(GetCurrentThreadId()+1,100);assert(!reads);
 PlayerInterior345::CaptureSelectionBoundary();assert(PlayerInterior345::captures==1);const auto capturedReads=reads;
 assert(PlayerInterior345::TryCurrent(100,w)&&w.interiorHandle==169730&&reads==capturedReads);
 const auto operations=traffic_signal::fresh_page::Operation44::entries,regions=immediate_region33::Scope::entries;
 for(unsigned i=0;i<100;++i)PlayerInterior345::CaptureAtBoundary(GetCurrentThreadId(),100);
 assert(reads==capturedReads&&traffic_signal::fresh_page::Operation44::entries==operations&&immediate_region33::Scope::entries==regions);
 addonActive=false;assert(!PlayerInterior345::TryCurrent(100,w)&&w==Witness{}&&reads==capturedReads);addonActive=true;
 PlayerInterior345::CaptureSelectionBoundary();assert(PlayerInterior345::captures==1); // boundary frame copy only; no recapture
 assert(!PlayerInterior345::TryCurrent(101,w)&&w==Witness{});
 Put(frameAt,uint32_t(101));Put(interiorFlags+663,uint8_t(0x82));PlayerInterior345::CaptureSelectionBoundary();
 assert(!PlayerInterior345::TryCurrent(101,w)&&PlayerInterior345::refused==1);
 // Restore a valid generation on a subsequent frame; old scene/handle is not replayed.
 Put(frameAt,uint32_t(102));Put(interiorFlags+663,uint8_t(3));PlayerInterior345::CaptureSelectionBoundary();
 assert(PlayerInterior345::TryCurrent(102,w)&&w.interiorHandle==169731);
 RuntimeReset();alignas(16) unsigned char before[512]{},after[512]{};
 __asm fninit
 __asm fld1
 _mm_setcsr(0x5f80);SetLastError(345);_fxsave(before);PlayerInterior345::CaptureSelectionBoundary();_fxsave(after);
 assert(!std::memcmp(before,after,160)&&GetLastError()==345&&PlayerInterior345::captures==1);
 __asm fninit
 _mm_setcsr(0x1f80);
 std::cout<<"PASS345 native-backed player/interior identity, slot663/gen2 handle169730, unknown transitions, full copy-failure coverage, current generation/frame cache and FP/LastError\n";
 return 0;
}
