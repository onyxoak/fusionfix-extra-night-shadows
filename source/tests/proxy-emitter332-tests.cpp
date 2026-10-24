#define NOMINMAX
#include <atomic>
#include <array>
#include <cassert>
#include <functional>
#include <memory>
#include <iostream>
#include "ModelLightRegistry20.hpp"
#include "TrafficSignalNativeQueue.hpp"
#include "core/FixtureRecordLock329.hpp"
namespace rage {struct CLightSource {int mCastShadows{};unsigned mType{},mFlags{};};}
std::atomic<bool> addonActive{true};
namespace ModelEffectObserver {unsigned frame=10;unsigned Frame(){return frame;}}
namespace ModelLightShadow20 {
 std::atomic<bool> active{true};model_light20::Registry<> registry;struct Lock {std::atomic_flag value=ATOMIC_FLAG_INIT;unsigned transient{};
  bool test_and_set(std::memory_order order=std::memory_order_seq_cst){if(transient){--transient;return true;}return value.test_and_set(order);}
  void clear(std::memory_order order=std::memory_order_seq_cst){transient=0;value.clear(order);}
 }lock;
}
namespace TrafficSignal {
 struct Match {traffic_signal::Identity identity{};unsigned kind{};float entity[3]{};unsigned modelInfo{};std::array<unsigned char,68> ownerPose109{};};
 struct Snapshot {std::atomic<unsigned> state{},phase{},lastAdmission{},pool{},owner{};};
 std::array<Snapshot,4> snapshots;
 std::atomic<bool> enabled{true},fatal{false},promotionRequested{true};
 constexpr unsigned Base=0x900000;
 unsigned KeyIndex(unsigned key){return key>=Base&&(key-Base)%64==0&&(key-Base)/64<4?(key-Base)/64:UINT32_MAX;}
 Match current;unsigned matches=0,descriptors=0;bool readable=true;std::function<void()> observe;
 bool MatchOwner(unsigned owner,Match& match){++matches;if(observe)observe();if(!readable||owner!=current.identity.owner)return false;match=current;return true;}
 bool MatchOwnerWithDescriptor48(unsigned owner,Match& match,unsigned descriptor,void* out,size_t size,bool& copied){
  ++descriptors;copied=false;if(descriptor!=0x80000||size!=0x6c||!MatchOwner(owner,match))return false;
  std::memset(out,0x33,size);copied=true;return true;
 }
}
namespace FixtureShadow244 {
 std::array<float,16> pose{};bool readable=true;
 bool Pose(unsigned,std::array<float,16>& out){out=pose;return readable;}
}
#include "ProxyEmitter332Runtime.inc"
using namespace ProxyEmitter332;
const traffic_signal::Identity initial{0x10000,0x20000,0x40000,0x20000,0,1,0x12345678};
void Reset(){
 addonActive=true;ModelEffectObserver::frame=10;ModelLightShadow20::active=true;std::destroy_at(&ModelLightShadow20::registry);std::construct_at(&ModelLightShadow20::registry);ModelLightShadow20::lock.clear();
 TrafficSignal::matches=TrafficSignal::descriptors=0;TrafficSignal::current={};TrafficSignal::current.identity=initial;TrafficSignal::current.kind=1;TrafficSignal::current.modelInfo=0x70000;
 TrafficSignal::readable=FixtureShadow244::readable=true;TrafficSignal::observe={};TrafficSignal::enabled=true;TrafficSignal::fatal=false;TrafficSignal::promotionRequested=true;
 FixtureShadow244::pose={};FixtureShadow244::pose[0]=FixtureShadow244::pose[5]=FixtureShadow244::pose[10]=FixtureShadow244::pose[15]=1;
 for(auto& s:TrafficSignal::snapshots){s.state=0;s.phase=0;s.lastAdmission=0;s.pool=0;s.owner=0;}
}
rage::CLightSource Environment(){
 assert(ModelLightShadow20::registry.Configure(0x800000));
 std::array<unsigned char,0x6c> descriptor{};descriptor.fill(0x33);
 auto* e=ModelLightShadow20::registry.Observe(initial,2,0x80000,0x70000,descriptor,10);
 assert(e&&ModelLightShadow20::registry.Publish(e->key));return {int(e->key),0,4};
}
rage::CLightSource Signal(){auto& s=TrafficSignal::snapshots[0];s.state=1;s.phase=2;s.lastAdmission=10;s.pool=initial.pool;s.owner=initial.owner;return {int(TrafficSignal::Base),2,traffic_signal::StoredTrafficFlags};}
int main(){
 for(unsigned family=0;family<2;++family){
  Reset();const auto light=family?Signal():Environment();Witness w;
  assert(Bind(light,10,w)&&w.family==family+1&&w.identity==initial);
  assert(TrafficSignal::matches==1&&TrafficSignal::descriptors==(family?0u:1u));
  assert(Fresh(w)&&TrafficSignal::matches==2&&TrafficSignal::descriptors==(family?0u:2u));
  for(unsigned bad=0;bad<10;++bad){
   Reset();const auto source=family?Signal():Environment();assert(Bind(source,10,w));
   if(bad==0)addonActive=false;
   if(bad==1)++ModelEffectObserver::frame;
   if(bad==2)++TrafficSignal::current.identity.reference;
   if(bad==3)++TrafficSignal::current.identity.model;
   if(bad==4)++TrafficSignal::current.modelInfo;
   if(bad==5)++TrafficSignal::current.kind;
   if(bad==6)FixtureShadow244::pose[12]=1;
   if(bad==7)TrafficSignal::readable=false;
   if(bad==8)FixtureShadow244::readable=false;
   if(bad==9)TrafficSignal::observe=[family](){if(family)TrafficSignal::snapshots[0].state=2;else ModelLightShadow20::registry.entries[0].active=false;};
   assert(!Fresh(w));
  }
 }
 for(unsigned bad=0;bad<8;++bad){Reset();auto l=Signal();Witness w;
  if(bad==0)TrafficSignal::enabled=false;if(bad==1)TrafficSignal::fatal=true;if(bad==2)TrafficSignal::promotionRequested=false;
  if(bad==3)TrafficSignal::snapshots[0].state=2;if(bad==4)TrafficSignal::snapshots[0].lastAdmission=7;
  if(bad==5)l.mFlags=0x200;if(bad==6)l.mType=0;if(bad==7)TrafficSignal::snapshots[0].phase=3;assert(!Bind(l,10,w)&&!w.family);
 }
 Reset();auto phaseLight=Signal();Witness phaseWitness;assert(Bind(phaseLight,10,phaseWitness));
 TrafficSignal::snapshots[0].phase=1;assert(!Fresh(phaseWitness));
 Reset();auto l=Environment();Witness w;ModelLightShadow20::lock.test_and_set();assert(!Bind(l,10,w)&&!w.family);ModelLightShadow20::lock.clear();
 for(unsigned busy:{1u,8u,32u,33u}){Reset();l=Environment();ModelLightShadow20::lock.transient=busy;
  const bool accepted=Bind(l,10,w);assert(accepted==(busy<=32));assert(!accepted||Fresh(w));}
 Reset();l=Environment();ModelLightShadow20::registry.entries[0].lastFrame=9;assert(!Bind(l,10,w));
 Reset();l=Environment();++TrafficSignal::current.modelInfo;assert(!Bind(l,10,w));
 Reset();l=Environment();++ModelLightShadow20::registry.entries[0].bytes[0];assert(!Bind(l,10,w));
 Reset();assert(!Bind({1234,0,4},10,w)&&!w.family&&!TrafficSignal::matches&&!TrafficSignal::descriptors); // Foreign keys never gain an issuer.
 std::cout<<"Current environment/traffic producer witnesses: activation, exact generation, descriptor, pose, bounded lock refusal and mid-read retirement passed.\n";
}
