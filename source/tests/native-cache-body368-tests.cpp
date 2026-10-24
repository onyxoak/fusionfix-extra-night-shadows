#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <span>
#include "standalone-pe.hpp"
#include "core/NativeCacheBody368.hpp"

int main(int argc,char** argv) {
 using namespace native_cache_body368;
 assert(argc==2);
 onyxoak::pe::Image mapped(onyxoak::pe::Read(argv[1]));
 auto& bytes=mapped.bytes;constexpr uint32_t preferred=0x400000;
 assert(Bind(bytes,preferred));
 unsigned changed=0;
 // Every instruction byte matters, including key/stride/count, conditional
 // direction, packet offsets, return values, call target and cleanup.
 for(const auto [at,size]:std::array<std::pair<uint32_t,size_t>,3>{{
    {LookupRva,LookupSize},{StoreRva,StoreSize},{ConstructorCacheRva,ConstructorCacheSize}}}) {
  for(size_t i=0;i<size;++i)for(unsigned bit=0;bit<8;++bit) {
   bytes[at+i]^=uint8_t(1u<<bit);assert(!Bind(bytes,preferred));
   bytes[at+i]^=uint8_t(1u<<bit);++changed;
  }
 }
 assert(changed==536&&Bind(bytes,preferred));
 assert(!Bind(bytes,preferred+0x10000));
 const auto put=[&](size_t at,uint32_t word){std::memcpy(bytes.data()+at,&word,4);};
 // Only the exact two table operands relocate. An unrelated equal delta on
 // packet offset/count/call bytes cannot authorize a different translation.
 for(uint32_t game:{0x970000u,0x10000000u,0x70000000u}) {
  put(LookupRva+10,game+CacheKeyRva);put(LookupRva+27,game+CacheKeyRva+CacheCount*CacheStride);
  assert(Bind(bytes,game)&&!Bind(bytes,preferred));
  put(LookupRva+27,game+CacheKeyRva+7*CacheStride);assert(!Bind(bytes,game));
  put(LookupRva+27,game+CacheKeyRva+CacheCount*CacheStride);
  put(LookupRva+10,game+CacheKeyRva+4);assert(!Bind(bytes,game));
 }
 put(LookupRva+10,preferred+CacheKeyRva);put(LookupRva+27,preferred+CacheKeyRva+CacheCount*CacheStride);
 assert(Bind(bytes,preferred));
 assert(!Bind({},preferred));
 assert(!Bind(std::span<const uint8_t>(bytes.data(),StoreRva+StoreSize-1),preferred));
 assert(!Bind(std::span<const uint8_t>(bytes.data(),LookupRva+LookupSize-1),preferred));
 assert(!Bind(std::span<const uint8_t>(bytes.data(),ConstructorCacheRva+ConstructorCacheSize-1),preferred));
 for(uint32_t game:{0u,1u,0xffffu,0xffffffffu,0xff800000u})assert(!Bind(bytes,game));
 // No packet lane authorization is inferred from a changing table address:
 // the only authenticated output instruction targets+64, never flags or room.
 bytes[StoreRva+16]=0xc0;assert(!Bind(bytes,preferred));bytes[StoreRva+16]=0xc4;
 assert(Bind(bytes,preferred));
 // Execute the actual lookup body on isolated test data. Only its two absolute
 // table operands are redirected; no game memory or native function is called.
 auto* code=static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_EXECUTE_READWRITE));assert(code);
 std::memcpy(code,bytes.data()+LookupRva,LookupSize);
 std::array<uint8_t,CacheCount*CacheStride> keys{};
 const uint32_t first=uint32_t(reinterpret_cast<uintptr_t>(keys.data())),last=first+uint32_t(keys.size());
 std::memcpy(code+10,&first,4);std::memcpy(code+27,&last,4);
 const auto setKey=[&](unsigned row,uint32_t key){std::memcpy(keys.data()+row*CacheStride,&key,4);};
 FlushInstructionCache(GetCurrentProcess(),code,LookupSize);
 using Lookup=int(__cdecl*)(const uint32_t*);const auto lookup=reinterpret_cast<Lookup>(code);
 std::array<uint32_t,30> packet{};
 for(unsigned row=0;row<CacheCount;++row)setKey(row,0x31000u+row);
 for(unsigned row=0;row<CacheCount;++row){packet[24]=0x31000u+row;assert(lookup(packet.data())==int(row));}
 packet[24]=0x32000;assert(lookup(packet.data())==-1);
 // The native lookup accepts the first match, including duplicate/empty keys.
 // Therefore the new authority must separately prove nonzero unique ownership.
 setKey(0,0x31007);packet[24]=0x31007;assert(lookup(packet.data())==0);
 setKey(0,0);packet[24]=0;assert(lookup(packet.data())==0);
 assert(VirtualFree(code,0,MEM_RELEASE));
 puts("PASS368 cache-body: actual CE lookup executed on11 isolated cases; ctor-1/key+60/store+64;536 bit mutations refused; exact relocation, bounds and wrong-base cases.");
}
