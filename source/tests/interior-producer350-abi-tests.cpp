#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <cstdio>
#include "standalone-pe.hpp"
// Execute the actual CE caller's owner flag extraction/PUSH order and the
// actual callee's EBP+34/+38 flag construction. Only the irrelevant effect
// activation/getter body is omitted; no hand-invented ABI argument mapping.
int main(int argc,char** argv){
 assert(argc==2);onyxoak::pe::Image image(onyxoak::pe::Read(argv[1]));
 constexpr uint8_t calleePrologue[]{0x55,0x8b,0xec};assert(!memcmp(image.bytes.data()+0x81e200,calleePrologue,sizeof(calleePrologue)));
 constexpr uint8_t callerStaticPush[]{0xff,0x74,0x24,0x34};assert(!memcmp(image.bytes.data()+0x81e16e,callerStaticPush,sizeof(callerStaticPush)));
 constexpr uint8_t calleeStaticRead[]{0x80,0x7d,0x34,0};assert(!memcmp(image.bytes.data()+0x81e5be,calleeStaticRead,sizeof(calleeStaticRead)));
 auto* code=static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_EXECUTE_READWRITE));assert(code);
 size_t used=0;const auto bytes=[&](std::initializer_list<uint8_t> v){for(auto b:v)code[used++]=b;};
 const auto native=[&](size_t at,size_t n){memcpy(code+used,image.bytes.data()+at,n);used+=n;};
 // stdcall(owner,descriptor,model); save the same ESI/EDI source registers and
 // establish ordinary writable caller locals at S before the native span.
 bytes({0x55,0x8b,0xec,0x56,0x57,0x81,0xec,0,1,0,0,0x8b,0x75,8,0x8b,0x7d,0x0c,0x8b,0x45,0x10,0x89,0x44,0x24,0x2c});
 native(0x81e12e,0x81e1a4-0x81e12e);
 bytes({0xe8});const auto displacement=used;used+=4;const auto after=used;
 bytes({0x83,0xc4,0x34,0x81,0xc4,0,1,0,0,0x5f,0x5e,0x5d,0xc2,0x0c,0});
 const auto callee=used;const int32_t delta=int32_t(callee-after);memcpy(code+displacement,&delta,4);
 bytes({0x55,0x8b,0xec,0x83,0xec,0x20});
 native(0x81e5be,0x81e5f6-0x81e5be);bytes({0x8b,0xc1,0x8b,0xe5,0x5d,0xc3});FlushInstructionCache(GetCurrentProcess(),code,used);
 using Emit=uint32_t(__stdcall*)(void*,void*,void*);const auto emit=reinterpret_cast<Emit>(code);
 std::array<uint8_t,0x80> owner{},descriptor{},model{};
 const auto put=[](auto& a,size_t at,uint32_t v){memcpy(a.data()+at,&v,4);};
 const auto observed=[&](uint32_t ownerFlags,uint32_t authored){put(owner,0x28,ownerFlags);put(descriptor,0x4c,authored);return emit(owner.data(),descriptor.data(),model.data());};
 for(uint32_t flags=0;flags<256;++flags)for(uint32_t authored:{0u,0x4000u,0x8000u,0xc000u}){
  const auto actual=observed(flags,authored);const auto expected=1u|((flags&4u)&&(authored&0x4000u)?2u:0u)|((flags&8u)&&(authored&0x8000u)?4u:0u);assert(actual==expected);
 }
 // Actual captured hospital owner flags: bit1 clear, bit2 and bit3 set.
 assert(observed(0xc004085du,0x104060u)==3u);
 assert(observed(2u,0x104060u)==1u);assert(observed(4u,0x104060u)==3u);
 VirtualFree(code,0,MEM_RELEASE);
 puts("PASS350 actual CE native caller PUSH order + callee EBP static/dynamic flags: 1024 combinations; static owner bit2, effect-activation bit1 distinct; recorded0xC004085D succeeds and opposite-bit owner refuses.");
}
