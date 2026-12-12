#include "ModernPriorityWeight411.hpp"
#include "TrafficSignalNativeQueue.hpp"
#include <cassert>
#include <limits>
int main(){
 using namespace modern_priority411;
 // Ordinary lights keep upstream input. Our near-receiver hint is continuous
 // through its boundary and cannot turn a native or legacy light into ours.
 assert(Distance(10,Source::Other,0)==10);
 assert(Distance(10,Source::Emergency,0)==1.25f);
 assert(Distance(10,Source::Emergency,900)==10);
 assert(Distance(10,Source::OccupiedEmergency,4)==0);
 assert(Distance(10,Source::PrimaryEmergency,81)==0);
 assert(Distance(10,Source::PrimaryEmergency,-1)==10);
 assert(Distance(10,Source::OccupiedEmergency,-1)==10);
 assert(Distance(10,Source::Signal,225)==10);
 float previous=0;
 for(unsigned i=0;i<=3000;++i){const float d=float(i)/100.f;const float value=Distance(10,Source::Emergency,d*d);assert(value>=previous&&value<=10);previous=value;}
 assert(Distance(-1,Source::Emergency,0)==-1);
 assert(Distance(10,Source::Emergency,-1)==10);
 const float nan=std::numeric_limits<float>::quiet_NaN();assert(Distance(10,Source::Signal,nan)==10);
 // Model both uses of the upstream result: allocation and fading receive one
 // calculation from the identical adjusted input; no post-result correction.
 unsigned calls=0;float noted=0;
 const auto result=Dispatch(12,Source::Emergency,0,[&](float distance){++calls;noted=distance/12*10;return noted*.75f;});
 assert(calls==1&&noted==1.25f&&result==.9375f);
 using namespace traffic_signal;
 assert(StoredPrivateTraffic(2,0x264,123,123));assert(!StoredPrivateTraffic(2,0x266,123,123));
 ModernStaticCache410=true;
 assert(StoredPrivateTraffic(2,0x266,123,123));assert(!StoredPrivateTraffic(2,0x366,123,123));
 assert(!StoredPrivateTraffic(2,0x266,124,123));assert(!StoredPrivateTraffic(0,0x266,123,123));
 ModernStaticCache410=false;assert(!StoredPrivateTraffic(2,0x266,123,123));
}
