#pragma once
#include <cstdint>
#include <cstring>
#include <span>

namespace local_shader244 {
struct Region {uint32_t begin{},size{},flags{};};
struct Binding {uint32_t registration{},name{},epoch{},group{},callBinding428{};explicit operator bool()const noexcept{return registration!=0;}};
inline uint32_t Word(const uint8_t* p) noexcept {uint32_t n{};std::memcpy(&n,p,4);return n;}
inline bool In(std::span<const Region> regions,uint32_t at,uint32_t n,uint32_t flags) noexcept {
 for(const auto& r:regions)if((r.flags&flags)==flags&&at>=r.begin&&uint64_t(at)+n<=uint64_t(r.begin)+r.size)return true;
 return false;
}
// CE keeps this native routine encrypted on disk. Validate its actual
// upstream-discovered runtime entry and referenced game data section instead
// of comparing decrypted instructions with ciphertext from the executable.
inline bool RegisterTechnique429(std::span<const uint8_t> code,uint32_t game,std::span<const Region> regions) noexcept {
 if(code.size()!=16||code[0]!=0xa1||code[5]!=0x83||code[6]!=0xec||code[7]!=0x40||
    code[8]!=0x56||code[9]!=0x85||code[10]!=0xc0||code[11]!=0x74||code[12]!=0x0d||
    code[13]!=0xff||code[14]!=0x74||code[15]!=0x24)return false;
 const auto global=Word(code.data()+1);
 return global>=game&&In(regions,global-game,4,0x40000000u|0x80000000u);
}
// Follow the registration of the actual local-depth technique. Neither a mod
// filename, version nor historical data address supplies draw-pass authority.
inline Binding Discover(std::span<const uint8_t> image,uint32_t base,std::span<const Region> regions) noexcept {
 Binding result{};
 for(const auto& region:regions){
  if(!(region.flags&0x20000000u))continue;
  const uint64_t end=uint64_t(region.begin)+region.size;
  if(end>image.size())return {};
  for(uint32_t at=region.begin;uint64_t(at)+21<=end;++at){
   const auto* p=image.data()+at;
   if(p[0]!=0x68||p[5]!=0xc6||p[6]!=0x45||p[7]!=0xfc||p[9]!=0xff||p[11]!=0x68||p[16]!=0xa3)continue;
   const bool legacy=p[8]==8&&p[10]==0xd7;
   // Exact modern compiler form: load RegisterTechniqueGroup into EAX,
   // push wd_local, SEH state31, call EAX, store the technique ID.
   const bool modern=p[8]==0x31&&p[10]==0xd0&&at>=region.begin+5&&p[-5]==0xa1;
   if(!legacy&&!modern)continue;
   uint32_t callBinding{};
   if(modern){const auto address=Word(p-4);
    if(address<base||!In(regions,address-base,4,0x40000000u))continue;
    callBinding=address-base;
   }
   const auto name=Word(p+1),epoch=Word(p+12),group=Word(p+17);
   if(name<base||epoch<base||group<base)continue;
   const uint32_t nr=name-base,er=epoch-base,gr=group-base;
   if(uint64_t(nr)+9>image.size()||uint64_t(er)+4>image.size()||uint64_t(gr)+4>image.size()||
      (er&3u)||(gr&3u)||er==gr||
      !In(regions,nr,9,0x40000000u)||!In(regions,er,4,0x80000000u)||!In(regions,gr,4,0x80000000u)||
      std::memcmp(image.data()+nr,"wd_local",9))continue;
   if(result)return {}; // Ambiguous registration never authorizes a write.
   result={at,nr,er,gr,callBinding};
  }
 }
 return result;
}
}
