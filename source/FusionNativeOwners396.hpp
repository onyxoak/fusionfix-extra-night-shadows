#pragma once
// Integrate private vehicle lamps with native exclusion records. Selection,
// cache ownership, fades and rendering remain FusionFix's responsibility.
#include "FusionOwnerPatterns396.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
namespace fusion_owner396 {
inline void Require(bool value,const char* reason){if(!value)throw std::runtime_error(reason);}
inline constexpr unsigned RenderLists=24,LiveSlots=8,MaxEntities=10;
struct Exclusions {
 uint32_t frame{};
 uint8_t noPeople{},noVehicles{},overDrawn{},padding{};
 int32_t count{};
 std::array<uint32_t,MaxEntities> entities{};
};
static_assert(sizeof(Exclusions)==0x34&&offsetof(Exclusions,count)==8&&offsetof(Exclusions,entities)==12);
struct Bindings {
 uint32_t owner{},setup{},excluded{},setupCallback{},slotKey{},slotEnabled{},records{},frameBinding{},slotsBinding{},occupantsOffsetBinding{},skippedSlots{},trackingBinding{};
 std::vector<fusion_discovery218::Range> code;
};
template<class Image> Bindings Discover(const Image& image) {
 using namespace fusion_discovery218;Bindings b;
 b.owner=Match(image,ownerPattern);b.setup=Match(image,setupPattern);
 b.excluded=Match(image,excludedPattern);b.setupCallback=Match(image,setupCallbackPattern);
 b.slotKey=Match(image,slotKeyPattern);b.slotEnabled=Match(image,slotEnabledPattern);
 const auto pointer=[&](uint32_t operand,size_t size,uint32_t access){
  const auto address=Word(image.bytes,operand),base=uint32_t(image.mappedBase);
  Require(address>=base&&Section(image,address-base,size,access),"modern_owner396_binding_outside_image");return address-base;
 };
 b.records=pointer(b.setup+0x25,RenderLists*sizeof(Exclusions),0x80000000u);
 Require(b.records==pointer(b.excluded+0x1a,RenderLists*sizeof(Exclusions),0x80000000u),"modern_owner396_exclusion_arrays_disagree");
 b.frameBinding=pointer(b.setup+0x58,4,0x40000000u);
 Require(b.frameBinding==pointer(b.owner+7,4,0x40000000u)&&b.frameBinding==pointer(b.excluded+0x14,4,0x40000000u),"modern_owner396_frame_bindings_disagree");
 b.slotsBinding=pointer(b.setup+0x65,4,0x80000000u);
 b.occupantsOffsetBinding=pointer(b.setup+0xf4,4,0x40000000u);
 const auto target=uint32_t(b.setupCallback+0x1d+Word(image.bytes,b.setupCallback+0x19));
 Require(target==b.setup,"modern_owner396_setup_callback_disagrees");
 const auto relative=[&](uint32_t operand){return uint32_t(operand+4+Word(image.bytes,operand));};
 Require(relative(b.setup+0x48)==b.slotEnabled&&relative(b.setup+0x88)==b.slotKey&&relative(b.setup+0x1c8)==b.slotKey,"modern_owner396_slot_helpers_disagree");
 b.skippedSlots=pointer(b.slotKey+9,LiveSlots*4,0x80000000u);
 Require(b.skippedSlots==pointer(b.slotEnabled+9,LiveSlots*4,0x80000000u),"modern_owner396_skipped_slots_disagree");
 b.trackingBinding=pointer(b.slotKey+0x12,4,0x80000000u);
 Require(b.trackingBinding==pointer(b.slotEnabled+0x17,4,0x80000000u),"modern_owner396_tracking_bindings_disagree");
 b.code={{b.owner,sizeof(owner_bytes)},{b.setup,sizeof(setup_bytes)},{b.excluded,sizeof(excluded_bytes)},{b.setupCallback,sizeof(setupCallback_bytes)},{b.slotKey,sizeof(slotKey_bytes)},{b.slotEnabled,sizeof(slotEnabled_bytes)}};
 return b;
}
template<class Image,class Read> void ValidateLive(const Image& image,const Bindings& b,uint32_t gameFrame,Read read) {
 using namespace fusion_discovery218;
 for(const auto& range:b.code){
  const auto bytes=read(uint32_t(image.mappedBase)+range.rva,range.size);
  if(bytes.size()!=range.size||std::memcmp(bytes.data(),image.bytes.data()+range.rva,range.size))throw std::runtime_error("modern_owner396_live_code_changed");
 }
 const auto first=read(uint32_t(image.mappedBase)+b.frameBinding,4),again=read(uint32_t(image.mappedBase)+b.frameBinding,4);
 if(first.size()!=4||again!=first||Word(first,0)!=gameFrame)throw std::runtime_error("modern_owner396_frame_target_disagrees");
}
// Called after native SetUpExclusions, on its owner thread, with a freshly
// validated private vehicle identity and a copied current occupant list.
// Refusal leaves the complete upstream record intact, including cache flags.
inline bool VehicleExclusions(Exclusions& record,uint32_t frame,int slot,
 uint32_t expectedKey,uint32_t currentKey,uint32_t owner,std::span<const uint32_t> occupants) noexcept {
 if(slot<=0||slot>=int(LiveSlots)||record.frame!=frame||!expectedKey||currentKey!=expectedKey||!owner||
  occupants.size()!=9||record.count<0||record.count>int(MaxEntities)||record.noPeople>1||record.noVehicles>1||record.overDrawn>1)return false;
 auto next=record;next.noPeople=next.noVehicles=0;next.count=0;next.entities={};
 const auto add=[&](uint32_t entity){
  if(!entity)return;
  for(int i=0;i<next.count;++i)if(next.entities[size_t(i)]==entity)return;
  if(next.count<int(MaxEntities))next.entities[size_t(next.count++)]=entity;
 };
 add(owner);for(auto occupant:occupants)add(occupant);record=next;return true;
}
}
