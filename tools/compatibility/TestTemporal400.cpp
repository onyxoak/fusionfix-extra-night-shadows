// Run the official temporal install/draw bodies in owned memory. Only the two
// memory-write helper boundaries are stubbed; no game, graphics or driver calls.
#define NOMINMAX
#include "../../source/standalone-pe.hpp"
#include "../../source/FusionTemporal400.hpp"
#include <cassert>
#include <iostream>
using namespace onyxoak;using namespace fusion_temporal400;
namespace {
uint32_t U(const void* p){uint32_t value{};std::memcpy(&value,p,4);return value;}
void W(void* p,uint32_t value){std::memcpy(p,&value,4);}
uint32_t __fastcall Prepare(void* self,void*,uint32_t address){W(self,address);return uint32_t(uintptr_t(self));}
void __cdecl Write(uint32_t* address,uint32_t value,uint32_t permission){assert(permission==1);*address=value;}
struct Device {uint32_t table{},backing{};};
std::array<uint32_t,119> rawTable,proxyTable,decoyTable;Device rawDevice,proxyDevice,decoy;
uint32_t seen{};
HRESULT __stdcall Draw(void* device,uint32_t,int,uint32_t,uint32_t,uint32_t,uint32_t){seen=uint32_t(uintptr_t(device));return device==&rawDevice?S_OK:E_FAIL;}
void Execute(const std::vector<uint8_t>& raw){
 pe::Image size(raw);auto mapped=static_cast<uint8_t*>(VirtualAlloc(nullptr,size.bytes.size(),MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));assert(mapped);
 pe::Image image(raw,uintptr_t(mapped));const auto b=Discover(image);const auto base=uint32_t(uintptr_t(mapped));
 const auto branch=[&](uint32_t at,auto fn){image.bytes[at]=0xe9;const auto delta=uint32_t(uintptr_t(fn))-base-at-5;W(image.bytes.data()+at+1,delta);};
 for(auto operand:{b.install+0x4f,b.install+0x54}){const auto target=uint32_t(operand+4+U(image.bytes.data()+operand));if(operand==b.install+0x4f)branch(target,Prepare);else branch(target,Write);}
 // Copy the installed ScriptHook forwarding shape into owned executable memory.
 // It expects a proxy with the backing device at +4, exactly as in the crash.
 static constexpr uint8_t forwarding[]{0x8b,0x44,0x24,0x04,0x8b,0x40,0x04,0x8b,0x08,0x89,0x44,0x24,0x04,0x8b,0x81,0x48,0x01,0x00,0x00,0xff,0xe0};
 auto wrapper=static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));assert(wrapper);std::memcpy(wrapper,forwarding,sizeof(forwarding));DWORD old{};assert(VirtualProtect(wrapper,4096,PAGE_EXECUTE_READ,&old));
 uint32_t root{};W(image.bytes.data()+b.deviceReference,uint32_t(uintptr_t(&root)));std::memcpy(mapped,image.bytes.data(),image.bytes.size());
 for(const auto& section:image.sections)if(section.Characteristics&IMAGE_SCN_MEM_EXECUTE)assert(VirtualProtect(mapped+section.VirtualAddress,section.Misc.VirtualSize,PAGE_EXECUTE_READ,&old));
 assert(FlushInstructionCache(GetCurrentProcess(),mapped,image.bytes.size()));assert(FlushInstructionCache(GetCurrentProcess(),wrapper,4096));
 auto install=reinterpret_cast<void(__cdecl*)()>(mapped+b.install);
 const auto read=[&](uint32_t at,void* out,size_t n){SIZE_T got{};return ReadProcessMemory(GetCurrentProcess(),reinterpret_cast<void*>(uintptr_t(at)),out,n,&got)&&got==n;};
 const auto exchange=[&](uint32_t at,uint32_t expected,uint32_t replacement){return uint32_t(InterlockedCompareExchange(reinterpret_cast<volatile LONG*>(uintptr_t(at)),LONG(replacement),LONG(expected)))==expected;};
 const auto original=[&](uint32_t at){return at==uint32_t(uintptr_t(&Draw));};
 for(bool repair:{false,true}){
  rawTable.fill(0);proxyTable.fill(0);decoyTable.fill(0);rawTable[82]=uint32_t(uintptr_t(&Draw));proxyTable[82]=uint32_t(uintptr_t(wrapper));decoyTable[82]=uint32_t(uintptr_t(&Draw));
  decoy={uint32_t(uintptr_t(decoyTable.data())),0};rawDevice={uint32_t(uintptr_t(rawTable.data())),uint32_t(uintptr_t(&decoy))};proxyDevice={uint32_t(uintptr_t(proxyTable.data())),uint32_t(uintptr_t(&rawDevice))};
  W(mapped+b.table,0);W(mapped+b.forward,0);mapped[b.hooked]=0;root=uint32_t(uintptr_t(&rawDevice));install();assert(rawTable[82]==base+b.draw&&U(mapped+b.forward)==uint32_t(uintptr_t(&Draw)));
  root=uint32_t(uintptr_t(&proxyDevice));
  if(repair){
   auto wrong=proxyDevice;proxyDevice.backing=uint32_t(uintptr_t(&decoy));assert(Repair(base,b,uint32_t(uintptr_t(wrapper)),read,exchange,original)==Result::Refused);proxyDevice=wrong;
   assert(rawTable[82]==base+b.draw);
   assert(Repair(base,b,uint32_t(uintptr_t(wrapper)),read,exchange,original)==Result::Restored);
  }
  install();assert(proxyTable[82]==base+b.draw&&U(mapped+b.forward)==uint32_t(uintptr_t(wrapper)));
  seen=0;const auto draw=reinterpret_cast<HRESULT(__stdcall*)(void*,uint32_t,int,uint32_t,uint32_t,uint32_t,uint32_t)>(rawTable[82]);
  const auto result=draw(&rawDevice,4,0,0,3,0,1);
  assert(repair?(result==S_OK&&seen==uint32_t(uintptr_t(&rawDevice))):(result==E_FAIL&&seen==uint32_t(uintptr_t(&decoy))));
  if(repair){const auto proxyDraw=reinterpret_cast<decltype(draw)>(proxyTable[82]);assert(proxyDraw(&proxyDevice,4,0,0,3,0,1)==S_OK&&seen==uint32_t(uintptr_t(&rawDevice)));assert(Repair(base,b,uint32_t(uintptr_t(wrapper)),read,exchange,original)==Result::Unchanged);}
 }
 assert(VirtualFree(wrapper,0,MEM_RELEASE));assert(VirtualFree(mapped,0,MEM_RELEASE));
}
}
int main(int argc,char** argv){
 if(argc!=2)return 2;try{const auto raw=pe::Read(argv[1]);for(uint32_t base:{0x10000000u,0x73000000u}){pe::Image image(raw,base);const auto b=Discover(image);auto changed=image;W(changed.bytes.data()+b.install+0x49,base+b.table);bool refused{};try{(void)Discover(changed);}catch(...){refused=true;}assert(refused);}
 Execute(raw);std::cout<<"official_install_and_draw: broken_forwarding_reproduced; guarded_restoration_correct; foreign_backing_refused; raw_and_proxy_draws_valid; no_game_or_GPU_calls\n";
 }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
