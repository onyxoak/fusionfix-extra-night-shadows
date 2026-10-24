#define NOMINMAX
#include "standalone-pe.hpp"
#include "FusionDiscovery218.hpp"
#include <cassert>
#include <iostream>
#include <map>

using namespace onyxoak;
namespace {
constexpr uint32_t Game=0x400000,Submit=Game+0x6bcc50;
constexpr std::array<uint32_t,4> Sites{0x63dfea,0x63e1ca,0x63dfff,0x63e1df};
std::vector<uint8_t> Branch(uint8_t op,uint32_t at,uint32_t to){
 std::vector<uint8_t> bytes{op,0,0,0,0};const auto relative=uint32_t(to-at-5);
 std::memcpy(bytes.data()+1,&relative,4);return bytes;
}
template<class Function> void Refuses(Function function,const char* expected){
 bool refused=false;try{function();}catch(const std::exception& error){refused=std::string(error.what())==expected;}
 assert(refused);
}
using SubmitFunction=void(__cdecl*)(int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int);
std::array<int,16> captured;
uint8_t nativeHead;
void __cdecl Capture(int a,int b,int c,int d,int e,int f,int g,int h,int i,int j,int k,int l,int m,int n,int o,int p){captured={a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p};}
void NativeEquivalence(){
 static_assert(sizeof(void*)==4);
 auto* code=static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));assert(code);
 auto slot=reinterpret_cast<uintptr_t>(&Capture);
 const auto head=reinterpret_cast<uintptr_t>(&nativeHead),indirect=reinterpret_cast<uintptr_t>(&slot);
 for(unsigned variant=0;variant<2;++variant){
  auto* entry=code+variant*64;
  std::memcpy(entry,fusion_discovery218::player_bytes,sizeof(fusion_discovery218::player_bytes));
  std::memcpy(entry+5,&head,4);std::memcpy(entry+24,&indirect,4);
  if(variant)entry[21]=0xc9; // LEAVE and POP EBP are equivalent with this zero-local frame.
 }
 DWORD previous{};assert(VirtualProtect(code,4096,PAGE_EXECUTE_READ,&previous));
 assert(FlushInstructionCache(GetCurrentProcess(),code,4096));
 for(uint8_t headValue:{uint8_t(0),uint8_t(1)})for(int flags:{0,4,0x104,0x504}){
  nativeHead=headValue;std::array<int,16> expected{1,2,flags,4,5,6,7,8,9,10,11,12,13,14,15,16};
  if(!headValue)expected[2]&=~4;
  for(unsigned variant=0;variant<2;++variant){
   captured={};reinterpret_cast<SubmitFunction>(code+variant*64)(1,2,flags,4,5,6,7,8,9,10,11,12,13,14,15,16);
   assert(captured==expected);
  }
 }
 assert(VirtualFree(code,0,MEM_RELEASE));
}
}
int main(int argc,char** argv){
 assert(argc==4);const pe::Image original(pe::Read(argv[1]),Game);
 for(unsigned fixture=2;fixture<4;++fixture)for(uint32_t base:{0x10000000u,0x73000000u}){
  pe::Image image(pe::Read(argv[fixture]),base);
  const auto old=fusion_discovery218::Discover(image);
  std::map<uint32_t,std::vector<uint8_t>> memory;
  const auto populate=[&](bool relays){memory.clear();
   for(unsigned i=0;i<Sites.size();++i){const auto target=base+(i<2?old.player:old.npc);
    const auto relay=0x210000u+i*32;
    memory[Game+Sites[i]]=Branch(0xe8,Game+Sites[i],relays?relay:target);
    if(relays)memory[relay]=Branch(0xe9,relay,target);
   }
  };
  const auto read=[&](uint32_t at,size_t size){
   const auto it=memory.find(at);
   if(it!=memory.end()){if(it->second.size()<size)return std::vector<uint8_t>{};return std::vector<uint8_t>(it->second.begin(),it->second.begin()+size);}
   if(at<base||uint64_t(at-base)+size>image.bytes.size())return std::vector<uint8_t>{};
   return std::vector<uint8_t>(image.bytes.begin()+at-base,image.bytes.begin()+at-base+size);
  };
  for(bool relays:{false,true}){
   populate(relays);
   const auto bound=fusion_submit275::ReadInstalled(image,Game,original.bytes,Submit,Sites,read);
   assert(bound.player==old.player&&bound.npc==old.npc);
   const auto found=fusion_discovery218::Discover(image,&bound);
   assert(found.player==old.player&&found.npc==old.npc&&found.head==old.head);
   fusion_discovery218::ValidateLive(image,found,read);
  }
  // A valid native-ABI epilogue variant reproduces the public missing-code
  // failure in strict discovery; installed hook discovery accepts it instead.
  populate(false);auto variant=image;assert(variant.bytes[old.player+21]==0x5d);
  variant.bytes[old.player+21]=0xc9;
  Refuses([&]{(void)fusion_discovery218::Discover(variant);},"fusionfix_integration_player_code_not_found");
  const auto bound=fusion_submit275::ReadInstalled(variant,Game,original.bytes,Submit,Sites,read);
  const auto accepted=fusion_discovery218::Discover(variant,&bound);
  assert(accepted.player==old.player&&accepted.extra==old.extra&&accepted.head==old.head);
  const auto variantRead=[&](uint32_t at,size_t size){return std::vector<uint8_t>(variant.bytes.begin()+at-base,variant.bytes.begin()+at-base+size);};
  fusion_discovery218::ValidateLive(variant,accepted,variantRead);
  Refuses([&]{fusion_discovery218::ValidateLive(variant,accepted,read);},"fusionfix_integration_required_code_modified");

  populate(false);memory[Game+Sites[1]]=Branch(0xe8,Game+Sites[1],base+old.npc);
  Refuses([&]{(void)fusion_submit275::ReadInstalled(image,Game,original.bytes,Submit,Sites,read);},"fusionfix_integration_submit_call_pairs_disagree");
  populate(false);memory[Game+Sites[0]][0]=0xe9;
  Refuses([&]{(void)fusion_submit275::ReadInstalled(image,Game,original.bytes,Submit,Sites,read);},"fusionfix_integration_submit_call_missing");
  populate(true);memory[0x210000][0]=0x90;
  Refuses([&]{(void)fusion_submit275::ReadInstalled(image,Game,original.bytes,Submit,Sites,read);},"fusionfix_integration_submit_relay_unrecognized");
  populate(true);memory[0x210000]=Branch(0xe9,0x210000,0x210100);memory[0x210100]=Branch(0xe9,0x210100,base+old.player);
  Refuses([&]{(void)fusion_submit275::ReadInstalled(image,Game,original.bytes,Submit,Sites,read);},"fusionfix_integration_submit_callback_not_in_owner");
  populate(false);unsigned firstReads=0;
  auto racing=[&](uint32_t at,size_t size){if(at==Game+Sites[0]&&++firstReads==2)return Branch(0xe8,at,base+old.npc);return read(at,size);};
  Refuses([&]{(void)fusion_submit275::ReadInstalled(image,Game,original.bytes,Submit,Sites,racing);},"fusionfix_integration_submit_hooks_changed_during_read");
  populate(false);auto badOriginal=original.bytes;badOriginal[Sites[0]]=0x90;
  Refuses([&]{(void)fusion_submit275::ReadInstalled(image,Game,badOriginal,Submit,Sites,read);},"fusionfix_integration_native_submit_call_changed");
  populate(false);memory[Game+Sites[0]].resize(1);
  Refuses([&]{(void)fusion_submit275::ReadInstalled(image,Game,original.bytes,Submit,Sites,read);},"fusionfix_integration_submit_hook_unreadable");
  fusion_submit275::Installed invalid{uint32_t(image.bytes.size()),old.npc};
  Refuses([&]{(void)fusion_discovery218::Discover(image,&invalid);},"fusionfix_integration_installed_submit_code_out_of_range");
 }
 NativeEquivalence();
 std::cout<<"PASS275 installed direct/relay call pairs on official fixtures at two bases; equivalent player epilogue executes with all16 native arguments; strict discovery reproduces missing-code error; foreign/changed/incomplete hooks and live-code mismatch refused\n";
}
