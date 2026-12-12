#pragma once
#include <atomic>
#include <type_traits>
// Fixed-size, nonblocking handoff between native scene preparation and drawing.
// A missed acquisition keeps native rendering. Neither side waits or allocates.
namespace modern_fade420 {
template<class T> class Mailbox {
 static_assert(std::is_trivially_copyable_v<T>);
 std::atomic_flag busy=ATOMIC_FLAG_INIT;
 T data{};
public:
 bool Publish(const T& next) noexcept {
  if(busy.test_and_set(std::memory_order_acquire))return false;
  data=next;busy.clear(std::memory_order_release);return true;
 }
 bool Read(T& out) noexcept {
  if(busy.test_and_set(std::memory_order_acquire))return false;
  out=data;busy.clear(std::memory_order_release);return true;
 }
};
}
