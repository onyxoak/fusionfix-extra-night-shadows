#define NOMINMAX
#include "../../source/standalone-pe.hpp"
#include "../../source/LocalShaderBinding244.hpp"
#include <cassert>
#include <iostream>
#include <array>
int wmain(int argc,wchar_t** argv){
 assert(argc==2);const auto raw=onyxoak::pe::Read(argv[1]);
 const std::vector<local_shader244::Region> gameRegions{{0x1000,0x1000,0xc0000000u}};
 std::array<uint8_t,16> entry{0xa1,0x34,0x15,0x40,0x00,0x83,0xec,0x40,0x56,0x85,0xc0,0x74,0x0d,0xff,0x74,0x24};
 assert(local_shader244::RegisterTechnique429(entry,0x400000,gameRegions));
 for(size_t n=5;n<16;++n){auto changed=entry;changed[n]^=1;assert(!local_shader244::RegisterTechnique429(changed,0x400000,gameRegions));}
 auto invalid=entry;invalid[4]=0xff;assert(!local_shader244::RegisterTechnique429(invalid,0x400000,gameRegions));
 for(uintptr_t base:{uintptr_t(0x10000000),uintptr_t(0x31000000)}){
  onyxoak::pe::Image image(raw,base);std::vector<local_shader244::Region> regions;
  for(const auto& s:image.sections)regions.push_back({s.VirtualAddress,s.Misc.VirtualSize,s.Characteristics});
  const auto b=local_shader244::Discover(image.bytes,uint32_t(base),regions);
  if(!b){std::cerr<<"Modern wd_local registration not recognized\n";return 2;}
  std::cout<<std::hex<<"wd_local registration="<<b.registration<<" epoch="<<b.epoch<<" group="<<b.group<<"\n";
  auto changed=image.bytes;changed[b.name]^=1;assert(!local_shader244::Discover(changed,uint32_t(base),regions));
  changed=image.bytes;changed[b.registration]^=1;assert(!local_shader244::Discover(changed,uint32_t(base),regions));
 }
}
