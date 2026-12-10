#pragma once
// Run the authenticated upstream callback first; split its resulting packet
// below that callback. Private split children go directly to the native
// trampoline, so upstream scaling and eligibility run exactly once.
#include <array>
#include <utility>
namespace modern_submit394 {
enum class Role {None,Player,Traffic};
inline thread_local Role role=Role::None;
struct Scope {
 Role previous;
 explicit Scope(Role next) noexcept:previous(role){role=next;}
 ~Scope(){role=previous;}
 Scope(const Scope&)=delete;Scope& operator=(const Scope&)=delete;
};
template<class Callback> void Upstream(Role source,Callback&& callback) {
 const Scope scope(source);std::forward<Callback>(callback)();
}
template<class Split,class Native> void Dispatch(const std::array<int,16>& packet,bool active,Split&& split,Native&& native) {
 if(active&&role!=Role::None&&std::forward<Split>(split)(packet))return;
 std::forward<Native>(native)(packet);
}
}
