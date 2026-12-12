// Execute the production registration helper with retirement precisely between
// its lifetime snapshot and lock acquisition. The rejected call must release
// its lock, and the next valid light must still register.
#define NOMINMAX
#include <array>
#include <cstring>
#include <atomic>
#include <bit>
#include <cassert>
#include <cmath>
#include <cstdint>
#include "ModelLightRegistry20.hpp"
#include "ModelLightSubmission20.hpp"
#include "core/ShadowCpuProfile29.hpp"
namespace PlayerShadowAllocation {bool Enabled(){return true;}}
std::atomic<bool> addonActive{true};
namespace ModelLightShadow20 {
 bool requested=true;std::atomic<bool> active{true};std::atomic_flag lock=ATOMIC_FLAG_INIT;
 model_light20::Registry<16> registry;
 std::atomic<uint32_t> identitiesPublished32{},refused{},promoted{};
}
namespace TrafficSignal {
 struct Match {traffic_signal::Identity identity{};uint32_t kind{},modelInfo{};std::array<uint8_t,68> ownerPose109{};};
 Match fixture{{1,2,3,4,5,6,7},0,11,{}};
 bool retire{},mismatch{};
 bool MatchOwnerWithDescriptor48(uintptr_t,Match& result,uintptr_t,void* bytes,size_t size,bool& copied){
  result=fixture;if(mismatch)++result.identity.reference;
  std::memset(bytes,0,size);copied=true;
  if(retire){retire=false;ModelLightShadow20::registry.Free(fixture.identity.pool,fixture.identity.owner);}
  return true;
 }
}
namespace Liberty20 {bool collision{};bool Collision(uint32_t){return collision;}}
namespace ModelLightShadow20 {
#include "model-registration423-extracted.inc"
}
int main(){
 using namespace ModelLightShadow20;
 assert(registry.Configure(0x700000));
 model_effect_observer::Invocation invocation{};
 invocation.owner=TrafficSignal::fixture.identity.owner;invocation.descriptor=10;invocation.modelInfo=11;invocation.frame=2;invocation.resolved=true;
 std::array<uint8_t,0x6c> descriptor{};std::array<uint32_t,18> args{};args[10]=std::bit_cast<uint32_t>(1.f);
 unsigned publications{};
 const auto call=[&]{return RegisterValidated68(invocation,TrafficSignal::fixture,descriptor,model_effect_observer::WrapperPoint,args,true,[&](uint32_t){++publications;});};
 TrafficSignal::retire=true;assert(call()==0&&publications==0);
 assert(!lock.test(std::memory_order_acquire));
 const auto accepted=call();assert(accepted&&publications==1&&!lock.test()&&registry.Contains(accepted));
 TrafficSignal::mismatch=true;assert(!call()&&!lock.test());TrafficSignal::mismatch=false;
 // Refusing someone else's lock must not release it.
 lock.test_and_set();assert(!call()&&lock.test());lock.clear();
 Liberty20::collision=true;++invocation.ordinal;assert(!call()&&!lock.test());Liberty20::collision=false;
 assert(call()&&!lock.test());
}
