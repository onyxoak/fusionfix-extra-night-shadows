#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <algorithm>
#include <array>
#include <cassert>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <memory>
#include <span>
#include <stdexcept>
#include <string>
#include <vector>
#include "core/VehicleMapProjection317.hpp"
#include "standalone-ownership.hpp"
// The REAL production PrepareHooks body is extracted by CMake. External hook
// creation and paired-shader IO are inert seams; guards/normalization are real.
// Provider ownership is an explicit input certificate, just as in GuardedImage.
namespace ConsumerShadow75 {bool prepared=true;}
namespace ProxyShadows278 {bool prepared=false,postReady372=true;bool PostPrepared372()noexcept{return postReady372;}}
namespace pe {
std::filesystem::path ModulePath(HMODULE){return L"test/GTAIV.exe";}
std::vector<uint8_t> Read(const std::filesystem::path&){return {1};}
std::string Hash(const std::vector<uint8_t>&){return "paired";}
}
namespace box_shader216 {bool SupportsFallback(const std::string& h){return h=="paired";}bool SupportsProxy(const std::string& h){return h=="paired";}}
struct Hook319 {uintptr_t target{};std::vector<uint8_t> bytes;const auto& original_bytes()const{return bytes;}};
struct Image319 {std::vector<uint8_t> bytes;};
uintptr_t game{};std::unique_ptr<Image319> original;std::vector<uint8_t> live319;
bool modernBackend402=false;namespace ModernBackend402 {bool managerContract403=false;}
std::string failure319;unsigned hookPreparations319{};
void Require(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
uint32_t U32(const uint8_t* p){uint32_t v;std::memcpy(&v,p,4);return v;}
std::vector<uint8_t> ReadMemory(uintptr_t at,size_t n){assert(at>=game&&at-game+n<=live319.size());return {live319.begin()+at-game,live319.begin()+at-game+n};}
void Event(unsigned,const char*,const char* reason){failure319=reason;}
namespace VehicleBoxes216 {
bool requested=true,prepared=false,mapPrepared317=false,pairedProxy278=false;uint32_t* builtList{},*drawnList{};
Hook319 handover,mapCopy317,commandProducer317,untrackedCommandProducer317,atlasThunk317,atlasCommit317,atlasCreate317,tempCreate317,resourcesRelease317,resourceReset317;
void Copied317(){}void CommandProduced317(){}void UntrackedCommandProduced317(){}void AtlasThunk317(){}void AtlasCommitted317(){}void ResourceChanged317(){}void Capture(){}
template<class F>void Prepare(Hook319& h,uintptr_t at,F){++hookPreparations319;h.target=at;const auto r=at-game;const bool six=r==0x977fd8||r==0x9781be||r==0x5255c0||r==0x6c2dd0;h.bytes=ReadMemory(at,six?6:5);}
#include "map-prepare319-extracted.inc"
}
void Put(std::vector<uint8_t>& v,size_t at,uint32_t x){assert(at+4<=v.size());std::memcpy(v.data()+at,&x,4);}
void Range(std::vector<uint8_t>& v,const fusionfix::shadows::ce::allocation::detail::GuardedRange& r){std::memcpy(v.data()+r.rva,r.bytes,r.size);for(size_t i=0;i<r.relocationCount;++i){auto at=r.relocationOffsets[i];Put(v,r.rva+at,U32(r.bytes+at)-0x400000+uint32_t(game));}}
void ResetHooks(){using namespace VehicleBoxes216;prepared=mapPrepared317=false;failure319.clear();hookPreparations319=0;for(auto* h:{&handover,&mapCopy317,&commandProducer317,&untrackedCommandProducer317,&atlasThunk317,&atlasCommit317,&atlasCreate317,&tempCreate317,&resourcesRelease317,&resourceReset317})*h={};}
std::vector<uint8_t> Pristine(){namespace ce=fusionfix::shadows::ce;live319.assign(ce::ImageSize,0);game=reinterpret_cast<uintptr_t>(live319.data());auto& v=live319;
 v[0]='M';v[1]='Z';Put(v,0x3c,0x100);Put(v,0x100,0x4550);v[0x104]=0x4c;v[0x105]=1;v[0x106]=2;v[0x114]=0xe0;v[0x118]=0x0b;v[0x119]=1;Put(v,0x118+28,0x400000);Put(v,0x118+56,uint32_t(v.size()));
 const uint8_t submit[]{0xff,0x74,0x24,0x40,0xf3,0x0f,0x10,0x44,0x24,0x38,0xff,0x74,0x24,0x40,0x8b,0x44,0x24,0x14,0xff,0x74,0x24,0x40,0x83,0xe0,0xf7};std::memcpy(v.data()+ce::SubmitRva,submit,sizeof(submit));
 for(unsigned i=0;i<4;++i){auto call=ce::CallRvas[i];const uint8_t prefix[]{0x68,4,uint8_t(i<2?5:1),0,0,0x6a,2,0x6a,0};std::memcpy(v.data()+call-9,prefix,9);v[call]=0xe8;Put(v,call+1,ce::SubmitRva-call-5);v[call+5]=0x83;v[call+6]=0xc4;v[call+7]=0x40;}
 v[0x769f26]=0x3b;v[0x769f27]=5;Put(v,0x769f28,uint32_t(game)+ce::FrameCounterRva);v[0x4d0f82]=0xff;v[0x4d0f83]=5;Put(v,0x4d0f84,uint32_t(game)+ce::FrameCounterRva);
 for(const auto& range:ce::allocation::detail::GuardedRanges)Range(v,range);for(const auto& range:vehicle_map317::detail::Ranges)Range(v,range);
 std::memcpy(v.data()+0x2c3a0,gpu39::ResetBytes,sizeof(gpu39::ResetBytes));for(auto at:gpu39::ResetRelocs)Put(v,0x2c3a0+at,U32(gpu39::ResetBytes+at)-0x400000+uint32_t(game));
 const auto at=0x6c2dd0;v[at]=0x8b;v[at+1]=0x0d;v[at+6]=0x33;v[at+7]=0xc0;v[at+15]=0xa1;Put(v,at+16,uint32_t(game)+0xc3eedc);
 const auto dr=0x6bece7;v[dr]=0x81;v[dr+1]=0xc6;v[dr+6]=0x89;v[dr+7]=0x35;Put(v,dr+8,uint32_t(game)+0xc3eed0);
 v[0x525b34]=0x68;Put(v,0x525b35,0x1000);original=std::make_unique<Image319>();original->bytes=v;assert(vehicle_map317::ValidateMappedImage(v.data(),v.size(),game));return v;
}
int main(){using namespace VehicleBoxes216;using namespace onyxoak;auto baseline=Pristine();std::vector<OwnedPatch> patches;
 for(auto rva:{0x63dfeau,0x63e1cau,0x63dfffu,0x63e1dfu,0x527bd4u,0x4d0f82u}){const unsigned n=rva==0x527bd4?8:rva==0x4d0f82?6:5;OwnedPatch p;p.kind=rva==0x527bd4?PatchKind::Admission:rva==0x4d0f82?PatchKind::FrameCounter:PatchKind::HeadlightCall;p.rva=rva;p.originalRelocated.assign(baseline.begin()+rva,baseline.begin()+rva+n);live319[rva]=rva==0x527bd4||rva==0x4d0f82?0xe9:0xe8;Put(live319,rva+1,0x123456);p.expectedInstalled.assign(live319.begin()+rva,live319.begin()+rva+n);p.ownershipVerified=true;patches.push_back(p);}
 assert(!vehicle_map317::ValidateMappedImage(live319.data(),live319.size(),game));auto normalized=NormalizeForOriginalGuards(live319,patches,true,true);assert(normalized&&normalized.bytes==baseline);
 // The real new startup guard must refuse before any native handoff/exclusion
 // hooks are prepared when the separately authenticated shared post is absent.
 ProxyShadows278::postReady372=false;ResetHooks();PrepareHooks(normalized.bytes);
 assert(!prepared&&!mapPrepared317&&!hookPreparations319&&failure319=="boxes372_post_draw_unavailable");
 ProxyShadows278::postReady372=true;
 ResetHooks();PrepareHooks(normalized.bytes);assert(prepared&&mapPrepared317&&hookPreparations319==10&&failure319.empty());
 for(const auto& range:vehicle_map317::detail::Ranges){live319[range.rva]^=1;ResetHooks();PrepareHooks(normalized.bytes);assert(!prepared&&!mapPrepared317&&!hookPreparations319&&failure319=="boxes319_live_map_layout_changed");live319[range.rva]^=1;}
 live319[0x2c3a6]^=1;ResetHooks();PrepareHooks(normalized.bytes);assert(!prepared&&!hookPreparations319&&failure319=="boxes317_reset_layout_changed");live319[0x2c3a6]^=1;
 auto bad=normalized.bytes;bad[0x63dfea+1]^=1;ResetHooks();PrepareHooks(bad);assert(!prepared&&!hookPreparations319&&failure319=="boxes319_normalized_map_layout_changed");
 auto unaudited=patches;unaudited[0].ownershipVerified=false;assert(!NormalizeForOriginalGuards(live319,unaudited,true,true));live319[patches[0].rva+1]^=1;assert(!NormalizeForOriginalGuards(live319,patches,true,true));live319[patches[0].rva+1]^=1;assert(!NormalizeForOriginalGuards(live319,patches,true,false));
 ResetHooks();PrepareHooks(normalized.bytes);assert(prepared&&hookPreparations319==10);
 modernBackend402=true;ModernBackend402::managerContract403=false;
 ResetHooks();PrepareHooks(normalized.bytes);assert(!prepared&&!hookPreparations319&&failure319=="boxes319_normalized_map_layout_changed");
 ModernBackend402::managerContract403=true;
 ResetHooks();PrepareHooks(normalized.bytes);assert(prepared&&mapPrepared317&&hookPreparations319==10);
 for(const auto& range:vehicle_map317::detail::Ranges){live319[range.rva]^=1;ResetHooks();PrepareHooks(normalized.bytes);assert(!prepared&&!mapPrepared317&&!hookPreparations319&&failure319=="boxes319_live_map_layout_changed");live319[range.rva]^=1;}
 std::cout<<"PASS319 actual Prepare: real ownership normalization, legacy raw-overlay refusal,10 prepared hooks, every live map range/Reset refusal, bad normalized guard and unaudited/changed/not-ready provider refusal; no game hooks or visual proof.\n";
}
