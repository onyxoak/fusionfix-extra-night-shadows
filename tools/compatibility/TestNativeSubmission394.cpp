// Offline fixture: authenticates official callback bytes and executes their
// argument-forwarding bodies in owned memory. Never loads/injects the ASI.
#define NOMINMAX
#include "../../source/standalone-pe.hpp"
#include "../../source/FusionNativeSubmission394.hpp"
#include "../../source/FusionCopyPattern403.hpp"
#include <cassert>
#include <bit>
#include <iostream>
using namespace onyxoak;
using namespace fusion_native394;
namespace {
using Submit=void(__cdecl*)(int,int,uint32_t,int,int,int,int,int,int,int,int,int,int,int,int,int);
std::array<int,16> captured{};unsigned captures{};int enabled{};
void __cdecl Capture(int a,int b,uint32_t f,int d,int e,int p,int c,int i,int t,int x,int r,int n,int o,int q,int s,int k) {
 captured={a,b,int(f),d,e,p,c,i,t,x,r,n,o,q,s,k};++captures;
}
void Put(std::vector<uint8_t>& bytes,size_t at,uint32_t value){assert(at+4<=bytes.size());std::memcpy(bytes.data()+at,&value,4);}
template<class Function> void Refuses(Function fn,const char* reason) {
 bool refused=false;try{fn();}catch(const std::exception& e){refused=std::string(e.what())==reason;if(!refused)std::cerr<<"Unexpected refusal: "<<e.what()<<"\n";}
 assert(refused);
}
void ExecuteBodies(const std::vector<uint8_t>& raw) {
 pe::Image size(raw);auto* memory=static_cast<uint8_t*>(VirtualAlloc(nullptr,size.bytes.size(),MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));assert(memory);
 pe::Image image(raw,reinterpret_cast<uintptr_t>(memory));auto found=DiscoverSubmission(image);
 // Skip ONLY the compiler's thread-static initialization gate in this owned
 // fixture. No game code or live module is touched; GetRef is never called.
 // The real forwarding bodies, flag branches, scales and stack cleanup remain.
 for(auto entry:{found.player,found.npc}) {
  const uint8_t tls[]{0x64,0xa1,0x2c,0,0,0};assert(!std::memcmp(image.bytes.data()+entry+0x23,tls,sizeof(tls)));
  std::fill_n(image.bytes.data()+entry+0x23,0x20,uint8_t(0x90));
 }
 Put(image.bytes,found.nativeBinding,uint32_t(reinterpret_cast<uintptr_t>(&Capture)));
 Put(image.bytes,found.playerSetting,uint32_t(reinterpret_cast<uintptr_t>(&enabled)));
 Put(image.bytes,found.npcSetting,uint32_t(reinterpret_cast<uintptr_t>(&enabled)));
 float camera[3]{50.f,-30.f,12.f};std::memcpy(image.bytes.data()+found.camera,camera,sizeof(camera));
 float rangeSquared{};std::memcpy(&rangeSquared,image.bytes.data()+found.trafficRangeSquared,4);
 std::memcpy(memory,image.bytes.data(),image.bytes.size());
 for(const auto& section:image.sections)if(section.Characteristics&IMAGE_SCN_MEM_EXECUTE){DWORD old{};assert(VirtualProtect(memory+section.VirtualAddress,section.Misc.VirtualSize,PAGE_EXECUTE_READ,&old));}
 assert(FlushInstructionCache(GetCurrentProcess(),memory,image.bytes.size()));
 unsigned cases=0;
 for(int setting:{0,1})for(uint32_t flags:{0u,4u,0x104u,0x504u,0xffffffffu})for(int key:{0,1,0x12345679,-1})for(float radius:{0.f,10.f,75.f})for(float intensity:{0.f,.25f,2.f}) {
  enabled=setting;
  float position[3]{50.f,-30.f,12.f};
  std::array<int,16> words{11,2,int(flags),44,55,int(reinterpret_cast<uintptr_t>(position)),77,std::bit_cast<int>(intensity),99,110,std::bit_cast<int>(radius),132,143,154,165,key};
  for(bool player:{true,false})for(bool inRange:{true,false}) {
   position[0]=camera[0]+(inRange?0.f:std::sqrt(rangeSquared)*2.f);
   auto expected=words;
   if(!setting||(!player&&!inRange))expected[2]&=~4;
   if(player){expected[7]=std::bit_cast<int>(intensity*1.2f);expected[10]=std::bit_cast<int>(radius*1.5f);}
   captured={};captures=0;auto fn=reinterpret_cast<Submit>(memory+(player?found.player:found.npc));
   fn(words[0],words[1],uint32_t(words[2]),words[3],words[4],words[5],words[6],words[7],words[8],words[9],words[10],words[11],words[12],words[13],words[14],words[15]);
   assert(captures==1&&captured==expected);++cases;
  }
 }
 assert(VirtualFree(memory,0,MEM_RELEASE));std::cout<<"native_forwarding_cases="<<cases<<" fixture_tls_gate_skipped=1 module_initialization_tested=0\n";
}
}
int main(int argc,char** argv) {
 static_assert(sizeof(void*)==4);if(argc!=2)return 2;
 try {
  const auto raw=pe::Read(argv[1]);std::cout<<"fixture_sha256="<<pe::Hash(raw)<<"\n";
  for(uint32_t base:{0x10000000u,0x73000000u}) {
   pe::Image image(raw,base);const auto found=DiscoverSubmission(image);
   const auto copier=fusion_discovery218::Match(image,fusion_copy403::copyPattern);
   for(const auto& pattern:{fusion_copy403::trafficPattern,fusion_copy403::flagsPattern,fusion_copy403::entityPattern,fusion_copy403::effectPattern,fusion_copy403::orderedPattern})assert(fusion_discovery218::Match(image,pattern));
   assert(fusion_discovery218::Match(image,fusion_copy403::poolPattern));
   assert(pe::U32(image.bytes.data()+copier+0x67)==pe::U32(image.bytes.data()+copier+0x56)+4);
   for(const size_t offset:{size_t(0x73),size_t(0xf0),size_t(0x1a0)}){
    auto mutation=image;mutation.bytes[copier+offset]^=1;
    Refuses([&]{(void)fusion_discovery218::Match(mutation,fusion_copy403::copyPattern);},"fusionfix_integration_modern_copy403_code_not_found");
   }
   std::cout<<std::hex<<"base="<<base<<" player="<<found.player<<" npc="<<found.npc<<" native_binding="<<found.nativeBinding<<std::dec<<"\n";
   fusion_submit275::Installed installed{found.player,found.npc};(void)DiscoverSubmission(image,&installed);
   std::swap(installed.player,installed.npc);Refuses([&]{(void)DiscoverSubmission(image,&installed);},"modern_submission_installed_roles_disagree");
   auto changed=image;Put(changed.bytes,found.npc+0xf2,base+found.playerSetting);
   Refuses([&]{(void)DiscoverSubmission(changed);},"modern_submission_native_binding_disagrees");
   changed=image;Put(changed.bytes,found.playerReach,0x40000000u);
   Refuses([&]{(void)DiscoverSubmission(changed);},"modern_submission_player_scales_changed");
   changed=image;Put(changed.bytes,found.npc+0x13a,base+found.playerReach);
   Refuses([&]{(void)DiscoverSubmission(changed);},"modern_submission_setting_name_disagrees");
   changed=image;Put(changed.bytes,found.npc+0x146,pe::U32(changed.bytes.data()+found.npc+0x146)+16);
   Refuses([&]{(void)DiscoverSubmission(changed);},"modern_submission_getref_disagrees");
   constexpr uint32_t native=0xabc123;
   changed=image;Put(changed.bytes,found.nativeBinding,native);
   auto read=[&](uint32_t at,size_t n){if(at<base||uint64_t(at-base)+n>changed.bytes.size())return std::vector<uint8_t>{};return std::vector<uint8_t>(changed.bytes.begin()+at-base,changed.bytes.begin()+at-base+n);};
   ValidateSubmissionLive(image,found,native,read);
   Refuses([&]{ValidateSubmissionLive(image,found,native+1,read);},"modern_submission_native_target_disagrees");
   changed.bytes[found.player]^=1;Refuses([&]{ValidateSubmissionLive(image,found,native,read);},"modern_submission_live_code_or_constants_changed");
   changed=image;Put(changed.bytes,found.nativeBinding,native);unsigned reads=0;
   auto race=[&](uint32_t at,size_t n){auto bytes=read(at,n);if(at==base+found.nativeBinding&&++reads==2)bytes[0]^=1;return bytes;};
   Refuses([&]{ValidateSubmissionLive(image,found,native,race);},"modern_submission_native_target_disagrees");
  }
  ExecuteBodies(raw);std::cout<<"discovery_and_live_refusal_cases=passed game_access=0\n";
 }catch(const std::exception& e){std::cerr<<e.what()<<"\n";return 1;}
}
