#define NOMINMAX
#include <windows.h>
#include <cassert>
#include <array>
#include <atomic>
#include <bit>
#include <cstring>
#include <vector>
#include <iostream>
#include "FreshPageReadable.hpp"
#include "ImmediateRegion33.hpp"
#include "TrafficSignalIdentity.hpp"
#include "core/ShadowViewPriority.hpp"
#include "ProxyFixture278.hpp"
#include "core/FixtureRecordLock329.hpp"
struct SafetyHookMid {};
struct SafetyHookContext {uint32_t edi{},eax{},eflags{};};
namespace rage {
enum eLightType:uint32_t {LT_POINT,LT_DIR,LT_SPOT};
struct V3 {float x{},y{},z{};};
struct CLightSource {
 V3 mDirection;float fieldC{};V3 tangent;float field1c{};V3 mPosition;float field2c{};
 std::array<float,4> color{};float mIntensity{};eLightType mType{};uint32_t mFlags{};int32_t corona{},projector{};
 float mRadius{},inner{},mOuterConeAngle{};int32_t mCastShadows{},mShadowCacheIndex{},mInteriorIndex{},mRoomIndex{};
 float volume{},scale{};std::array<uint8_t,8> padding{};
};
static_assert(sizeof(CLightSource)==128);
}
static fixture278::Memory memory;
static uint32_t built=0x123456,drawn=0x123456;
static rage::CLightSource testLight278;
static bool allocator=true,deviceAvailable=true,hasMap=false,fixtureFresh=false;
static std::function<void(unsigned,const float*)> uploadObserver;
struct IDirect3DDevice9 {
 struct Call {unsigned start{},count{};std::vector<float> values;};
 std::array<std::array<float,4>,224> constants{};std::vector<Call> calls;
 int failStart=-1;bool failMarker=false;
 HRESULT SetPixelShaderConstantF(unsigned start,const float* data,unsigned count){
  assert(!traffic_signal::fresh_page::operation44&&!immediate_region33::current);
  calls.push_back({start,count,std::vector<float>(data,data+count*4)});
  SetLastError(999);_mm_setcsr(0x3f80);
  __asm fninit
  __asm fldpi
  if(uploadObserver)uploadObserver(start,data);
  if(int(start)==failStart||(failMarker&&start==180&&data[0]==278))return E_FAIL;
  assert(start+count<=constants.size());std::memcpy(constants[start].data(),data,count*16);return S_OK;
 }
}testDevice278;
namespace ModelEffectObserver {struct LastErrorScope {DWORD value=GetLastError();~LastErrorScope(){SetLastError(value);}};}
namespace CShadows {uint32_t frame=10;uint32_t* pFrameCounter=&frame;}
std::atomic<bool> addonActive{true};bool bExtraNightShadows=true;
namespace CPlayer {uintptr_t Player(){return 0x30000;}uintptr_t (*getLocalPlayerPed)()=Player;}
namespace PlayerShadowAllocation {
 bool Enabled(){return allocator;}
 const void* SceneViewport(){return nullptr;}
 fusionfix::shadows::ShadowView ReadGameplayView(){return {};}
}
namespace Liberty20 {
 bool Copy(uintptr_t at,void* output,size_t size){
  SetLastError(999);
  if(at>=fixture278::Memory::Begin&&uint64_t(at)+size<=fixture278::Memory::End)return memory.Read(at,output,size);
  for(auto span:std::array<std::pair<uintptr_t,size_t>,4>{{{uintptr_t(&CShadows::frame),4},{uintptr_t(&built),4},{uintptr_t(&drawn),4},{uintptr_t(&testLight278),sizeof(testLight278)}}}){
   if(at>=span.first&&uint64_t(at)+size<=uint64_t(span.first)+span.second){std::memcpy(output,reinterpret_cast<void*>(at),size);return true;}}
  return false;
 }
}
namespace VehicleBoxes216 {
 #include "proxy278-car-state372-extracted.inc"
 uint32_t* builtList=&built;uint32_t* drawnList=&drawn;
 struct Snapshot {uint32_t list{},sequence{},frame{},count{},tick{};proxy278::V focus{};std::array<vehicle_box216::Car,160> cars{};};
 struct Cell {std::atomic_flag busy=ATOMIC_FLAG_INIT;Snapshot value{};};std::array<Cell,8> snapshots;
 thread_local std::array<float,2> proxyAuxiliary278{};
 std::atomic<bool> active{true},zeroLightGuard227{true};bool pairedProxy278=true;
 uint32_t owner{};std::atomic<uint32_t> refused{},draws{};Snapshot current;
 vehicle_box216::Settings settings;
 struct State {
  vehicle_box216::Output output;
  void Begin(uint32_t,uint32_t,unsigned){}
  template<class Validate> vehicle_box216::Output Select(const vehicle_box216::Light&,const vehicle_box216::Car*,unsigned,
    proxy278::V,proxy278::V,bool,const vehicle_box216::Settings&,Validate){return output;}
 }state;
 bool CurrentSnapshot(uint32_t,uint32_t){return true;}
 bool Position(uintptr_t,proxy278::V& position){position={};return true;}
 unsigned validations305{};std::vector<uint32_t> validationOrder305;
 bool Validate(const vehicle_box216::Car& car,uint32_t,uint32_t){++validations305;validationOrder305.push_back(car.owner);return car.generation==1;}
 IDirect3DDevice9* Device(){return deviceAvailable?&testDevice278:nullptr;}
 bool Mapped(const rage::CLightSource&){return hasMap;}
 vehicle_box216::Output ConsumePlan317(const rage::CLightSource&,uint32_t,uint32_t){return state.output;}
 template<class T> bool Copy(uintptr_t at,T& out){return Liberty20::Copy(at,&out,sizeof(out));}
 #include "proxy278-car-helpers372-extracted.inc"
 #include "proxy278-car-extracted.inc"
}
namespace FixtureShadow244 {
 struct Record {uint32_t owner{},frame{},key{};uint16_t modelIndex{};proxy278::Pose pose{};traffic_signal::Identity identity{};};
 Record record;bool requested=true;std::atomic_flag lock=ATOMIC_FLAG_INIT;
 const Record* Find259(uint32_t key,uint32_t frame){return record.key==key&&record.frame==frame?&record:nullptr;}
 bool Fresh(const Record& r){return fixtureFresh&&r.owner==record.owner&&r.frame==CShadows::frame;}
}
namespace CaptureDiagnostic44 {std::atomic<bool> sampleSources{false};}
namespace ShadowTrace34 {
struct Event {uint32_t stage,frame,tick,key;int32_t a,b,c,d;float x,y,z,w;};
bool Tracked(uint32_t) noexcept {return false;}
void Emit(Event) noexcept {}
}
namespace ProxyEmitter332 {
 struct Witness {unsigned family{};traffic_signal::Identity identity{};};
 bool enabled=false,fresh=true;unsigned family=1,binds=0,validations=0;
 bool Bind(const rage::CLightSource&,uint32_t,Witness& w){if(!enabled)return false;++binds;w.family=family;w.identity={0x10000,0x20000,0x40000,0x88000,0,1,7};return true;}
 bool Fresh(const Witness&){++validations;return fresh;}
}
#include "proxy278-callbacks-extracted.inc"
void Reset(){
 using namespace ProxyShadows278;
 memory.Reset();for(unsigned i=0;i<13;++i)memory.Entity(true,i,3.f+float(i)*2);
 for(unsigned i=0;i<5;++i)memory.Entity(false,i,4.f+float(i)*2);
 for(auto& cell:snapshots){cell.value={};cell.busy.clear();}
 for(auto& cell:VehicleBoxes216::snapshots){cell.value={};cell.busy.clear();}
 inputs=fixture278::Memory::Inputs;current={};selector={};nextSnapshot=0;sequence=captureOwner=renderOwner=0;
 copiedFrame=UINT32_MAX;busy=markerPending=false;pendingDevice=nullptr;
 captures=draws=clears=refused=matched=unmatched=0;active=true;addonActive=true;bExtraNightShadows=true;
 ProxyEmitter332::binds=ProxyEmitter332::validations=0;ProxyEmitter332::enabled=false;ProxyEmitter332::fresh=true;ProxyEmitter332::family=1;
 allocator=deviceAvailable=true;hasMap=fixtureFresh=false;uploadObserver={};testDevice278={};
 FixtureShadow244::record={};FixtureShadow244::lock.clear();
 built=drawn=0x123456;CShadows::pFrameCounter=&CShadows::frame;CShadows::frame=10;CPlayer::getLocalPlayerPed=CPlayer::Player;
 testLight278={};testLight278.mPosition={0,0,8};testLight278.mRadius=60;testLight278.mIntensity=1;testLight278.mShadowCacheIndex=-1;testLight278.mCastShadows=9;
 VehicleBoxes216::proxyAuxiliary278={.2f,.4f};
 VehicleBoxes216::active=true;VehicleBoxes216::pairedProxy278=true;VehicleBoxes216::owner=0;VehicleBoxes216::validations305=0;VehicleBoxes216::validationOrder305.clear();
 VehicleBoxes216::refused=VehicleBoxes216::draws=0;VehicleBoxes216::current={};VehicleBoxes216::state.output={};
 VehicleBoxes216::markerPending372=false;VehicleBoxes216::markerDevice372=nullptr;
}
SafetyHookContext Registers(){SafetyHookContext r{};r.edi=uint32_t(uintptr_t(&testLight278)+0x28);r.eax=0xabcdef;r.eflags=0x246;return r;}
void CaptureScene(){auto regs=Registers();ProxyShadows278::Capture(regs);assert(ProxyShadows278::captures==1);}
void CheckCleared(){assert((testDevice278.constants[180]==std::array<float,4>{}));}
int main(){
 using namespace ProxyShadows278;
 Reset();CaptureScene();assert(snapshots[0].value.propCount==13&&snapshots[0].value.pedCount==5);
 auto regs=Registers(),beforeRegs=regs;Lookup(regs);
 assert(draws==1&&markerPending&&testDevice278.calls.size()==3);assert(testDevice278.calls[0].start==180&&testDevice278.calls[1].start==151&&testDevice278.calls[1].count==29&&testDevice278.calls[2].start==180);
 assert((testDevice278.constants[180]==std::array<float,4>{278,-278,4,12}));
 assert(testDevice278.constants[155][2]==.2f&&testDevice278.constants[155][3]==.4f);
 assert(!std::memcmp(&regs,&beforeRegs,sizeof(regs)));
 active=false;AfterDraw(regs);CheckCleared();assert(!markerPending); // in-flight Off cleanup
 // The actual accepted car Lookup uploads the production auxiliary derived
 // from c149.Y, before enabling c150. Proxy upload keeps its exact Z/W lanes.
 Reset();CaptureScene();auto& carOutput=VehicleBoxes216::state.output;carOutput.count=1;
 for(unsigned i=0;i<carOutput.constants.size();++i)carOutput.constants[i]=float(i+1);
 carOutput.constants[25]=16.2f;std::array<float,2> auxiliary{};proxy278::DecodeCarAuxiliary(16.2f,auxiliary);
 regs=Registers();VehicleBoxes216::Lookup(regs);
 assert(testDevice278.calls.size()==4&&testDevice278.calls[0].start==150&&testDevice278.calls[1].start==155&&testDevice278.calls[2].start==143&&testDevice278.calls[3].start==150);
 assert((testDevice278.constants[150]==std::array<float,4>{216,-216,1,1}));
 assert(testDevice278.constants[155][2]==auxiliary[0]&&testDevice278.constants[155][3]==auxiliary[1]);
 // The draw-local C149.Y is the exact previously decoded radius; the state
 // retains its encoded input, and all other payload lanes remain untouched.
 assert(carOutput.constants[25]==16.2f);
 for(unsigned lane=0;lane<28;++lane)assert(testDevice278.constants[143+lane/4][lane%4]==
   (lane==25?auxiliary[0]:carOutput.constants[lane]));
 Lookup(regs);assert(testDevice278.constants[155][2]==auxiliary[0]&&testDevice278.constants[155][3]==auxiliary[1]);
 assert((testDevice278.constants[180]==std::array<float,4>{278,-278,4,12}));AfterDraw(regs);CheckCleared();
 assert((testDevice278.constants[150]==std::array<float,4>{}));
 assert(!VehicleBoxes216::markerPending372&&!VehicleBoxes216::markerDevice372);
 // A subsequent native command can skip Lookup; neither family's preceding
 // payload is enabled after the actual shared post-draw callback.
 const auto completedCalls372=testDevice278.calls.size();AfterDraw(regs);
 assert(testDevice278.calls.size()==completedCalls372);
 for(unsigned old=0;old<2;++old){Reset();VehicleBoxes216::pairedProxy278=old!=0;
  VehicleBoxes216::state.output.count=1;VehicleBoxes216::state.output.constants[25]=16.2f;
  if(old)testDevice278.failStart=155;
  regs=Registers();VehicleBoxes216::Lookup(regs);
  if(old){assert(testDevice278.calls.size()==2&&testDevice278.constants[150][0]==0);}
  else {assert(testDevice278.calls.size()==3&&testDevice278.calls[1].start==143&&testDevice278.constants[150][0]==216);assert(testDevice278.constants[149][1]==16.2f);}
  assert(VehicleBoxes216::markerPending372==!old);AfterDraw(regs);
  assert(!VehicleBoxes216::markerPending372&&!VehicleBoxes216::markerDevice372);
  assert((testDevice278.constants[150]==std::array<float,4>{}));
 }
 // Environmental and traffic source draws use the same production fallback
 // path, including current RGB/intensity and point/spot type. No lamp model gate.
 for(unsigned family=1;family<=2;++family){
  Reset();ProxyEmitter332::enabled=true;ProxyEmitter332::family=family;CaptureScene();
  testLight278.mType=family==1?rage::LT_POINT:rage::LT_SPOT;
  testLight278.mFlags=family==1?4u:0x204u;regs=Registers();Lookup(regs);
  assert(draws==1&&testDevice278.constants[180][2]==4&&testDevice278.constants[180][3]==12);
  assert(ProxyEmitter332::binds==1&&ProxyEmitter332::validations==1);
  assert((testLight278.mIntensity==1&&testLight278.mRadius==60&&testLight278.color==std::array<float,4>{}));
  AfterDraw(regs);CheckCleared();
  for(unsigned stale=0;stale<2;++stale){
   Reset();ProxyEmitter332::enabled=true;ProxyEmitter332::family=family;CaptureScene();regs=Registers();
   if(!stale)ProxyEmitter332::fresh=false;
   else uploadObserver=[](unsigned start,const float*){if(start==151)ProxyEmitter332::fresh=false;};
   Lookup(regs);
   assert(draws==1&&markerPending&&ProxyEmitter332::validations==1);
   assert(testDevice278.calls.size()==4&&testDevice278.calls[1].start==151&&testDevice278.calls[2].start==151);
   AfterDraw(regs);CheckCleared();
   // A current packet is still required when the ranking witness is lost.
   Reset();ProxyEmitter332::enabled=true;ProxyEmitter332::family=family;CaptureScene();regs=Registers();
   unsigned uploads{};
   uploadObserver=[&](unsigned start,const float*){
    if(start!=151)return;
    if(++uploads==1)ProxyEmitter332::fresh=false;
    if(uploads==2)testLight278.mRadius+=1;
   };
   Lookup(regs);CheckCleared();assert(!draws&&!markerPending&&uploads==2);
  }
  Reset();ProxyEmitter332::enabled=true;ProxyEmitter332::family=family;CaptureScene();hasMap=true;regs=Registers();Lookup(regs);
  CheckCleared();assert(!draws); // real mapped coverage remains authoritative
 }
 // Every reachable early return first clears a previous marker. Diagnostics
 // are not enabled in these calls; zero cars never bypasses this callback.
 for(unsigned gate=0;gate<12;++gate){Reset();CaptureScene();testDevice278.constants[180]={278,-278,4,12};
  if(gate==0)addonActive=false;
  if(gate==1)allocator=false;
  if(gate==2)bExtraNightShadows=false;
  if(gate==3)regs.edi=0;
  if(gate==4)CShadows::pFrameCounter=nullptr;
  if(gate==5)drawn++;
  if(gate==6)snapshots[0].value.tick-=150;
  if(gate==7)snapshots[0].value.frame-=4;
  if(gate==8)busy=true;
  if(gate==9)renderOwner=GetCurrentThreadId()+1;
  if(gate==10)testLight278.mIntensity=0;
  if(gate==11)testLight278.mType=rage::LT_DIR;
  if(gate!=3)regs=Registers();Lookup(regs);CheckCleared();assert(draws==0&&testDevice278.calls.size()==1);
 }
 Reset();CaptureScene();hasMap=true;regs=Registers();Lookup(regs);CheckCleared();assert(!draws); // native ped/ordinary-prop coverage
 Reset();CaptureScene();memory.Put(0x40000,uint8_t(2));regs=Registers();Lookup(regs);
 assert(draws==1&&testDevice278.constants[180][3]==12); // reselect valid records after a slot recycle
 AfterDraw(regs);CheckCleared();
 Reset();CaptureScene();fixtureFresh=true;FixtureShadow244::record={0x20000,10,9,7,snapshots[0].value.props[0].pose,{0x11000,0x20000,0x40000,0x20000,0,1,7}};
 regs=Registers();Lookup(regs);assert(draws==1&&testDevice278.constants[180][3]==12);
 // Native key/model/pose alias exclusion must remove only the exact support.
 for(unsigned i=0;i<12;++i){const unsigned bank=i%3,column=i/3;assert(testDevice278.constants[156+bank*8][column]!=3.f);}
 AfterDraw(regs);CheckCleared();
 for(unsigned failure=0;failure<5;++failure){Reset();CaptureScene();regs=Registers();
  if(failure==0)testDevice278.failStart=151;
  if(failure==1)testDevice278.failMarker=true;
  if(failure==2)uploadObserver=[](unsigned start,const float*){if(start==151)++CShadows::frame;};
  if(failure==3)uploadObserver=[](unsigned start,const float*){if(start==151)testLight278.mRadius+=1;};
  if(failure==4)uploadObserver=[](unsigned start,const float*){if(start==151)memory.Put(0x40000,uint8_t(2));};
  Lookup(regs);CheckCleared();assert(draws==0&&!markerPending);
 }
 Reset();CaptureScene();testDevice278.failStart=180;regs=Registers();Lookup(regs);assert(testDevice278.calls.size()==1&&!draws);
 Reset();CaptureScene();deviceAvailable=false;regs=Registers();Lookup(regs);assert(testDevice278.calls.empty()&&!draws);
 Reset();CaptureScene();regs=Registers();Lookup(regs);deviceAvailable=false;AfterDraw(regs);assert(markerPending);
 deviceAvailable=true;AfterDraw(regs);CheckCleared();assert(!markerPending);
 // A callback-induced frame/list handover invalidation never publishes a cell.
 Reset();memory.observe=[](uint64_t at){if(at==0x9003c)++CShadows::frame;};regs=Registers();Capture(regs);assert(!captures&&!snapshots[0].value.list);
 Reset();auto& carCell=VehicleBoxes216::snapshots[0];carCell.value.list=built;carCell.value.frame=10;carCell.value.tick=GetTickCount();carCell.value.count=1;
 carCell.value.sequence=1;
 carCell.value.cars[0]={{4,0,1},1,1,1,1,0,0x80000,0,1};CaptureScene();assert(snapshots[0].value.pedCount==4);
 Reset();auto& older=VehicleBoxes216::snapshots[0];older.value.list=built;older.value.frame=10;older.value.tick=GetTickCount();older.value.count=1;older.value.sequence=1;
 older.value.cars[0]={{4,0,1},1,1,1,1,0,0x80000,0,1};
 auto& newer=VehicleBoxes216::snapshots[1];newer.value=older.value;newer.value.sequence=2;newer.value.cars[0].centre.x=70;
 CaptureScene();assert(snapshots[0].value.pedCount==5); // no union with older car poses
 // Numeric rejection never treats a stale captured car as authority. Current
 // list/frame/age admission still precedes every containment/validation pair.
 for(unsigned stale305=0;stale305<4;++stale305){
  Reset();auto& cars305=VehicleBoxes216::snapshots[0].value;cars305.list=built;cars305.frame=10;cars305.tick=GetTickCount();cars305.sequence=1;cars305.count=160;
  for(unsigned n305=0;n305<cars305.count;++n305)cars305.cars[n305]={{200.f+float(n305)*3.f,0,1},1,1,1,1,0,0x80000+n305*0x100,0,1};
  if(stale305==1)cars305.frame=9;
  if(stale305==2)cars305.list++;
  if(stale305==3)cars305.tick-=150;
  CaptureScene();assert(snapshots[0].value.pedCount==5&&!VehicleBoxes216::validations305);
 }
 // Potential overlaps keep every original fresh generation check in order.
 Reset();auto& overlap305=VehicleBoxes216::snapshots[0].value;overlap305.list=built;overlap305.frame=10;overlap305.tick=GetTickCount();overlap305.sequence=1;overlap305.count=160;
 for(unsigned n305=0;n305<overlap305.count;++n305)overlap305.cars[n305]={{4,0,1},1,1,1,1,0,0x80000+n305*0x100,0,0};
 CaptureScene();assert(snapshots[0].value.pedCount==5&&VehicleBoxes216::validations305==160);
 for(unsigned n305=0;n305<160;++n305)assert(VehicleBoxes216::validationOrder305[n305]==0x80000+n305*0x100);
 Reset();auto& ordered305=VehicleBoxes216::snapshots[0].value;ordered305.list=built;ordered305.frame=10;ordered305.tick=GetTickCount();ordered305.sequence=1;ordered305.count=2;
 ordered305.cars[0]={{4,0,1},1,1,1,1,0,0x80000,0,0};ordered305.cars[1]=ordered305.cars[0];ordered305.cars[1].owner+=0x100;ordered305.cars[1].generation=1;
 CaptureScene();assert(snapshots[0].value.pedCount==4&&VehicleBoxes216::validations305==2);
 assert((VehicleBoxes216::validationOrder305==std::vector<uint32_t>{0x80000,0x80100}));
 // Execute actual capture, upload and post-draw callbacks with adversarial FP
 // and LastError changes from the testDevice278, retaining all caller register bytes.
 Reset();CaptureScene();regs=Registers();beforeRegs=regs;alignas(16) uint8_t before[512]{},after[512]{};
 __asm fninit
 __asm fld1
 _mm_setcsr(0x5f80);SetLastError(0x278);_fxsave(before);Lookup(regs);AfterDraw(regs);_fxsave(after);
 assert(!std::memcmp(before,after,28)&&!std::memcmp(before+32,after+32,10));
 assert(GetLastError()==0x278&&!std::memcmp(&regs,&beforeRegs,sizeof(regs)));CheckCleared();
 __asm fninit
 _mm_setcsr(0x1f80);
 std::cout<<"Actual proxy callbacks: main capture, no-car full 4/12 bind, native/fixture gates, stale/recycle reselection, upload failures, post-draw/Off/testDevice278 clearing, FP and LastError passed.\n";
 return 0;
}
