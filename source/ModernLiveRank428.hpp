#pragma once
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
namespace modern_rank428 {
// The authenticated upstream helper returns value*.001 for a retained live
// slot, value*.1 for cache-only retention, and value after a completed release
// or prepared cut. Only the cache-only case needs a separate live-list rank.
struct Pool430 {uint32_t storage{},count{},stride{};};
inline uint32_t Owner430(uint32_t key,const Pool430& a,const Pool430& b) noexcept {
 uint32_t result{};
 for(const auto p:{a,b}){
  if(p.storage<0x10000||!p.count||p.count>65536||!p.stride||uint64_t(p.storage)+uint64_t(p.count)*p.stride>uint64_t(UINT32_MAX)+1)return 0;
  if(key<p.storage||uint64_t(key-p.storage)>=uint64_t(p.count)*p.stride)continue;
  const auto owner=p.storage+(key-p.storage)/p.stride*p.stride;
  if(key-owner>=64||result)return 0;result=owner;
 }
 return result;
}
inline bool LiveRank(float value,float returned,float& result) noexcept {
 if(!std::isfinite(value)||value<=0||!std::isfinite(returned)||returned<=0||
    std::bit_cast<uint32_t>(returned)!=std::bit_cast<uint32_t>(value*.1f))return false;
 result=value;return true;
}
}
