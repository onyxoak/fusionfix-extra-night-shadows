// Execute only the official wrapper in owned memory. External/native/camera
// and mutex boundaries are inert fixture functions, not a game/GPU emulator.
#define NOMINMAX
#include "../../source/standalone-pe.hpp"
#include "../../source/FusionNativeManager399.hpp"
#include <cassert>
#include <iostream>
#include <cstdlib>
using namespace onyxoak;using namespace fusion_manager399;
namespace {
void Put(std::vector<uint8_t>& data,size_t at,uint32_t v){assert(at+4<=data.size());std::memcpy(data.data()+at,&v,4);}
uint32_t U(const void* p){uint32_t v{};std::memcpy(&v,p,4);return v;}
void W(void* p,uint32_t value){std::memcpy(p,&value,4);}
template<class F> void Refuses(F f,const char* code){bool refused{};try{f();}catch(const std::exception& e){refused=std::string(e.what())==code;if(!refused)std::cerr<<e.what()<<'\n';}assert(refused);}
std::array<uint8_t,8*0x110> slots;
uint8_t* mapped{};Bindings current;
uint32_t cut{},previous{},previousCount{},nativeCalls{},skipCalls{},beginCalls{};
uint32_t oldPrevious=0x12345678,oldCount=321;
bool __cdecl Begin(){++beginCalls;return cut!=0;}
int __cdecl Lock(void*){return 0;}
void __cdecl Unlock(void*){}
void __cdecl Native(){
 ++nativeCalls;
 assert(previous==(cut?uint32_t(reinterpret_cast<uintptr_t>(mapped+0x554860)):oldPrevious));
 assert(previousCount==(cut?17:oldCount));
 for(unsigned i=1;i<8;++i){assert(slots[i*0x110+0xed]==1&&U(slots.data()+i*0x110+0xf8)==100+i);}
 // Selection fills a new packet. Projection construction belongs to a later
 // native phase and is intentionally not fabricated by the observer.
 W(slots.data()+0x110+0xf8,999);
}
void __cdecl Skip(){++skipCalls;assert(nativeCalls==1&&previous==oldPrevious&&previousCount==oldCount);}
void Execute(const std::vector<uint8_t>& raw){
 pe::Image size(raw);mapped=static_cast<uint8_t*>(VirtualAlloc(nullptr,size.bytes.size(),MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));assert(mapped);
 pe::Image image(raw,reinterpret_cast<uintptr_t>(mapped));const auto owner=fusion_owner396::Discover(image);const auto atlas=fusion_atlas397::Discover(image);current=Discover(image,owner,atlas);
 const auto branch=[&](uint32_t at,auto fn){image.bytes[at]=0xe9;Put(image.bytes,at+1,uint32_t(reinterpret_cast<uintptr_t>(fn))-uint32_t(image.mappedBase+at+5));};
 const auto target=[&](uint32_t operand){return uint32_t(operand+4+fusion_discovery218::Word(image.bytes,operand));};
 branch(target(current.update+0x15e),Begin);branch(target(current.update+0x198),Lock);branch(target(current.update+0x1db),Unlock);branch(current.skip,Skip);
 Put(image.bytes,current.native,uint32_t(reinterpret_cast<uintptr_t>(&Native)));Put(image.bytes,current.native+4,16);
 Put(image.bytes,current.slots,uint32_t(reinterpret_cast<uintptr_t>(slots.data())));
 Put(image.bytes,0x551214,uint32_t(reinterpret_cast<uintptr_t>(&previous)));Put(image.bytes,0x551218,uint32_t(reinterpret_cast<uintptr_t>(&previousCount)));Put(image.bytes,0x554854,17);
 image.bytes[0x550c25]=0; // Recovery-fade path is not this bounded fixture.
 std::memcpy(mapped,image.bytes.data(),image.bytes.size());
 for(const auto& s:image.sections)if(s.Characteristics&IMAGE_SCN_MEM_EXECUTE){DWORD old{};assert(VirtualProtect(mapped+s.VirtualAddress,s.Misc.VirtualSize,PAGE_EXECUTE_READ,&old));}
 assert(FlushInstructionCache(GetCurrentProcess(),mapped,image.bytes.size()));
 auto update=reinterpret_cast<void(__cdecl*)()>(mapped+current.update);
 for(cut=0;cut<2;++cut){
  slots.fill(0);nativeCalls=skipCalls=beginCalls=0;previous=oldPrevious;previousCount=oldCount;
  W(slots.data()+0x110+0x14,0x429a0000); // Retained projection sentinel, not a new map.
  for(unsigned i=1;i<8;++i)W(mapped+current.skipped+i*4,100+i);
  update();assert(nativeCalls==1&&skipCalls==1&&beginCalls==1&&previous==oldPrevious&&previousCount==oldCount);
  for(unsigned i=1;i<8;++i)assert(U(mapped+current.skipped+i*4)==0);
  assert(U(slots.data()+0x110+0xf8)==999&&U(slots.data()+0x110+0x14)==0x429a0000);
 }
 assert(VirtualFree(mapped,0,MEM_RELEASE));mapped=nullptr;
}
}
int main(int argc,char** argv){
 _set_abort_behavior(0,_WRITE_ABORT_MSG|_CALL_REPORTFAULT);SetErrorMode(SEM_NOGPFAULTERRORBOX);
 static_assert(sizeof(void*)==4);if(argc!=2)return 2;
 try{
  const auto raw=pe::Read(argv[1]);std::cout<<"fixture_sha256="<<pe::Hash(raw)<<'\n';
  for(uint32_t base:{0x10000000u,0x73000000u}){
   pe::Image image(raw,base);const auto owner=fusion_owner396::Discover(image);const auto atlas=fusion_atlas397::Discover(image);const auto b=Discover(image,owner,atlas);
   auto changed=image;Put(changed.bytes,b.update+manager_slotsOperands[1],base+b.cache);
   Refuses([&]{(void)Discover(changed,owner,atlas);},"modern_manager399_repeated_bindings_disagree");
   changed=image;Put(changed.bytes,b.update+manager_skippedOperands[1][0],base+b.skipped+8);
   Refuses([&]{(void)Discover(changed,owner,atlas);},"modern_manager399_skipped_bindings_disagree");
   auto wrong=owner;wrong.slotsBinding+=4;Refuses([&]{(void)Discover(image,wrong,atlas);},"modern_manager399_owner_or_atlas_bindings_disagree");
   const uint32_t game=0x400000,tramp=0x30000,entry=game+fusionfix::shadows::ce::allocation::SelectionRva;
   std::array<uint8_t,6> hook{0xe9,0,0,0,0,0x90};uint32_t delta=tramp+11-entry-5;std::memcpy(hook.data()+1,&delta,4);
   std::array<uint8_t,16> code{0x55,0x8b,0xec,0x83,0xe4,0xf0,0xe9,0,0,0,0,0xe9,0,0,0,0};
   delta=entry+6-tramp-11;std::memcpy(code.data()+7,&delta,4);delta=base+b.update-tramp-16;std::memcpy(code.data()+12,&delta,4);
   changed=image;Put(changed.bytes,b.native,tramp);Put(changed.bytes,b.native+4,16);Put(changed.bytes,b.frame,game+fusionfix::shadows::ce::FrameCounterRva);Put(changed.bytes,b.slots,game+0xd9f100);
   const auto read=[&](uint32_t at,size_t n){
    if(at==entry&&n==hook.size())return std::vector<uint8_t>(hook.begin(),hook.end());if(at==tramp&&n==code.size())return std::vector<uint8_t>(code.begin(),code.end());
    if(at<base||uint64_t(at-base)+n>changed.bytes.size())return std::vector<uint8_t>{};return std::vector<uint8_t>(changed.bytes.begin()+at-base,changed.bytes.begin()+at-base+n);
   };
   ValidateLive(image,b,game,read);assert(ValidateInstalled(b,base,game,read)==tramp);
   code[0]^=1;Refuses([&]{(void)ValidateInstalled(b,base,game,read);},"modern_manager399_native_trampoline_unrecognized");code[0]^=1;
   code[7]^=1;Refuses([&]{(void)ValidateInstalled(b,base,game,read);},"modern_manager399_native_trampoline_unrecognized");code[7]^=1;
   hook[1]^=1;Refuses([&]{(void)ValidateInstalled(b,base,game,read);},"modern_manager399_installed_owner_disagrees");hook[1]^=1;
   unsigned calls{};const auto race=[&](uint32_t at,size_t n){auto value=read(at,n);if(at==entry&&++calls==2)value[1]^=1;return value;};
   Refuses([&]{(void)ValidateInstalled(b,base,game,race);},"modern_manager399_hook_changed_during_read");
   changed.bytes[b.update]^=1;Refuses([&]{ValidateLive(image,b,game,read);},"modern_manager399_live_code_changed");
   std::cout<<std::hex<<"base="<<base<<" wrapper="<<b.update<<" skip="<<b.skip<<std::dec<<" refusal_checks=passed\n";
  }
  Execute(raw);std::cout<<"official_wrapper_cases=2 skipped_restoration=7 native_calls_per_update=1 cut_list_restoration=passed game_access=0 graphics_calls=0\n";
 }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
