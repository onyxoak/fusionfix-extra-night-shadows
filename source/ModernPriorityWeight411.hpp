#pragma once
#include <algorithm>
#include <cmath>
namespace modern_priority411 {
enum class Source {Other,Signal,Emergency,OccupiedEmergency,PrimaryEmergency};
// Only additional signal/emergency emitters receive a local receiver-importance
// hint. Upstream still computes radius/view weighting, retention and fades from
// the same input; changing its result afterward would desynchronize fading.
inline float Distance(float distance,Source source,float playerDistanceSquared) noexcept {
 if(source==Source::Other||!std::isfinite(distance)||distance<0||
    !std::isfinite(playerDistanceSquared)||playerDistanceSquared<0)return distance;
 // Match the established primary emergency policy: the occupied siren source
 // stays beside the occupied vehicle's headlights. Zero uses upstream's own
 // protected-priority/fade contract; no slot, shadow map or fade state is forced.
 // The established nearby policy has one primary siren even on foot. Its
 // native protected priority must survive a handover from cached scenery.
 if(source==Source::OccupiedEmergency||source==Source::PrimaryEmergency)return 0.f;
 const float range=source==Source::Emergency?30.f:15.f;
 const float nearest=source==Source::Emergency?.125f:.35f;
 const float t=std::clamp(std::sqrt(playerDistanceSquared)/range,0.f,1.f);
 return distance*(nearest+(1.f-nearest)*t*t*(3.f-2.f*t));
}
template<class Upstream> float Dispatch(float distance,Source source,float squared,Upstream upstream) {
 return upstream(Distance(distance,source,squared));
}
}
