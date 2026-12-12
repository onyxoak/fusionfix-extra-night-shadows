#pragma once
#include "ModernSourceCache410.hpp"
#include <utility>
namespace model_projection409 {
struct Result {bool issued{},stableAttempted{};};
// Modern caches need a persistent emitter identity. The established model
// registry already authenticates owner, descriptor, ordinal and current call.
// Do not spend immutable projection-value tokens for that same known emitter.
// Relocated fixtures retain their separate, fully witnessed projection route.
template<class Packet,class Stable,class Projection>
Result Route(Packet& packet,bool modern,bool model,bool relocated,Stable&& stable,Projection&& projection) noexcept {
 if(modern&&model&&!relocated){
  const bool issued=std::forward<Stable>(stable)(packet);
  // The producer buffer is consumed before the late manager validation pass.
  // Publish the complete native cache+overlay request with the freshly issued
  // stable key. A queued repair is too late for early cache lookup/invalidation.
  if(issued&&packet[24]&&(packet[18]&4u))packet[18]=modern_source410::Flags(packet[18],true,true,false);
  return {issued,true};
 }
 return {std::forward<Projection>(projection)(packet),false};
}
}
