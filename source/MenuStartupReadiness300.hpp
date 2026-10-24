#pragma once
#include <span>

namespace menu_startup300 {
enum class Entry { Unreadable, Changed, Native, Chained };
enum class Decision { Wait, Prepare, Refuse };
// The frontend can start before lighting discovers its backend owner. Give
// asynchronous menu owners the same bounded grace period in either path.
constexpr Decision Evaluate(std::span<const Entry> entries,unsigned attempt) noexcept {
 bool pendingNative=false,ready=!entries.empty();
 for(auto entry:entries){
  ready&=entry==Entry::Native||entry==Entry::Chained;
  pendingNative|=entry==Entry::Native;
 }
 if((!ready||pendingNative)&&attempt<40)return Decision::Wait;
 return ready?Decision::Prepare:Decision::Refuse;
}
}
