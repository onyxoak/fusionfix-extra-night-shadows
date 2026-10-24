#pragma once
#include <cstdint>
#include <array>
#include <atomic>
#include <type_traits>
namespace gpu_target270 {
// One graphics-thread writer; any published record stays immutable for the
// lifetime of the catalog. Readers never acquire the graphics query mutex.
// Device resets do not recycle labels or retain ownership of their surfaces.
template<class Record,unsigned Capacity> class Metadata272 {
 static_assert(std::is_trivially_copyable_v<Record>);
 std::array<Record,Capacity> records_{};
 std::atomic<unsigned> published_{};
public:
 unsigned Intern(const Record& record) noexcept {
  const auto count=published_.load(std::memory_order_relaxed);
  for(unsigned n=0;n<count;++n)if(records_[n]==record)return n+1;
  if(count==Capacity)return 0;
  records_[count]=record;
  published_.store(count+1,std::memory_order_release);
  return count+1;
 }
 unsigned Count() const noexcept {return published_.load(std::memory_order_acquire);}
 bool Read(unsigned index,Record& record) const noexcept {
  if(index>=Count())return false;
  record=records_[index];return true;
 }
};
// Rotate the sampled ordinal residue so later targets receive coverage too.
// The existing query ring remains nonblocking; its capacity is authoritative.
struct Schedule {
 uint64_t interval{};uint32_t generation{},ordinal{},attempts{};
 void Reset() noexcept {*this={};}
 void Begin(uint64_t i,uint32_t g) noexcept {interval=i;generation=g;ordinal=attempts=0;}
 bool Next() noexcept {
  ++ordinal;
  if(!interval||interval%16||attempts>=16||ordinal%8!=(interval/16)%8)return false;
  ++attempts;return true;
 }
};
struct CpuSpan {uint64_t interval{},begin{},end{};uint32_t generation{},ordinal{},bucket{},nativeFrame{},thread{};};
}
