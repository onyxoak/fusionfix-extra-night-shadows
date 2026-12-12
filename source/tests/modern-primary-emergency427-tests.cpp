#define NOMINMAX
#include <windows.h>
#include <array>
#include <atomic>
#include <cassert>
#include <cstdint>
#include "ModernPriorityWeight411.hpp"
#include "core/NearbyPoliceShadows.hpp"
namespace rage {
struct CLightSource {uint32_t mCastShadows{},mFlags{};struct {float x{},y{},z{};}mPosition;};
}
std::array<rage::CLightSource,2> fixtureBank427;
uint32_t frame=100;
namespace CShadows {uint32_t* pFrameCounter=&frame;}
namespace ModernOwners396 {DWORD ownerThread=GetCurrentThreadId();}
namespace PlayerShadowAllocation {
const rage::CLightSource* CurrentLights(){return fixtureBank427.data();}
uint32_t CurrentCount(){return uint32_t(fixtureBank427.size());}
}
lab_siren::NearbyPolice::Owner fixtureOwner427;
bool point=true,locked=true,ownerFound=true,identityMatches=true,siren=true,origin=true;
lab_siren::Identity fixtureFresh427;
uint32_t fixtureModel427=123;
uintptr_t occupied{};
struct NearbyLock {bool acquired=locked;};
bool NearbyPoint(const rage::CLightSource&){return point;}
lab_siren::NearbyPolice::Owner* NearbyOwnerForKey(uint32_t){return ownerFound?&fixtureOwner427:nullptr;}
bool ReadNearbyOwner(uintptr_t,lab_siren::Identity& id,uint32_t& result,bool& on){
 id=fixtureFresh427;result=fixtureModel427;on=siren;return identityMatches;
}
namespace CPlayer {uintptr_t Car(){return occupied;}uintptr_t(*findPlayerCar)()=Car;}
namespace TrafficSignal {
struct Match {lab_siren::Identity identity;};
struct Entry {lab_siren::Identity id;};
struct {std::array<Entry,1> entries;}registry;
bool LampGeneration(const rage::CLightSource&){return false;}
uint32_t KeyIndex(uint32_t){return UINT32_MAX;}
bool MatchOwner(uintptr_t,Match&){return false;}
}
namespace fusionfix::shadows {struct Vec3 {float x{},y{},z{};};}
bool NearbyOrigin(fusionfix::shadows::Vec3& at){at={0,0,0};return origin;}
namespace ModernPriority411 {
std::atomic<uint32_t> refused{};
#include "modern-source427-extracted.inc"
}
int main(){
 using Kind=modern_priority411::Source;
 fixtureFresh427={42,43,1,7};fixtureOwner427.identity=fixtureFresh427;fixtureOwner427.model=fixtureModel427;
 fixtureOwner427.eligible=true;fixtureOwner427.inputFrame=frame;fixtureOwner427.rank=0;
 fixtureBank427[0].mCastShadows=99;fixtureBank427[0].mFlags=4;fixtureBank427[0].mPosition={0,9,0};
 float squared{};
 const auto source=[&]{squared=-1;return ModernPriority411::Source(&fixtureBank427[0],squared);};
 assert(source()==Kind::PrimaryEmergency&&squared==81);
 assert(modern_priority411::Distance(10,source(),squared)==0);
 fixtureOwner427.rank=1;assert(source()==Kind::Emergency);
 fixtureOwner427.rank=lab_siren::NearbyPolice::Promoted;assert(source()==Kind::Other);
 fixtureOwner427.rank=0;occupied=42;assert(source()==Kind::OccupiedEmergency);occupied=0;
 fixtureOwner427.eligible=false;assert(source()==Kind::Other);fixtureOwner427.eligible=true;
 fixtureOwner427.inputFrame=frame-3;assert(source()==Kind::Other);fixtureOwner427.inputFrame=frame;
 locked=false;assert(source()==Kind::Other);locked=true;
 siren=false;assert(source()==Kind::Other);siren=true;
 identityMatches=false;assert(source()==Kind::Other);identityMatches=true;
 ++fixtureFresh427.reference;assert(source()==Kind::Other);--fixtureFresh427.reference;
 ++fixtureModel427;assert(source()==Kind::Other);--fixtureModel427;
 ownerFound=false;assert(source()==Kind::Other);ownerFound=true;
 fixtureBank427[0].mFlags=0;assert(source()==Kind::Other);fixtureBank427[0].mFlags=4;
 rage::CLightSource unrelated;assert(ModernPriority411::Source(&unrelated,squared)==Kind::Other);
 ModernOwners396::ownerThread=GetCurrentThreadId()+1;assert(source()==Kind::Other);
}
