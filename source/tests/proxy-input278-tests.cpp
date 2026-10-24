#define NOMINMAX
#include "standalone-pe.hpp"
#include "ProxyInputGuard278.hpp"
#include "core/PoleModeContract141.hpp"
#include <cassert>
#include <iostream>
int main(int argc,char** argv){
 assert(argc==2);const auto raw=onyxoak::pe::Read(argv[1]);unsigned mutations=0;
 for(uint32_t base:{0x400000u,0x800000u}){
  onyxoak::pe::Image image(raw,base);std::vector<proxy_input278::Region> regions;
  for(const auto& section:image.sections)regions.push_back({section.VirtualAddress,section.Misc.VirtualSize,section.Characteristics});
  const auto binding=proxy_input278::Discover(image.bytes,base,regions);assert(binding);
  assert(binding.input.object==base+0x1232c60&&binding.input.ped==base+0x14b6f1c&&binding.input.models==base+0xe95cd8);
  auto live=image.bytes;
  const auto read=[&](uint64_t at,void* out,size_t size){if(at<base||at+size>uint64_t(base)+live.size())return false;std::memcpy(out,live.data()+at-base,size);return true;};
  assert(proxy_input278::Live(image.bytes,base,binding,read));
  for(const auto& site:binding.sites)for(unsigned i=0;i<site.size;++i)for(unsigned bit=0;bit<8;++bit){
   live[site.rva+i]^=uint8_t(1u<<bit);assert(!proxy_input278::Live(image.bytes,base,binding,read));
   live[site.rva+i]^=uint8_t(1u<<bit);++mutations;
  }
  // Capability discovery is independent of executable version metadata.
  auto renamed=image.bytes;renamed[0x88]^=0x5a;assert(proxy_input278::Discover(renamed,base,regions));
  auto duplicated=image.bytes;const auto site=binding.sites[0];
  std::memcpy(duplicated.data()+0x1100,image.bytes.data()+site.rva,site.size);
  assert(!proxy_input278::Discover(duplicated,base,regions));
  auto readonly=regions;for(auto& region:readonly)region.flags&=~0x80000000u;
  assert(!proxy_input278::Discover(image.bytes,base,readonly));
  auto invalid=image.bytes;uint32_t outside=base-4;std::memcpy(invalid.data()+site.rva+site.operand,&outside,4);
  assert(!proxy_input278::Discover(invalid,base,regions));
  assert(pole_mode141::Validate(image.bytes,base,read));
  for(unsigned i=0;i<pole_mode141::Bytes.size();++i){live[pole_mode141::Rva+i]^=1;assert(!pole_mode141::Validate(image.bytes,base,read));live[pole_mode141::Rva+i]^=1;}
  assert(std::equal(proxy_input278::PostDraw.begin(),proxy_input278::PostDraw.end(),image.bytes.begin()+proxy_input278::PostDrawRva));
  const auto call=proxy_input278::PostDrawRva+3;
  assert(image.bytes[call]==0xe8&&uint32_t(base+call+5+onyxoak::pe::U32(image.bytes.data()+call+1))==base+0x6d1850);
 }
 std::cout<<"Actual private CE fixture: unique original/live object, ped and model operands, relocated capability discovery, all "<<mutations<<" live-byte mutations, native map partition and post-draw ABI passed.\n";
}
