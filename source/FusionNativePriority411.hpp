#pragma once
#include "FusionPriorityPatterns411.hpp"
namespace fusion_priority411 {
struct Bindings{uint32_t callback{},priority{};};
template<class Image> Bindings Discover(const Image& image){
 using namespace fusion_discovery218;Bindings result{Match(image,callbackPattern),Match(image,priorityPattern)};
 if(uint32_t(result.callback+0x23+Word(image.bytes,result.callback+0x1f))!=result.priority)
  throw std::runtime_error("modern_priority411_callback_target_changed");
 return result;
}
template<class Image,class Read> void ValidateLive(const Image& image,const Bindings& b,Read read){
 for(auto range:{fusion_discovery218::Range{b.callback,sizeof(callback_bytes)},fusion_discovery218::Range{b.priority,sizeof(priority_bytes)}}){
  const auto bytes=read(uint32_t(image.mappedBase)+range.rva,range.size);
  if(bytes.size()!=range.size||std::memcmp(bytes.data(),image.bytes.data()+range.rva,range.size))
   throw std::runtime_error("modern_priority411_live_code_changed");
 }
}
}
