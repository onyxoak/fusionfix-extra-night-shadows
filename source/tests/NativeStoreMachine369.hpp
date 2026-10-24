#pragma once
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <span>
#include <vector>
#include "core/NativeStoreBindingBody369.hpp"

namespace native_store_machine369 {
struct Observation {
 uint32_t arguments{},destination{},returnSlot{},caller{};
 std::array<uint32_t,17> constructor{};
 uint32_t pointFlagsAfter{},returned{},storeFlagsAfter{};
};
static_assert(sizeof(Observation)==96);
// This is a CPU-only extraction fixture, NOT a game hook or native call.
// Execute native wrapper argument expansion, Store prolog/classification,
// EDI position load and the COMPLETE ctor PUSH span. Skip global geometric
// eligibility/vector normalization and replace only the ctor CALL with an ABI
// capture stub. The stub does not dereference pointers or construct light data.
inline Observation Run(std::span<const uint8_t> image,
 const std::array<uint32_t,18>& words,bool wrapper,unsigned padding) {
 using namespace native_store_body369;
 assert(Bind(image)&&padding<=12&&padding%4==0&&(words[2]&2u));
 auto* code=static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_EXECUTE_READWRITE));assert(code);
 Observation out{};size_t used=0;
 const auto emit=[&](std::initializer_list<uint8_t> bytes){for(auto value:bytes){assert(used<4096);code[used++]=value;}};
 const auto dword=[&](uint32_t word){assert(used+4<=4096);std::memcpy(code+used,&word,4);used+=4;};
 const auto raw=[&](uint32_t at,size_t n){assert(uint64_t(at)+n<=image.size()&&used+n<=4096);std::memcpy(code+used,image.data()+at,n);used+=n;};
 const auto target=[&](size_t operand,size_t to){const int32_t delta=int32_t(to-(operand+4));std::memcpy(code+operand,&delta,4);};
 const uint32_t output=uint32_t(reinterpret_cast<uintptr_t>(&out));
 // cdecl(args*), preserve callee-owned registers; actual Point argument base is
 // captured AFTER all input PUSHes and BEFORE entering wrapper or direct Store.
 const size_t caller=used;
 emit({0x55,0x8b,0xec,0x53,0x56,0x57,0x8b,0x75,0x08});
 if(padding)emit({0x83,0xec,uint8_t(padding)});
 const unsigned count=wrapper?16u:18u;
 for(unsigned i=count;i;--i)emit({0xff,0x76,uint8_t((i-1)*4)});
 emit({0xba});dword(output);emit({0x89,0x22,0xe8});const auto entryCall=used;dword(0);
 emit({0xba});dword(output);emit({0x89,0x42,0x58,0x8b,0x02,0x8b,0x40,0x08,0x89,0x42,0x54,0x8b,0x42,0x58});
 emit({0x83,0xc4,uint8_t(count*4+padding),0x5f,0x5e,0x5b,0x8b,0xe5,0x5d,0xc3});
 const size_t wrapperAt=used;
 raw(WrapperRva,WrapperBytes.size());const size_t wrapperCall=wrapperAt+(0x6bccc7-WrapperRva);
 const size_t store=used;
 raw(PrologRva,PrologBytes.size());raw(AllocateRva,AllocateBytes.size());raw(SaveRva,SaveBytes.size());
 raw(ClassifyRva,ClassifyBytes.size());raw(WriteFlagsRva,WriteFlagsBytes.size());
 raw(PositionRva,PositionBytes.size());raw(ReloadRva,ReloadBytes.size());
 const size_t pushAt=used;raw(PushRva,PushBytes.size());const size_t ctorCall=pushAt+(0x6bd190-PushRva);
 raw(EpilogRva,EpilogBytes.size());
 const size_t capture=used;
 emit({0xba});dword(output);emit({0x89,0x4a,0x04,0x89,0x62,0x08});
 for(unsigned i=0;i<=17;++i){
  emit({0x8b,0x44,0x24,uint8_t(i*4),0x89,0x42,uint8_t(i?16+(i-1)*4:12)});
 }
 emit({0x8b,0x45,0x10,0x89,0x42,0x5c,0xb8});dword(0x36901234);emit({0xc2,0x44,0x00});
 target(entryCall,wrapper?wrapperAt:store);target(wrapperCall,store);target(ctorCall,capture);
 FlushInstructionCache(GetCurrentProcess(),code,used);
 using Call=uint32_t(__cdecl*)(const uint32_t*);
 const auto actual=reinterpret_cast<Call>(code+caller)(words.data());
 assert(actual==0x36901234&&out.returned==actual);
 // Normalize ONLY the observed executable address from the relocated PUSH
 // span back to its authenticated original RVA. Stack/data pointers stay real.
 const uintptr_t observed=out.caller,copy=uintptr_t(code)+pushAt;
 assert(observed>=copy&&observed<=copy+PushBytes.size());
 out.caller=uint32_t(observed-copy+PushRva);
 assert(VirtualFree(code,0,MEM_RELEASE));return out;
}
}
