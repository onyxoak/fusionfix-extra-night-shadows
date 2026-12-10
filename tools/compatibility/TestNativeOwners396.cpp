// Execute the official native exclusion/slot readers in owned fixture memory.
// No module loading, game access, injection or initialization calls.
#define NOMINMAX
#include "../../source/standalone-pe.hpp"
#include "../../source/FusionNativeOwners396.hpp"
#include <cassert>
#include <iostream>
using namespace onyxoak;using namespace fusion_owner396;
namespace {
void Put(std::vector<uint8_t>& bytes,size_t at,uint32_t value){assert(at+4<=bytes.size());std::memcpy(bytes.data()+at,&value,4);}
template<class Fn> void Refuses(Fn fn,const char* reason){bool refused=false;try{fn();}catch(const std::exception& e){refused=std::string(e.what())==reason;if(!refused)std::cerr<<e.what()<<"\n";}assert(refused);}
void Execute(const std::vector<uint8_t>& raw){
 pe::Image sizes(raw);auto* memory=static_cast<uint8_t*>(VirtualAlloc(nullptr,sizes.bytes.size(),MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));assert(memory);
 pe::Image image(raw,reinterpret_cast<uintptr_t>(memory));const auto b=Discover(image);uint32_t frame{};
 std::array<uint8_t,LiveSlots*0x110+16> slots{};
 Put(image.bytes,b.frameBinding,uint32_t(reinterpret_cast<uintptr_t>(&frame)));
 Put(image.bytes,b.trackingBinding,uint32_t(reinterpret_cast<uintptr_t>(slots.data()+11)));
 std::memcpy(memory,image.bytes.data(),image.bytes.size());
 for(const auto& s:image.sections)if(s.Characteristics&IMAGE_SCN_MEM_EXECUTE){DWORD old{};assert(VirtualProtect(memory+s.VirtualAddress,s.Misc.VirtualSize,PAGE_EXECUTE_READ,&old));}
 assert(FlushInstructionCache(GetCurrentProcess(),memory,image.bytes.size()));
 auto excluded=reinterpret_cast<bool(__cdecl*)(int,uint32_t,uint32_t)>(memory+b.excluded);
 auto slotKey=reinterpret_cast<uint32_t(__cdecl*)(int)>(memory+b.slotKey);
 auto slotEnabled=reinterpret_cast<bool(__cdecl*)(int)>(memory+b.slotEnabled);
 auto* records=reinterpret_cast<Exclusions*>(memory+b.records);
 auto* skipped=reinterpret_cast<uint32_t*>(memory+b.skippedSlots);std::fill_n(skipped,LiveSlots,0u);
 unsigned cases{};
 for(uint32_t current:{0u,1u,0xffffffffu})for(int slot=1;slot<int(LiveSlots);++slot)for(uint8_t overlay:{uint8_t(0),uint8_t(1)}){
  frame=current;const uint32_t key=0x400000u+uint32_t(slot)*64,owner=0x123450u;
  std::memcpy(slots.data()+11+slot*0x110,&key,4);slots[size_t(slot)*0x110]=1;
  assert(slotEnabled(slot)&&slotKey(slot)==key);
  skipped[slot]=key+0x1000;assert(slotKey(slot)==key+0x1000);skipped[slot]=0;
  Exclusions native{};native.frame=frame;native.overDrawn=overlay;native.noPeople=native.noVehicles=1;
  records[slot]=native;
  std::array<uint32_t,9> occupants{0x345670u,0x345680u,0u,0x345670u,0u,0u,0u,0u,0u};
  assert(VehicleExclusions(records[slot],frame,slot,key,slotKey(slot),owner,occupants));
  assert(records[slot].count==3&&records[slot].overDrawn==overlay);
  assert(excluded(slot,owner,2)&&excluded(slot,occupants[0],3)&&excluded(slot,occupants[1],3));
  assert(!excluded(slot,0x998800u,2)&&!excluded(slot,0x998800u,3));
  assert(excluded(slot,0x998800u,4)==bool(overlay));
  ++frame;assert(!excluded(slot,owner,2));frame=current;
  for(unsigned fail=0;fail<6;++fail){
   auto value=records[slot],before=value;
   const bool accepted=VehicleExclusions(value,fail==0?frame+1:frame,fail==1?0:slot,key,fail==2?key+64:key,fail==3?0:owner,fail==4?std::span<const uint32_t>(occupants.data(),8):std::span<const uint32_t>(occupants));
   if(fail<5){assert(!accepted&&!std::memcmp(&value,&before,sizeof(value)));}else assert(accepted);
  }
  ++cases;
 }
 assert(!excluded(-1,1,2)&&!excluded(24,1,2));
 assert(VirtualFree(memory,0,MEM_RELEASE));std::cout<<"native_exclusion_cases="<<cases<<" real_slot_readers=1 private_vehicle_and_occupants=1 native_overlay_preserved=1\n";
}
}
int main(int argc,char** argv){
 static_assert(sizeof(void*)==4);if(argc!=2)return 2;
 try{
  const auto raw=pe::Read(argv[1]);std::cout<<"fixture_sha256="<<pe::Hash(raw)<<"\n";
  for(uint32_t base:{0x10000000u,0x73000000u}){
   pe::Image image(raw,base);const auto b=Discover(image);std::cout<<std::hex<<"base="<<base<<" owner="<<b.owner<<" setup="<<b.setup<<" records="<<b.records<<" excluded="<<b.excluded<<std::dec<<"\n";
   auto changed=image;Put(changed.bytes,b.setup+0x25,base+b.records+4);
   Refuses([&]{(void)Discover(changed);},"modern_owner396_exclusion_arrays_disagree");
   changed=image;Put(changed.bytes,b.setupCallback+0x19,b.owner-(b.setupCallback+0x1d));
   Refuses([&]{(void)Discover(changed);},"modern_owner396_setup_callback_disagrees");
   changed=image;Put(changed.bytes,b.slotEnabled+9,base+b.skippedSlots+4);
   Refuses([&]{(void)Discover(changed);},"modern_owner396_skipped_slots_disagree");
   changed=image;Put(changed.bytes,b.owner+7,base+b.records);
   Refuses([&]{(void)Discover(changed);},"modern_owner396_frame_bindings_disagree");
   constexpr uint32_t gameFrame=0x1173604;changed=image;Put(changed.bytes,b.frameBinding,gameFrame);
   auto read=[&](uint32_t at,size_t n){if(at<base||uint64_t(at-base)+n>changed.bytes.size())return std::vector<uint8_t>{};return std::vector<uint8_t>(changed.bytes.begin()+at-base,changed.bytes.begin()+at-base+n);};
   ValidateLive(image,b,gameFrame,read);changed.bytes[b.setup]^=1;
   Refuses([&]{ValidateLive(image,b,gameFrame,read);},"modern_owner396_live_code_changed");
   changed=image;Put(changed.bytes,b.frameBinding,gameFrame+4);
   Refuses([&]{ValidateLive(image,b,gameFrame,read);},"modern_owner396_frame_target_disagrees");
  }
  Execute(raw);std::cout<<"owner_discovery_and_refusals=passed game_access=0\n";
 }catch(const std::exception& e){std::cerr<<e.what()<<"\n";return 1;}
}
