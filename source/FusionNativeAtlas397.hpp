#pragma once
// Read the native modern atlas contract. Never resize, rewrite or allocate
// native shadow resources here. Cache-generation slot0 is not a live slot.
#include "FusionAtlasPatterns397.hpp"
#include <array>
#include <cmath>
#include <limits>
namespace fusion_atlas397 {
inline constexpr uint32_t Slots=8,LiveSlots=7,CacheEntries=16,Columns=6,SlotStride=0x110,CacheStride=0x100;
inline void Require(bool good,const char* why){if(!good)throw std::runtime_error(why);}
struct Bindings {uint32_t layout{},ultra{},tile{},sizes{},regions{},cache{},six{};};
template<class Image> Bindings Discover(const Image& image){
 using namespace fusion_discovery218;Bindings b;b.layout=Match(image,layoutPattern);
 const auto group=[&](auto& offsets,size_t size,uint32_t access){
  uint32_t value{};
  for(uint32_t off:offsets){const uint32_t address=Word(image.bytes,b.layout+off),base=uint32_t(image.mappedBase);
   Require(address>=base&&Section(image,address-base,size,access),"modern_atlas397_binding_outside_image");
   if(!value)value=address-base;else Require(value==address-base,"modern_atlas397_repeated_bindings_disagree");
  }return value;
 };
 b.ultra=group(ultraOperands,1,0x80000000u);b.tile=group(tileOperands,4,0x80000000u);
 b.sizes=group(sizesOperands,4,0x80000000u);b.regions=group(regionsOperands,4,0x80000000u);
 b.cache=group(cacheOperands,4,0x80000000u);b.six=group(sixOperands,4,0x40000000u);
 Require(Word(image.bytes,b.six)==0x40c00000u,"modern_atlas397_column_constant_changed");
 const std::array distinct{b.ultra,b.tile,b.sizes,b.regions,b.cache,b.six};
 for(size_t i=0;i<distinct.size();++i)for(size_t j=0;j<i;++j)Require(distinct[i]!=distinct[j],"modern_atlas397_bindings_alias");
 return b;
}
template<class Image,class Read> void ValidateLive(const Image& image,const Bindings& b,Read read){
 const auto code=read(uint32_t(image.mappedBase)+b.layout,sizeof(layout_bytes));
 Require(code.size()==sizeof(layout_bytes)&&!std::memcmp(code.data(),image.bytes.data()+b.layout,code.size()),"modern_atlas397_live_layout_changed");
 const auto constant=read(uint32_t(image.mappedBase)+b.six,4);
 Require(constant.size()==4&&fusion_discovery218::Word(constant,0)==0x40c00000u,"modern_atlas397_live_column_constant_changed");
}
struct Snapshot {
 uint32_t tileAddress{},tileSize{},slotSize{},atlasSize{},sizesAddress{},regionsAddress{},cacheAddress{};
 uint8_t ultra{};
};
inline bool Near(float a,float b)noexcept{return std::isfinite(a)&&std::fabs(a-b)<=0.000001f;}
// Read returns copied bytes only. DataRange authenticates native bank ownership
// and committed readability, independently of the values in module bindings.
// A reset or incoherent read refuses this snapshot; callers retry at a boundary.
template<class Read,class DataRange> bool ReadSnapshot(uint32_t module,const Bindings& b,Read read,DataRange range,Snapshot& result){
 using fusion_discovery218::Word;Snapshot next{};
 const auto word=[&](uint32_t at,uint32_t& value){const auto bytes=read(at,4);if(bytes.size()!=4)return false;value=Word(bytes,0);return true;};
 const auto flag=read(module+b.ultra,1);if(flag.size()!=1||flag[0]>1)return false;next.ultra=flag[0];
 if(!word(module+b.tile,next.tileAddress)||!word(module+b.sizes,next.sizesAddress)||!word(module+b.regions,next.regionsAddress)||!word(module+b.cache,next.cacheAddress)||
  !range(next.tileAddress,4)||!word(next.tileAddress,next.tileSize)||next.tileSize<64||next.tileSize>8192||(next.tileSize&(next.tileSize-1)))return false;
 next.slotSize=next.ultra?next.tileSize*3/2:next.tileSize;next.atlasSize=next.tileSize*Columns;
 if(!range(next.sizesAddress,(Slots-1)*SlotStride+4)||!range(next.regionsAddress,Slots*16)||!range(next.cacheAddress,CacheEntries*CacheStride))return false;
 const auto sizes=read(next.sizesAddress,(Slots-1)*SlotStride+4),regions=read(next.regionsAddress,Slots*16),cache=read(next.cacheAddress,CacheEntries*CacheStride);
 if(sizes.size()!=(Slots-1)*SlotStride+4||regions.size()!=Slots*16||cache.size()!=CacheEntries*CacheStride)return false;
 const auto number=[](const std::vector<uint8_t>& bytes,size_t at){float f{};std::memcpy(&f,bytes.data()+at,4);return f;};
 for(uint32_t i=0;i<Slots;++i){
  if(Word(sizes,i*SlotStride)!=next.slotSize||!Near(number(regions,i*16+12),float(next.slotSize)/next.atlasSize))return false;
  for(unsigned j=0;j<3;++j){const auto v=number(regions,i*16+j*4);if(!std::isfinite(v)||v<0||v>1)return false;}
 }
 for(uint32_t i=0;i<CacheEntries;++i){const auto at=i*CacheStride;
  if(Word(cache,at+4)!=next.tileSize||!Near(number(cache,at+0xc0),float(i%Columns)/Columns)||!Near(number(cache,at+0xc4),float(i/Columns)/Columns)||
   !Near(number(cache,at+0xc8),0.f)||!Near(number(cache,at+0xcc),1.f/Columns))return false;
 }
 uint32_t tileAddress{},tileSize{},sizesAddress{},regionsAddress{},cacheAddress{};const auto again=read(module+b.ultra,1);
 if(again!=flag||!word(module+b.tile,tileAddress)||!word(module+b.sizes,sizesAddress)||!word(module+b.regions,regionsAddress)||!word(module+b.cache,cacheAddress)||!word(next.tileAddress,tileSize)||
  tileAddress!=next.tileAddress||tileSize!=next.tileSize||sizesAddress!=next.sizesAddress||regionsAddress!=next.regionsAddress||cacheAddress!=next.cacheAddress)return false;
 result=next;return true;
}
}
