// Pinned official image is data only; no game process or upstream code calls.
#define NOMINMAX
#include "../../source/standalone-pe.hpp"
#include "../../source/FusionNativePriority411.hpp"
#include <cassert>
#include <iostream>
using namespace onyxoak;
int wmain(int argc,wchar_t** argv){
 assert(argc==2);const auto raw=pe::Read(argv[1]);
 for(uintptr_t base:{uintptr_t(0x10000000),uintptr_t(0x31000000)}){
  pe::Image image(raw,base);const auto bindings=fusion_priority411::Discover(image);
  const auto read=[&](uint32_t address,size_t n){assert(address>=base&&uint64_t(address-base)+n<=image.bytes.size());return std::vector<uint8_t>(image.bytes.begin()+address-base,image.bytes.begin()+address-base+n);};
  fusion_priority411::ValidateLive(image,bindings,read);
  for(auto at:{bindings.callback,bindings.priority,bindings.priority+uint32_t(sizeof(fusion_priority411::priority_bytes))-1}){
   auto changed=image;changed.bytes[at]^=1;bool rejected=false;
   try{(void)fusion_priority411::Discover(changed);}catch(const std::exception&){rejected=true;}assert(rejected);
   rejected=false;try{fusion_priority411::ValidateLive(image,bindings,[&](uint32_t address,size_t n){auto bytes=read(address,n);if(address<=base+at&&base+at<address+n)bytes[at-(address-base)]^=1;return bytes;});}catch(const std::exception&){rejected=true;}assert(rejected);
  }
  auto changed=image;const auto displacement=uint32_t(bindings.callback+0x1f);uint32_t value=0;std::memcpy(&value,changed.bytes.data()+displacement,4);value+=16;std::memcpy(changed.bytes.data()+displacement,&value,4);
  bool rejected=false;try{(void)fusion_priority411::Discover(changed);}catch(const std::exception&){rejected=true;}assert(rejected);
 }
 std::cout<<"Priority411 complete callback/helper, relocated images, opcode/live drift and callback target mismatch PASS\n";
}
