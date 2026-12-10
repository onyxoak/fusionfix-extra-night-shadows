#pragma once
// Modern FusionFix owns its settings and native selection. This discovery
// authenticates submission callbacks without inspecting a CSettings object.
#include "FusionNativePatterns394.hpp"
#include <array>
#include <cmath>
#include <cstring>
#include <stdexcept>
namespace fusion_native394 {
struct Submission {
 uint32_t player{},npc{},nativeBinding{},playerSetting{},npcSetting{};
 uint32_t camera{},trafficRangeSquared{},playerReach{},playerIntensity{},getRef{};
 std::vector<fusion_discovery218::Range> code,data;
};
inline void Require(bool value,const char* reason) {if(!value)throw std::runtime_error(reason);}
template<class Image> Submission DiscoverSubmission(const Image& image,const fusion_submit275::Installed* installed=nullptr) {
 using namespace fusion_discovery218;
 Submission out;
 out.player=Match(image,playerPattern);out.npc=Match(image,npcPattern);
 if(installed)Require(installed->player==out.player&&installed->npc==out.npc,"modern_submission_installed_roles_disagree");
 const auto pointer=[&](uint32_t at,size_t size,uint32_t access) {
  const uint32_t address=Word(image.bytes,at),base=uint32_t(image.mappedBase);
  Require(address>=base&&Section(image,address-base,size,access),"modern_submission_binding_out_of_range");return address-base;
 };
 out.nativeBinding=pointer(out.player+0xb7,4,0x80000000u);
 Require(out.nativeBinding==pointer(out.npc+0xf2,4,0x80000000u),"modern_submission_native_binding_disagrees");
 out.playerSetting=pointer(out.player+0x4f,4,0x80000000u);
 out.npcSetting=pointer(out.npc+0x44,4,0x80000000u);
 Require(out.playerSetting!=out.npcSetting,"modern_submission_static_settings_alias");
 const auto name=pointer(out.player+0xff,22,0x40000000u);
 Require(name==pointer(out.npc+0x13a,22,0x40000000u)&&
   std::memcmp(image.bytes.data()+name,"PREF_HEADLIGHTSHADOWS",22)==0,"modern_submission_setting_name_disagrees");
 const auto relative=[&](uint32_t operand){return uint32_t(operand+4+Word(image.bytes,operand));};
 out.getRef=relative(out.player+0x10b);
 Require(out.getRef==relative(out.npc+0x146),"modern_submission_getref_disagrees");
 out.playerReach=pointer(out.player+0x73,4,0x40000000u);
 out.playerIntensity=pointer(out.player+0x8b,4,0x40000000u);
 Require(Word(image.bytes,out.playerReach)==0x3fc00000u&&Word(image.bytes,out.playerIntensity)==0x3f99999au,
   "modern_submission_player_scales_changed");
 out.camera=pointer(out.npc+0x65,12,0x80000000u);
 Require(pointer(out.npc+0x5d,4,0x80000000u)==out.camera+4&&pointer(out.npc+0x72,4,0x80000000u)==out.camera+8,
   "modern_submission_camera_components_disagree");
 out.trafficRangeSquared=pointer(out.npc+0x8e,4,0x40000000u);
 float distance{};std::memcpy(&distance,image.bytes.data()+out.trafficRangeSquared,4);
 Require(std::isfinite(distance)&&distance>0.f&&distance<=1000000.f,"modern_submission_traffic_range_invalid");
 out.code={{out.player,sizeof(player_bytes)},{out.npc,sizeof(npc_bytes)}};
 out.data={{name,22},{out.playerReach,4},{out.playerIntensity,4},{out.trafficRangeSquared,4}};
 return out;
}
template<class Image,class Read> void ValidateSubmissionLive(const Image& image,const Submission& out,uint32_t nativeSubmit,Read read) {
 using namespace fusion_discovery218;
 Require(nativeSubmit>=0x10000u,"modern_submission_native_target_invalid");
 for(const auto& ranges:{out.code,out.data})for(const auto& range:ranges) {
  const auto bytes=read(uint32_t(image.mappedBase)+range.rva,range.size);
  Require(bytes.size()==range.size&&!std::memcmp(bytes.data(),image.bytes.data()+range.rva,range.size),
    "modern_submission_live_code_or_constants_changed");
 }
 const auto first=read(uint32_t(image.mappedBase)+out.nativeBinding,4);
 const auto second=read(uint32_t(image.mappedBase)+out.nativeBinding,4);
 Require(first.size()==4&&second==first&&Word(first,0)==nativeSubmit,"modern_submission_native_target_disagrees");
}
}
