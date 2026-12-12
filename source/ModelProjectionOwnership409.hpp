#pragma once
#include <utility>
namespace model_projection409 {
struct Result {bool issued{},stableAttempted{};};
// Modern caches need a persistent emitter identity. The established model
// registry already authenticates owner, descriptor, ordinal and current call.
// Do not spend immutable projection-value tokens for that same known emitter.
// Relocated fixtures retain their separate, fully witnessed projection route.
template<class Packet,class Stable,class Projection>
Result Route(Packet& packet,bool modern,bool model,bool relocated,Stable&& stable,Projection&& projection) noexcept {
 if(modern&&model&&!relocated)return {std::forward<Stable>(stable)(packet),true};
 return {std::forward<Projection>(projection)(packet),false};
}
}
