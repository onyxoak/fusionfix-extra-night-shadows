#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "core/ShadowCpuProfile29.hpp"
#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>
#include <random>
#include <span>
#include <vector>
#include "core/ProxyCapture278.hpp"
#include "core/VehicleHandoff317.hpp"
#include "core/ShadowFloatingPointState.hpp"

static unsigned checks;
#define CHECK(x) do {++checks;if(!(x)){std::fprintf(stderr,"line %d: %s\n",__LINE__,#x);ExitProcess(31);}}while(false)
struct SafetyHookContext {uint32_t edi{};};
namespace ModelEffectObserver {struct LastErrorScope {DWORD value=GetLastError();~LastErrorScope(){SetLastError(value);}};}
namespace traffic_signal::fresh_page {struct Operation44 {explicit Operation44(unsigned)noexcept{}~Operation44()noexcept{}};}
namespace immediate_region33 {struct Scope {~Scope()noexcept{}};}
namespace OwnHeadlightCaster {struct {uint64_t boxPlanGeneration317{};}context;}

namespace vehicle_fixture {
struct Source {};
struct Board317 {uint64_t selection=1;uint32_t frame=10;}nativeBoard317;
struct Selected {uint64_t token{};vehicle_handoff317::Plan plan{};Source source{};};
std::array<Selected,3> plans317;
std::atomic_flag boardLock317=ATOMIC_FLAG_INIT;
std::atomic<uint64_t> nativeEpoch317{1};
unsigned rejected317{},bodyExcluded317{},occupantExcluded317{},freshCalls{},resourceCalls{},validateCalls{};
bool fresh=true,resources=true,validation=true;
bool FreshSource317(const Board317&,const Source&,uint32_t)noexcept{++freshCalls;return fresh;}
bool CurrentResources317(const Selected&)noexcept{++resourceCalls;return resources;}
bool Validate(const vehicle_box216::Car& car,uint32_t entity,uint32_t type)noexcept{
 ++validateCalls;return validation&&((type==2&&entity==car.owner)||(type==3&&entity==0x55000));
}
DWORD GetTickCount()noexcept{return 100;}
void Reset(unsigned count){
 plans317={};nativeBoard317={};nativeEpoch317=1;boardLock317.clear();
 rejected317=bodyExcluded317=occupantExcluded317=freshCalls=resourceCalls=validateCalls=0;
 fresh=resources=validation=true;OwnHeadlightCaster::context.boxPlanGeneration317=7;
 auto& s=plans317[1];s.token=7;s.plan={1,2,10,100,0x66000,{},{}};s.plan.output.count=count;
 for(unsigned i=0;i<count;++i)s.plan.output.cars[i].owner=0x50000+i*0x1000;
}
struct Result {bool excluded;unsigned rejected,body,occupant,freshReads,resourcesReads,validations;std::array<bool,3> excludedBodies;};
}
namespace old_vehicle {using namespace vehicle_fixture;
DWORD GetTickCount()noexcept{return vehicle_fixture::GetTickCount();}
#include "exclude370-reference.inc"
}
namespace new_vehicle {using namespace vehicle_fixture;
DWORD GetTickCount()noexcept{return vehicle_fixture::GetTickCount();}
#include "exclude371.inc"
}
namespace vehicle_fixture {
Result Run(bool candidate,unsigned count,uint32_t type,unsigned scenario){
 Reset(count);const uint32_t entity=type==2?0x50000:0x55000;
 if(scenario==1)fresh=false;if(scenario==2)resources=false;if(scenario==3)validation=false;
 if(scenario==4)plans317[1].plan.slot=0;if(scenario==5)nativeEpoch317=2;
 if(scenario==6)OwnHeadlightCaster::context.boxPlanGeneration317=0;
 if(scenario==7)plans317[1].token=8;if(scenario==8)boardLock317.test_and_set();
 const bool result=candidate?new_vehicle::ExcludePlan317(0x66000,entity,type):old_vehicle::ExcludePlan317(0x66000,entity,type);
 boardLock317.clear();return {result,rejected317,bodyExcluded317,occupantExcluded317,freshCalls,resourceCalls,validateCalls,plans317[1].plan.bodyExcluded};
}
void Test(){
 for(unsigned count=0;count<=3;++count)for(uint32_t type:{2u,3u})for(unsigned scenario=0;scenario<9;++scenario){
  auto a=Run(false,count,type,scenario),b=Run(true,count,type,scenario);
  CHECK(a.excluded==b.excluded&&a.rejected==b.rejected&&a.body==b.body&&a.occupant==b.occupant&&a.excludedBodies==b.excludedBodies);
  if(count)CHECK(a.freshReads==b.freshReads&&a.resourcesReads==b.resourcesReads&&a.validations==b.validations);
  else CHECK(!b.excluded&&!b.freshReads&&!b.resourcesReads&&!b.validations);
 }
 auto before=Run(false,0,3,0),after=Run(true,0,3,0);
 CHECK(before.freshReads==1&&before.resourcesReads==1&&after.freshReads==0&&after.resourcesReads==0);
 Reset(0);auto token=plans317[1].token;auto plan=plans317[1].plan;
 CHECK(!new_vehicle::ExcludePlan317(0x66000,0x55000,3));
 CHECK(plans317[1].token==token&&plans317[1].plan.selection==plan.selection&&plans317[1].plan.slot==plan.slot&&plans317[1].plan.frame==plan.frame);
 CHECK(plans317[1].plan.Consume(1,2,10,100,0x66000,Validate,true).count==0);
}
}

namespace rage {
struct V3{float x{},y{},z{};};struct V4{float x{},y{},z{},w{};};
enum eLightType:uint32_t{LT_POINT,LT_DIR,LT_SPOT};
struct CLightSource {
 V3 mDirection;float a;V3 mTangent;float b;V3 mPosition;float c;V4 mColor;float mIntensity;
 eLightType mType;uint32_t mFlags;int32_t textures[2];float mRadius,mInnerConeAngle,mOuterConeAngle;
 int32_t mCastShadows,mShadowCacheIndex,mInteriorIndex,mRoomIndex;float volume[2];uint8_t padding[8];
};static_assert(sizeof(CLightSource)==128);
}
namespace proxy_fixture {
struct Write {unsigned at,count;std::vector<float> values;bool operator==(const Write&)const=default;};
struct Calls {unsigned fixture{},bind{},view{},snapshot{},selected{},context{},fresh{};};
Calls calls;std::vector<Write>writes;
bool deviceAvailable=true,clearAllowed=true,copyAllowed=true,snapshotAllowed=true,sourceAllowed=true,selectedAllowed=true;
bool isMapped=true,bindIssuer=false,fixtureIssuer=false;uint32_t now=100;
rage::CLightSource light{};
struct Device {HRESULT SetPixelShaderConstantF(unsigned at,const float* data,unsigned count)noexcept{
 writes.push_back({at,count,std::vector<float>(data,data+count*4)});return at==180&&!clearAllowed?E_FAIL:S_OK;
}}device;
void ResetCalls(){calls={};writes.clear();}
}
using IDirect3DDevice9=proxy_fixture::Device;
std::atomic<bool> addonActive{true};bool bExtraNightShadows=true;
namespace VehicleBoxes216 {
std::array<float,2> proxyAuxiliary278{};
bool markerPending372=false;
IDirect3DDevice9* Device()noexcept{return proxy_fixture::deviceAvailable?&proxy_fixture::device:nullptr;}
bool Mapped(const rage::CLightSource&)noexcept{return proxy_fixture::isMapped;}
}
namespace PlayerShadowAllocation {
bool Enabled()noexcept{return true;}
struct View {bool valid=false;float view[4][4]{},projection[4][4]{};};
View ReadGameplayView()noexcept{++proxy_fixture::calls.view;return {};}
}
namespace FixtureShadow244 {
struct Identity {uint32_t owner=0x50000,slot=1,reference=2,pool=0x30000,model=4,storage=0x50000,flags=0x40000;};
struct Record {proxy278::Pose pose{};uint32_t modelIndex=4;Identity identity;};
bool Fresh(const Record&)noexcept{++proxy_fixture::calls.fresh;return true;}
}
namespace CaptureDiagnostic44 {std::atomic<bool> sampleSources{false};}
namespace ShadowTrace34 {
struct Event {uint32_t stage,frame,tick,key;int32_t a,b,c,d;float x,y,z,w;};
bool Tracked(uint32_t) noexcept {return false;}
void Track(uint32_t) noexcept {}
void Emit(Event) noexcept {}
}
namespace ProxyEmitter332 {
struct Witness {uint32_t family{};FixtureShadow244::Identity identity;};
bool Bind(const rage::CLightSource&,uint32_t,Witness& out)noexcept{
 ++proxy_fixture::calls.bind;if(!proxy_fixture::bindIssuer)return false;out.family=1;return true;
}
bool Fresh(const Witness&)noexcept{++proxy_fixture::calls.fresh;return true;}
}
#define PROXY_STATE371 \
 DWORD GetTickCount()noexcept{return proxy_fixture::now;} \
 std::atomic<bool> active{true};bool busy=false,markerPending=true;IDirect3DDevice9* pendingDevice=&proxy_fixture::device; \
 std::atomic<uint32_t> renderOwner{0};unsigned refused{},clears{},draws{};proxy278::Snapshot current{};proxy278::Selector selector{};proxy278::Settings settings{}; \
 bool Frame(uint32_t& f)noexcept{f=10;return true;} \
 bool Copy(uint64_t at,rage::CLightSource& out)noexcept{if(!proxy_fixture::copyAllowed||at!=reinterpret_cast<uintptr_t>(&proxy_fixture::light))return false;out=proxy_fixture::light;return true;} \
 bool CurrentSnapshot(uint32_t,uint32_t)noexcept{++proxy_fixture::calls.snapshot;return proxy_fixture::snapshotAllowed;} \
 bool Fixture(uint32_t,uint32_t,FixtureShadow244::Record& out)noexcept{++proxy_fixture::calls.fixture;out={};return proxy_fixture::fixtureIssuer;} \
 bool SelectedFresh(const proxy278::Selection&)noexcept{++proxy_fixture::calls.selected;return proxy_fixture::selectedAllowed;} \
 bool ContextFresh(uint32_t,const rage::CLightSource&,uint64_t,uint32_t)noexcept{++proxy_fixture::calls.context;return proxy_fixture::sourceAllowed;}
namespace old_proxy {PROXY_STATE371
#include "clear371.inc"
#include "lookup370-reference.inc"
}
namespace new_proxy {PROXY_STATE371
#include "clear371.inc"
#include "lookup371.inc"
}
#undef PROXY_STATE371
namespace proxy_fixture {
proxy278::Identity Id(unsigned n){return {0x50000+n*0x100, n,1,0x30000,4,0x50000,0x40000,0x100,1000};}
proxy278::Snapshot Snapshot(){
 proxy278::Snapshot s{};s.focus={0,0,0};s.list=0x60000;s.frame=10;s.tick=now;s.pedCount=6;s.propCount=1;
 for(unsigned i=0;i<s.pedCount;++i)s.peds[i]={{float(i)+1.f,0,1.f},Id(i)};
 s.peds[3].position.x=5.f;s.peds[4].position.x=5.1f;s.peds[5].position.x=8.f;
 auto& p=s.props[0];p.id=Id(20);p.centre={4,2,1};p.reach=2;p.count=1;p.post=true;p.shapes[0].a={4,2,0,.1f};p.shapes[0].b={4,2,3,.1f};
 return s;
}
void Reset(){
 deviceAvailable=clearAllowed=copyAllowed=snapshotAllowed=sourceAllowed=selectedAllowed=true;
 isMapped=true;bindIssuer=fixtureIssuer=false;now=100;light={};
 light.mType=rage::LT_POINT;light.mFlags=0x106;light.mPosition={0,0,5};light.mRadius=30;light.mIntensity=1;light.mCastShadows=123;light.mShadowCacheIndex=1;
 old_proxy::active=new_proxy::active=true;old_proxy::busy=new_proxy::busy=false;
 old_proxy::renderOwner=new_proxy::renderOwner=0;old_proxy::refused=new_proxy::refused=0;old_proxy::clears=new_proxy::clears=0;old_proxy::draws=new_proxy::draws=0;
 old_proxy::markerPending=new_proxy::markerPending=true;old_proxy::pendingDevice=new_proxy::pendingDevice=&device;
 old_proxy::selector={};new_proxy::selector={};old_proxy::current=new_proxy::current=Snapshot();old_proxy::settings=new_proxy::settings={};
 addonActive=true;bExtraNightShadows=true;ResetCalls();
}
struct Result {Calls calls;std::vector<Write>writes;bool marker;unsigned clears,draws,refused;};
Result Run(bool candidate){
 ResetCalls();SafetyHookContext regs{uint32_t(reinterpret_cast<uintptr_t>(&light))+0x28};SetLastError(19);
 if(candidate)new_proxy::Lookup(regs);else old_proxy::Lookup(regs);
 CHECK(GetLastError()==19);return {calls,writes,candidate?new_proxy::markerPending:old_proxy::markerPending,
 candidate?new_proxy::clears:old_proxy::clears,candidate?new_proxy::draws:old_proxy::draws,candidate?new_proxy::refused:old_proxy::refused};
}
void Equivalent(const Result& a,const Result& b){CHECK(a.writes==b.writes&&a.marker==b.marker&&a.clears==b.clears&&a.draws==b.draws&&a.refused==b.refused);}
void TestLookup(){
 for(bool mapped:{false,true})for(uint32_t flags:{6u,0x106u})for(unsigned scenario=0;scenario<8;++scenario){
  Reset();isMapped=mapped;light.mFlags=flags;
  if(scenario==1)clearAllowed=false;if(scenario==2)copyAllowed=false;if(scenario==3)snapshotAllowed=false;
  if(scenario==4)light.mPosition.x=std::numeric_limits<float>::quiet_NaN();
  if(scenario==5)light.mRadius=0;if(scenario==6)bindIssuer=true;if(scenario==7)fixtureIssuer=true;
  auto a=Run(false),b=Run(true);Equivalent(a,b);
  CHECK(a.calls.fixture==b.calls.fixture&&a.calls.bind==b.calls.bind&&a.calls.snapshot==b.calls.snapshot);
  if(mapped&&(flags&0x100u)&&clearAllowed&&copyAllowed&&snapshotAllowed)CHECK(b.calls.view==0&&b.calls.selected==0);
  else CHECK(a.calls.view==b.calls.view&&a.calls.selected==b.calls.selected);
 }
 // The actual Lookup retains Clear even on its mapped-vehicle early return.
 Reset();auto a=Run(false),b=Run(true);Equivalent(a,b);
 CHECK(a.writes.size()==1&&a.writes[0].at==180&&a.writes[0].values==std::vector<float>(4,0.f));
 CHECK(a.calls.view==1&&b.calls.view==0&&!b.marker&&b.clears==1&&!b.draws);
 // Seed nonempty ped history, transition through mapped vehicle, then unmapped
 // with the exact same key/packet. Subsequent selection must remain identical.
 Reset();isMapped=false;auto firstOld=Run(false),firstNew=Run(true);Equivalent(firstOld,firstNew);CHECK(firstOld.draws>0);
 now=110;isMapped=true;Equivalent(Run(false),Run(true));
 now=111;isMapped=false;
 old_proxy::current.peds[3].position.x=new_proxy::current.peds[3].position.x=5.1f;
 old_proxy::current.peds[4].position.x=new_proxy::current.peds[4].position.x=5.f;
 Equivalent(Run(false),Run(true)); // Skipping the history reset preserves the wrong near-tied fourth ped.
 for(unsigned t:{110u,599u,600u,601u,1101u}){
  now=t;isMapped=true;Equivalent(Run(false),Run(true));
  now=t+1;isMapped=false;old_proxy::current.peds[0].position.x=new_proxy::current.peds[0].position.x=9.f;
  Equivalent(Run(false),Run(true));
 }
}
void TestSequences(){
 // Saturate bounded source retention and its collision probes, interleaving
 // mapped/unmapped, issuer and invalid-numeric transitions around expiry.
 Reset();std::mt19937 random(371);
 for(unsigned i=0;i<3000;++i){
  now=100+i*3;light.mCastShadows=int32_t(1+random()%600);isMapped=i%3!=0;light.mFlags=i%5?0x106u:6u;
  bindIssuer=i%7==0;fixtureIssuer=i%11==0;light.mRadius=i%29?30.f:0.f;
  light.mPosition.x=i%31?0.f:std::numeric_limits<float>::quiet_NaN();
  auto focus=proxy278::V{i%37?0.f:std::numeric_limits<float>::infinity(),0,0};
  old_proxy::current.focus=new_proxy::current.focus=focus;
  for(unsigned n=0;n<6;++n)old_proxy::current.peds[n].position.x=new_proxy::current.peds[n].position.x=float(1+random()%9);
  Equivalent(Run(false),Run(true));
 }
 // More simultaneous keys than the16-probe bucket can hold, all before expiry.
 Reset();std::vector<uint32_t> colliding;
 for(uint32_t key=1;colliding.size()<40;++key){uint32_t h=key;h^=h>>16;h*=0x7feb352du;h^=h>>15;h*=0x846ca68bu;h^=h>>16;if((h&255u)==0)colliding.push_back(key);}
 for(unsigned pass=0;pass<4;++pass)for(unsigned i=0;i<colliding.size();++i){
  light.mCastShadows=int32_t(colliding[i]);now=pass<2?100+i:601+i;isMapped=pass%2!=0;
  Equivalent(Run(false),Run(true));
 }
}
}
int main(){vehicle_fixture::Test();proxy_fixture::TestLookup();proxy_fixture::TestSequences();std::printf("empty-work371: %u checks; actual370/371 bodies and real selector sequences passed; no game/FPS claim\n",checks);}
