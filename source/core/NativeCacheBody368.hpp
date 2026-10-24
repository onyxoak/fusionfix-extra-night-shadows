#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <span>

namespace native_cache_body368 {
inline constexpr uint32_t LookupRva=0x528170,StoreRva=0x6bd1b6,ConstructorCacheRva=0x1b86bf;
inline constexpr size_t LookupSize=40,StoreSize=20,ConstructorCacheSize=7;
inline constexpr uint32_t CacheKeyRva=0xda0bf0,CacheStride=0x100,CacheCount=8;

// Authenticate semantics, not a disk/live comparison of arbitrary matching
// bytes. Native lookup reads packet+60, scans exactly eight key words, returns
// the matching index or-1. The caller writes that result to this packet+64.
// Only the two absolute table operands relocate; calls and branches are fixed
// image-relative displacements. The ctor initializes that same lane to-1.
inline bool Bind(std::span<const uint8_t> image,uint32_t game) noexcept {
 if(game<0x10000||uint64_t(game)+CacheKeyRva+CacheCount*CacheStride>UINT32_MAX||
    uint64_t(game)+image.size()>uint64_t(UINT32_MAX)+1||
    image.size()<uint64_t(LookupRva)+LookupSize||
    image.size()<uint64_t(StoreRva)+StoreSize||
    image.size()<uint64_t(ConstructorCacheRva)+ConstructorCacheSize)return false;
 std::array<uint8_t,LookupSize> lookup{
  0x8b,0x44,0x24,0x04,0x33,0xc9,0x8b,0x50,0x60,0xb8,0,0,0,0,
  0x8b,0xff,0x3b,0x10,0x74,0x11,0x05,0x00,0x01,0x00,0x00,0x41,
  0x3d,0,0,0,0,0x7c,0xef,0x83,0xc8,0xff,0xc3,0x8b,0xc1,0xc3};
 const uint32_t first=game+CacheKeyRva,last=first+CacheCount*CacheStride;
 std::memcpy(lookup.data()+10,&first,4);std::memcpy(lookup.data()+27,&last,4);
 constexpr std::array<uint8_t,StoreSize> store{
  0x8d,0x44,0x24,0x60,0x50,0xe8,0xb0,0xaf,0xe6,0xff,
  0x83,0xc4,0x04,0x89,0x84,0x24,0xc4,0x00,0x00,0x00};
 constexpr std::array<uint8_t,ConstructorCacheSize> ctor{
  0xc7,0x46,0x64,0xff,0xff,0xff,0xff};
 return !std::memcmp(image.data()+LookupRva,lookup.data(),lookup.size())&&
        !std::memcmp(image.data()+StoreRva,store.data(),store.size())&&
        !std::memcmp(image.data()+ConstructorCacheRva,ctor.data(),ctor.size());
}
}
