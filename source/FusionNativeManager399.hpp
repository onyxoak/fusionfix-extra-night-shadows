#pragma once
// Observe the upstream manager as a whole. Never replace its priority/cache
// allocator or treat selection completion as completed projection construction.
#include "FusionManagerPatterns399.hpp"
#include "FusionNativeOwners396.hpp"
#include "FusionNativeAtlas397.hpp"
#include "core/ShadowAllocationCE.hpp"
namespace fusion_manager399 {
inline void Require(bool good,const char* why){if(!good)throw std::runtime_error(why);}
struct Bindings {uint32_t update{},skip{},slots{},frame{},cache{},native{},skipped{};};
template<class Image> Bindings Discover(const Image& image,const fusion_owner396::Bindings& owners,const fusion_atlas397::Bindings& atlas){
 using namespace fusion_discovery218;Bindings b;
 b.update=Match(image,managerPattern);b.skip=Match(image,skipPattern);
 const auto group=[&](uint32_t start,const auto& offsets,size_t size,uint32_t flags){
  uint32_t value{};for(auto off:offsets){const auto address=Word(image.bytes,start+off),base=uint32_t(image.mappedBase);
   Require(address>=base&&Section(image,address-base,size,flags),"modern_manager399_binding_outside_image");
   if(!value)value=address-base;else Require(value==address-base,"modern_manager399_repeated_bindings_disagree");
  }return value;
 };
 b.slots=group(b.update,manager_slotsOperands,4,0x80000000u);
 b.frame=group(b.update,manager_frameOperands,4,0x40000000u);
 b.cache=group(b.update,manager_cacheOperands,4,0x80000000u);
 b.native=group(b.update,manager_nativeOperands,8,0x80000000u);
 Require(group(b.skip,skip_slotsOperands,4,0x80000000u)==b.slots&&group(b.skip,skip_cacheOperands,4,0x80000000u)==b.cache,
  "modern_manager399_skip_bindings_disagree");
 const auto skipped=[&](uint32_t start,const auto& offsets){
  uint32_t found{};for(auto pair:offsets){const auto address=Word(image.bytes,start+pair[0]);const auto base=uint32_t(image.mappedBase);
   Require(address>=base+pair[1]&&Section(image,address-base-pair[1],32,0x80000000u),"modern_manager399_skipped_outside_image");
   if(!found)found=address-base-pair[1];else Require(found==address-base-pair[1],"modern_manager399_skipped_bindings_disagree");
  }return found;
 };
 b.skipped=skipped(b.update,manager_skippedOperands);
 Require(skipped(b.skip,skip_skippedOperands)==b.skipped,"modern_manager399_skip_arrays_disagree");
 Require(b.slots==owners.slotsBinding&&b.frame==owners.frameBinding&&b.skipped==owners.skippedSlots&&b.cache==atlas.cache,
  "modern_manager399_owner_or_atlas_bindings_disagree");
 Require(uint32_t(b.update+skipCallOperand+4+Word(image.bytes,b.update+skipCallOperand))==b.skip,"modern_manager399_skip_call_disagrees");
 Require(b.native!=b.slots&&b.native!=b.frame&&b.native!=b.cache,"modern_manager399_native_binding_alias");
 return b;
}
template<class Image,class Read> void ValidateLive(const Image& image,const Bindings& b,uint32_t game,Read read){
 const auto base=uint32_t(image.mappedBase);
 for(auto range:{fusion_discovery218::Range{b.update,sizeof(manager_bytes)},fusion_discovery218::Range{b.skip,sizeof(skip_bytes)}}){
  const auto bytes=read(base+range.rva,range.size);
  Require(bytes.size()==range.size&&!std::memcmp(bytes.data(),image.bytes.data()+range.rva,range.size),"modern_manager399_live_code_changed");
 }
 const auto frameBytes=read(base+b.frame,4),slotBytes=read(base+b.slots,4);
 Require(frameBytes.size()==4&&fusion_discovery218::Word(frameBytes,0)==game+fusionfix::shadows::ce::FrameCounterRva&&
  slotBytes.size()==4&&fusion_discovery218::Word(slotBytes,0)==game+0xd9f100,"modern_manager399_native_bindings_changed");
}
// The pinned native prologue steals exactly six bytes. Its x86 SafetyHook
// trampoline contains that prefix, a jump back to native+6, and a destination
// relay. Authenticate the relay as well as the installed entry, then reread
// every witness. An arbitrary relay chain is deliberately unsupported.
template<class Read> uint32_t ValidateInstalled(const Bindings& b,uint32_t module,uint32_t game,Read read){
 using fusion_discovery218::Word;
 const auto entryAddress=game+fusionfix::shadows::ce::allocation::SelectionRva;
 const auto entry=read(entryAddress,6),binding=read(module+b.native,8);
 Require(entry.size()==6&&entry[0]==0xe9&&entry[5]==0x90&&binding.size()==8,"modern_manager399_installed_hook_missing");
 const auto trampoline=Word(binding,0);
 Require(trampoline>=0x10000&&trampoline<=UINT32_MAX-16&&Word(binding,4)==16,"modern_manager399_native_trampoline_binding_invalid");
 const auto code=read(trampoline,16);
 static constexpr uint8_t prefix[]{0x55,0x8b,0xec,0x83,0xe4,0xf0};
 Require(code.size()==16&&!std::memcmp(code.data(),prefix,6)&&code[6]==0xe9&&code[11]==0xe9&&
  uint32_t(trampoline+11+Word(code,7))==entryAddress+6&&uint32_t(trampoline+16+Word(code,12))==module+b.update,
  "modern_manager399_native_trampoline_unrecognized");
 const auto destination=uint32_t(entryAddress+5+Word(entry,1));
 Require(destination==trampoline+11||destination==module+b.update,"modern_manager399_installed_owner_disagrees");
 Require(read(entryAddress,6)==entry&&read(module+b.native,8)==binding&&read(trampoline,16)==code,
  "modern_manager399_hook_changed_during_read");
 return trampoline;
}
}
