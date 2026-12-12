// Official image is read as data only; native code is never executed here.
#define NOMINMAX
#include "../../source/standalone-pe.hpp"
#include "../../source/FusionCacheContinuity413.hpp"
#include "../../source/FusionLiveFade419.hpp"
#include <cassert>
#include <iostream>
using namespace onyxoak;
int wmain(int argc,wchar_t** argv){
 assert(argc==2);const auto raw=pe::Read(argv[1]);
 for(uintptr_t base:{uintptr_t(0x10000000),uintptr_t(0x31000000)}){
  pe::Image image(raw,base);const auto priority=fusion_priority411::Discover(image);
  const auto b=fusion_cache413::Discover(image,priority);
  const auto live=fusion_live419::Discover(image,b);
  assert(live.slotFades==0x56c8e8&&live.bankBinding!=live.copiesBinding);
  for(auto offset:{45u,65u,81u}){
   auto invalid=image;const uint32_t outside=uint32_t(base)-4;
   std::memcpy(invalid.bytes.data()+b.consumer+offset,&outside,4);
   bool rejected=false;try{(void)fusion_live419::Discover(invalid,b);}catch(const std::exception&){rejected=true;}assert(rejected);
   const uint32_t executable=uint32_t(base)+b.consumer;
   std::memcpy(invalid.bytes.data()+b.consumer+offset,&executable,4);
   rejected=false;try{(void)fusion_live419::Discover(invalid,b);}catch(const std::exception&){rejected=true;}assert(rejected);
  }
  assert(b.priorities==0x548fb0&&b.owners==0x548f70&&b.fades==0x56c8a8&&b.haveCut==0x550c25&&b.cutFrame==0x5511e8);
  const auto read=[&](uint32_t address,size_t n){assert(address>=base&&uint64_t(address-base)+n<=image.bytes.size());return std::vector<uint8_t>(image.bytes.begin()+address-base,image.bytes.begin()+address-base+n);};
  fusion_cache413::ValidateLive(image,b,read);
  for(auto at:{b.consumer,b.consumer+uint32_t(sizeof(fusion_cache413::consumer_bytes))-1}){
   auto changed=image;changed.bytes[at]^=1;bool refused=false;
   try{(void)fusion_cache413::Discover(changed,priority);}catch(const std::exception&){refused=true;}assert(refused);
   refused=false;try{fusion_cache413::ValidateLive(image,b,[&](uint32_t address,size_t n){auto bytes=read(address,n);bytes[at-(address-base)]^=1;return bytes;});}catch(const std::exception&){refused=true;}assert(refused);
  }
  // A shape-valid pointer to another data array must fail the repeated binding
  // relationship, independently of matching a version or an executable hash.
  auto changed=image;uint32_t other=uint32_t(base)+b.owners;std::memcpy(changed.bytes.data()+priority.priority+0x207,&other,4);
  bool refused=false;try{(void)fusion_cache413::Discover(changed,priority);}catch(const std::exception&){refused=true;}assert(refused);
 }
 std::cout<<"Cache413 relocated priority/consumer data contracts and drift refusals PASS\n";
}
