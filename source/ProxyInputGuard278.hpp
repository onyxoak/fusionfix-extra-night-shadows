#pragma once
#include "core/ProxyCapture278.hpp"
#include <span>
namespace proxy_input278 {
struct Region {uint32_t rva{},size{},flags{};};
struct Site {uint32_t rva{},size{},operand{};};
struct Binding {proxy278::Inputs input{};std::array<Site,3> sites{};explicit operator bool()const noexcept{return input.ped&&input.object&&input.models;}};
inline constexpr std::array<int,10> Ped{0x8b,0x3d,-1,-1,-1,-1,0x8b,0xf1,0x8b,0x47};
inline constexpr std::array<int,18> Object{0x8b,0x0d,-1,-1,-1,-1,0x83,0xc4,-1,0x50,0xe8,-1,-1,-1,-1,0x85,0xc0,0x74};
inline constexpr std::array<int,23> Models{0x0f,0xbf,0x41,0x2e,0x8b,0x04,0x85,-1,-1,-1,-1,0x8b,0x80,0x20,0x01,0,0,0x83,0xe0,0x02,0x83,0xc8,0};
inline bool In(std::span<const Region> regions,uint32_t rva,uint32_t size,uint32_t flags) noexcept {
 for(const auto& s:regions)if((s.flags&flags)==flags&&rva>=s.rva&&uint64_t(rva)+size<=uint64_t(s.rva)+s.size)return true;
 return false;
}
template<size_t N> Site Unique(std::span<const uint8_t> image,std::span<const Region> regions,
                               const std::array<int,N>& pattern,uint32_t operand) noexcept {
 Site result{};unsigned count=0;
 for(const auto& region:regions){if(!(region.flags&0x20000000u))continue;
  const uint64_t end=uint64_t(region.rva)+region.size;if(end>image.size())return {};
  for(uint32_t at=region.rva;uint64_t(at)+N<=end;++at){bool match=true;
   for(unsigned i=0;i<N;++i)if(pattern[i]>=0&&image[at+i]!=uint8_t(pattern[i])){match=false;break;}
   if(match){result={at,N,operand};++count;}
  }
 }
 return count==1?result:Site{};
}
inline Binding Discover(std::span<const uint8_t> image,uint32_t base,std::span<const Region> regions) noexcept {
 Binding result{};if(uint64_t(base)+image.size()>0x100000000ull)return {};
 result.sites={Unique(image,regions,Ped,2),Unique(image,regions,Object,2),Unique(image,regions,Models,7)};
 std::array<uint32_t,3> globals{};
 for(unsigned i=0;i<3;++i){const auto site=result.sites[i];if(!site.size)return {};
  std::memcpy(&globals[i],image.data()+site.rva+site.operand,4);
  if(globals[i]<base||!In(regions,globals[i]-base,i==2?31000u*4:4u,0xc0000000u)||(globals[i]&3u))return {};
 }
 if(globals[0]==globals[1]||globals[0]==globals[2]||globals[1]==globals[2])return {};
 result.input={globals[0],globals[1],globals[2]};return result;
}
template<class Read> bool Live(std::span<const uint8_t> image,uint32_t base,const Binding& binding,Read&& read) noexcept {
 if(!binding)return false;
 for(const auto& site:binding.sites){std::array<uint8_t,64> bytes{};
  if(!site.size||site.size>bytes.size()||uint64_t(site.rva)+site.size>image.size()||
     !read(uint64_t(base)+site.rva,bytes.data(),site.size)||std::memcmp(bytes.data(),image.data()+site.rva,site.size))return false;
 }
 return true;
}
inline constexpr uint32_t PostDrawRva=0x6c15d3;
inline constexpr std::array<uint8_t,8> PostDraw{0x83,0xc4,0x18,0xe8,0x75,0x02,0x01,0};
}
