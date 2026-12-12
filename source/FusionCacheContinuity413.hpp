#pragma once
#include "FusionCachePatterns413.hpp"
#include "FusionNativePriority411.hpp"
namespace fusion_cache413 {
struct Bindings {uint32_t consumer{},priorities{},owners{},fades{},haveCut{},cutFrame{};};
template<class Image> Bindings Discover(const Image& image,const fusion_priority411::Bindings& priority){
 using namespace fusion_discovery218;Bindings b{};b.consumer=Match(image,consumerPattern);
 const auto pointer=[&](uint32_t operand,size_t size){
  const auto address=Word(image.bytes,operand),base=uint32_t(image.mappedBase);
  if(address<base||!Section(image,address-base,size,0xC0000000u))throw std::runtime_error("modern_cache413_data_binding_invalid");
  return address-base;
 };
 b.priorities=pointer(priority.priority+0x207,0x7c48);
 if(b.priorities!=pointer(priority.priority+0x20c,0x7c48)||b.priorities!=pointer(priority.priority+0x2f7,0x7c48)||b.priorities!=pointer(priority.priority+0x34e,0x7c48))throw std::runtime_error("modern_cache413_priority_bindings_disagree");
 b.owners=pointer(priority.priority+0x2b3,64);
 // The shader index includes the eight live slots; the encoded load is biased
 // by -8*4. Validate the whole actual cache-fade array after unbiasing it.
 const auto encoded=Word(image.bytes,b.consumer+0xa8),base=uint32_t(image.mappedBase);
 if(encoded+32<base||!Section(image,encoded+32-base,64,0xC0000000u))throw std::runtime_error("modern_cache413_fade_binding_invalid");
 b.fades=encoded+32-base;
 b.haveCut=pointer(priority.priority+0x10c,1);b.cutFrame=pointer(priority.priority+0x12d,4);
 if(b.haveCut!=pointer(priority.priority+0x378,1)||b.cutFrame!=pointer(priority.priority+0x391,4))throw std::runtime_error("modern_cache413_cut_bindings_disagree");
 return b;
}
template<class Image,class Read> void ValidateLive(const Image& image,const Bindings& b,Read read){
 const auto bytes=read(uint32_t(image.mappedBase)+b.consumer,sizeof(consumer_bytes));
 if(bytes.size()!=sizeof(consumer_bytes)||std::memcmp(bytes.data(),image.bytes.data()+b.consumer,bytes.size()))throw std::runtime_error("modern_cache413_consumer_changed");
}
}
