#include <atomic>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include "ModernPriorityWeight411.hpp"
#include "ModernNativeScheduling450.hpp"
namespace rage {struct CLightSource {};}
namespace ModelEffectObserver {struct LastErrorScope {~LastErrorScope(){}};}
namespace fusionfix::shadows {struct FloatingPointState {~FloatingPointState(){}};}
std::atomic<bool> addonActive{true};
unsigned stage{},calls{},beforeCalls{},afterCalls{};
float returned{},received{};
namespace ModernCache413 {
void Before(){assert(stage==0);stage=1;++beforeCalls;}
void After(){assert(stage==2);stage=3;++afterCalls;}
}
namespace ModernCacheRank445 {
void Reset(){}
float Normalize(const rage::CLightSource*,float value){assert(stage==3);return value;}
}
namespace ModernPriority411 {
std::atomic<bool> enabled{true};
unsigned emergency{},signals{};
modern_priority411::Source fixtureSource=modern_priority411::Source::Other;
modern_priority411::Source Source(const rage::CLightSource*,float& squared){squared=0;return fixtureSource;}
struct Hook {
 template<class Result> Result ccall(const rage::CLightSource*,float distance){
  assert(stage==(enabled&&addonActive&&!modern_native450::Enabled()?1u:0u));stage=2;++calls;received=distance;
  return Result(returned);
 }
} hook;
#include "modern-priority417-extracted.inc"
}
int main(){
 using namespace ModernPriority411;
 rage::CLightSource light;
 // Recorded slot key1413092800 remained fade1 for131/164 samples while its
 // rank3.5570617 was demoted back to.35570617 ahead of a waiting rank.8530726.
 // The actual dispatch must preserve every upstream result, including the
 // completed-release rank, instead of manufacturing cache retention.
 for(bool active:{true,false})for(bool addon:{true,false}){
  enabled=active;addonActive=addon;
  for(auto kind:{modern_priority411::Source::Other,modern_priority411::Source::Signal,
                modern_priority411::Source::Emergency,modern_priority411::Source::OccupiedEmergency,modern_priority411::Source::PrimaryEmergency}){
   fixtureSource=kind;
   for(float rank:{3.557061672f,.853072643f,.0035570617f,0.f,80.f,std::numeric_limits<float>::infinity()}){
    returned=rank;stage=calls=beforeCalls=afterCalls=0;
    const float result=Priority(&light,10.f);
    assert(calls==1&&std::bit_cast<uint32_t>(result)==std::bit_cast<uint32_t>(rank));
    assert(beforeCalls==(active&&addon?1u:0u)&&afterCalls==beforeCalls);
    assert(stage==(active&&addon?3u:2u));
    assert(received==(active&&addon?modern_priority411::Distance(10.f,kind,0):10.f));
   }
  }
 }
 // Native scheduling retains the upstream dispatch result without publishing
 // adapter fades or normalizing either allocation lane.
 modern_native450::requested=true;enabled=addonActive=true;
 fixtureSource=modern_priority411::Source::Other;returned=.0035570617f;
 stage=calls=beforeCalls=afterCalls=0;
 assert(Priority(&light,10.f)==returned&&calls==1&&stage==2&&beforeCalls==0&&afterCalls==0);
 modern_native450::requested=false;
}
