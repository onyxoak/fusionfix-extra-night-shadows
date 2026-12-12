#pragma once
#include "FusionCacheContinuity413.hpp"
namespace fusion_live419 {
struct Bindings {uint32_t slotFades{},bankBinding{},copiesBinding{};};
template<class Image> Bindings Discover(const Image& image,const fusion_cache413::Bindings& cache){
 using namespace fusion_discovery218;
 const auto pointer=[&](uint32_t at,size_t size){
  const auto address=Word(image.bytes,at),base=uint32_t(image.mappedBase);
  if(address<base||!Section(image,address-base,size,0xC0000000u))throw std::runtime_error("modern_live419_data_binding_invalid");
  return address-base;
 };
 // The fully authenticated callback reads live fade, then the actual copied
 // bank and row base to choose projection. These are operand offsets, not
 // guessed DLL-version data addresses.
 return {pointer(cache.consumer+45,8*4),pointer(cache.consumer+65,4),pointer(cache.consumer+81,4)};
}
}
