#pragma once
#include <atomic>
#include <immintrin.h>

namespace fixture_record329 {
// A transient publisher must not immediately discard a fresh fixture binding.
// Keep the uncontended operation unchanged and bound contention work: never
// sleep, wait for another frame, or authorize a record without acquiring it.
template<class Flag> bool TryAcquire(Flag& flag) noexcept {
 if(!flag.test_and_set(std::memory_order_acquire))return true;
 for(unsigned retry=0;retry<32;++retry){
  _mm_pause();
  if(!flag.test_and_set(std::memory_order_acquire))return true;
 }
 return false;
}
}
