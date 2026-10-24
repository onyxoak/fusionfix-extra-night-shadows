#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <cassert>
#include <cstdio>
#include <cstring>
#include <array>
#include "safetyhook.hpp"
#include "core/VehicleMapProjection317.hpp"
unsigned callbacks{};
void Observe(SafetyHookContext& regs){
 vehicle_map317::AtlasCommit commit{};
 assert(vehicle_map317::DecodeAtlasCommit({reinterpret_cast<const uint8_t*>(regs.esp),20},commit));
 assert(commit.source==0x200000&&commit.atlas==0x300000&&commit.tile==9&&regs.eax==0x12345678);
 ++callbacks;
}
int main(){
 auto* code=static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_EXECUTE_READWRITE));assert(code);
 size_t used{};const auto byte=[&](uint8_t value){code[used++]=value;};
 const auto word=[&](uint32_t value){std::memcpy(code+used,&value,4);used+=4;};
 byte(0x83);byte(0xEC);byte(0x14);
 unsigned offset{};for(uint32_t value:{0x200000u,0x300000u,9u,4u,0u}){
  byte(0xC7);if(!offset){byte(0x04);byte(0x24);}else{byte(0x44);byte(0x24);byte(uint8_t(offset));}word(value);offset+=4;
 }
 byte(0xB8);word(0x12345678);const auto post=used;
 for(uint8_t value:std::array<uint8_t,8>{0x83,0xC4,0x14,0xC3,0xCC,0xCC,0xCC,0xCC})byte(value);
 FlushInstructionCache(GetCurrentProcess(),code,used);
 using Function=uint32_t(__cdecl*)();const auto invoke=reinterpret_cast<Function>(code);
 assert(invoke()==0x12345678&&!callbacks);
 auto hook=SafetyHookMid::create(code+post,Observe,SafetyHookMid::StartDisabled);
 assert(hook);assert(hook->original_bytes().size()==5);
 const std::array<uint8_t,5> expected{0x83,0xC4,0x14,0xC3,0xCC};assert(!std::memcmp(hook->original_bytes().data(),expected.data(),5));
 assert(invoke()==0x12345678&&!callbacks);assert(hook->enable());
 for(unsigned i=0;i<64;++i){uintptr_t before{},after{};__asm mov before,esp
  assert(invoke()==0x12345678);__asm mov after,esp
  assert(before==after);
 }
 assert(callbacks==64);assert(hook->disable());assert(invoke()==0x12345678&&callbacks==64);
 hook->reset();assert(!std::memcmp(code+post,expected.data(),5));assert(VirtualFree(code,0,MEM_RELEASE));
 puts("PASS317 actual x86 SafetyHookMid post-call ADD ESP14/RET/INT3 stolen5: creation, argument decode,64callbacks, native EAX/ESP return, disable and original-byte restore; no game hook");
}
