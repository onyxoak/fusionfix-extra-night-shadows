#define NOMINMAX
#include <windows.h>
#include <array>
#include <atomic>
#include <algorithm>
#include <cassert>
#include <cstring>
#include <cstdio>
#include <vector>
#include <span>
#include <cwchar>
#include <cstdlib>
#include "core/standalone-game-abi.hpp"
#include "core/VehicleHandoff317.hpp"
#include "core/ShadowAllocationPass.hpp"
#include "core/VehicleMapProjection317.hpp"
#include "core/ModernMapProjection398.hpp"
#include "core/ShadowViewPriority.hpp"
struct SafetyHookContext {uint32_t esi{},esp{},edi{},eax{},ecx{};};struct SafetyHookMid {};
namespace ModelEffectObserver {struct LastErrorScope {~LastErrorScope(){SetLastError(GetLastError());}};}
namespace fusionfix::shadows {struct FloatingPointState {~FloatingPointState(){SetLastError(GetLastError());}};}
namespace traffic_signal::fresh_page {struct Operation44 {explicit Operation44(unsigned){}};}
namespace immediate_region33 {struct Scope {~Scope(){SetLastError(GetLastError());}};}
namespace proxy278 {void DecodeCarAuxiliary(float,std::array<float,2>&){}}
namespace CShadows {uint32_t frame=1;uint32_t* pFrameCounter=&frame;}
namespace PlayerShadowAllocation {
struct Multiplicity317 {bool ambiguous{};bool Ambiguous(uint32_t){return ambiguous;}};
struct State317 {fusionfix::shadows::budget::ShadowAllocationPass pass;Multiplicity317 keyMultiplicity;bool committed=false;uint32_t frame{},depth=1;}state;bool publicationEnabled=true;
bool Enabled(){return true;}const void* SceneViewport(){return nullptr;}
fusionfix::shadows::ShadowView ReadGameplayView(){return {};}
}
namespace OwnHeadlightCaster {struct Context317 {uint64_t boxPlanGeneration317{};};thread_local Context317 context;}
// Fake native RVAs occupy [0,0x1800000). Real packet pointers must never
// alias that namespace under a different ASLR heap layout. Reserve the backing
// at a checked high address; the span retains the existing fixture operations.
class FixtureMemory322 {
 uint8_t* data_{};
public:
 static constexpr size_t Bytes=0x1800000;
 FixtureMemory322(){
  _set_abort_behavior(0,_WRITE_ABORT_MSG|_CALL_REPORTFAULT);SetErrorMode(SEM_NOGPFAULTERRORBOX);
  // Several valid high placements exercise the same mapping in repeat checks.
  wchar_t setting[32]{};const auto n=GetEnvironmentVariableW(L"LS_FIXTURE_BASE322",setting,32);
  uintptr_t hint=n&&n<32?uintptr_t(std::wcstoul(setting,nullptr,0)):uintptr_t(0x30000000);
  assert(hint>=0x10000000&&hint<=0x70000000&&!(hint&0xffff));
  data_=static_cast<uint8_t*>(VirtualAlloc(reinterpret_cast<void*>(hint),Bytes,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
  assert(data_&&reinterpret_cast<uintptr_t>(data_)==hint&&reinterpret_cast<uintptr_t>(data_)>Bytes);
 }
 ~FixtureMemory322(){if(data_)VirtualFree(data_,0,MEM_RELEASE);}
 FixtureMemory322(const FixtureMemory322&)=delete;FixtureMemory322& operator=(const FixtureMemory322&)=delete;
 std::span<uint8_t> View()const noexcept{return {data_,Bytes};}
};
static FixtureMemory322 backing322;
static uintptr_t game=0;static uint32_t tick317=100;static auto memory317=backing322.View();
static bool extra317=true;
static bool snapshot317=true,mapped317=false;
static uint32_t nativeGeneration317=3;static void (*validationInterleave317)()=nullptr;
struct Device317 {unsigned outputCars{};std::array<float,28> constants{};HRESULT SetPixelShaderConstantF(unsigned at,const float* data,unsigned){if(at==150&&data[0]==0)outputCars=0;if(at==143){std::copy_n(data,28,constants.begin());for(unsigned i=0;i<3;++i)if(data[i*8+3]>=16.f)++outputCars;}return S_OK;}}device317;
using IDirect3DDevice9=Device317;
namespace VehicleBoxes216 {
#include "proxy278-car-state372-extracted.inc"
std::atomic<bool> active{true},zeroLightGuard227{true};bool pairedProxy278=false;std::array<float,2> proxyAuxiliary278{};
vehicle_box216::Settings settings;uint32_t* drawnList=nullptr;
// Use the production shared snapshot ring and TLS declarations, including owner.
#include "handoff324-state-extracted.inc"
Device317* Device(){return &device317;}
#ifdef CE_OWNER_INIT324
bool useRealSnapshot324=false;
bool CurrentSnapshotActual324(uint32_t,uint32_t) noexcept;
bool CurrentSnapshot(uint32_t frame,uint32_t now){return snapshot317&&(!useRealSnapshot324||CurrentSnapshotActual324(frame,now));}
#else
bool CurrentSnapshot(uint32_t,uint32_t){return snapshot317;}
#endif
bool Validate(const vehicle_box216::Car& c,uint32_t e,uint32_t t){if(validationInterleave317){auto hook=validationInterleave317;validationInterleave317=nullptr;hook();}return c.generation==nativeGeneration317&&((t==2&&e==c.owner)||(t==3&&e==c.owner+1000));}
bool Mapped(const rage::CLightSource&){return mapped317;}
template<class T>bool Copy(uintptr_t at,T& out){if(at==uintptr_t(CShadows::pFrameCounter)&&sizeof(T)==4){std::memcpy(&out,&CShadows::frame,4);return true;}const auto base=reinterpret_cast<uintptr_t>(memory317.data());if(at>=base&&at-base+sizeof(out)<=memory317.size())at-=base;if(at>=0x10000&&uint64_t(at)+sizeof(out)<=memory317.size()){std::memcpy(&out,memory317.data()+at,sizeof(out));return true;}return false;}
#ifdef CE_OWNER_INIT324
#define CurrentSnapshot CurrentSnapshotActual324
#include "handoff324-snapshot-extracted.inc"
#undef CurrentSnapshot
#endif
#define GetTickCount() tick317
#include "VehicleMapHandoff317Runtime.inc"
#include "proxy278-car-helpers372-extracted.inc"
#include "handoff317-car-extracted.inc"
#undef GetTickCount
}
using namespace VehicleBoxes216;
template<class T>void put(uintptr_t at,const T& value){const auto base=reinterpret_cast<uintptr_t>(memory317.data());if(at>=base&&at-base+sizeof(value)<=memory317.size())at-=base;assert(at+sizeof(value)<=memory317.size());std::memcpy(memory317.data()+at,&value,sizeof(value));}
rage::CLightSource packet317;
const uintptr_t Source317Address=reinterpret_cast<uintptr_t>(memory317.data())+0x30000;constexpr uintptr_t Stack317Address=0x70000;
void packet(){put(Source317Address,packet317);}
void buildrow(unsigned slot=1){const auto a=vehicle_map317::NativeRowsRva+slot*0x110;std::fill_n(memory317.data()+a,0x110,uint8_t{});
 std::memcpy(memory317.data()+a+0xC0,&packet317.mPosition,16);std::memcpy(memory317.data()+a+0xD0,&packet317.mDirection,16);
 put(a+0xE0,packet317.mRadius);put(a+0xF0,packet317.mShadowCacheIndex);put(a+0xF8,packet317.mCastShadows);
 put(a+0xFC,uint32_t(4));put(a+0xEC,uint8_t(packet317.mRoomIndex>0&&packet317.mInteriorIndex!=-1));put(a+0xED,uint8_t(1));
}
void draw(){SafetyHookContext r{};r.edi=Source317Address+0x28;Lookup(r);}
void realCommit320(){
 namespace budget=fusionfix::shadows::budget;auto& state320=PlayerShadowAllocation::state;
 uint32_t count{};assert(Copy(fusionfix::shadows::ce::allocation::LightCountRva,count));
 auto* lights=reinterpret_cast<rage::CLightSource*>(Source317Address);
 state320.frame=CShadows::frame;state320.depth=1;state320.committed=false;
 state320.pass.Begin({CShadows::frame,tick317,1,false},lights,count,true);
 for(unsigned i=0;i<count;++i){budget::Candidate c{};c.index=i;c.key=uint32_t(lights[i].mCastShadows);c.generation=11+i;c.kind=budget::Kind::Lamp;c.engineEligible=true;c.influencesPlayer=true;c.distanceSquared=1;
  state320.pass.Observe(c,lights+i);}
 std::array<int32_t,7> indices{};indices.fill(-1);
 for(unsigned slot=1;slot<=7;++slot){vehicle_map317::Projection projection{};if(!NativeProjection317(slot,projection))continue;
  for(unsigned i=0;i<count;++i)if(uint32_t(lights[i].mCastShadows)==projection.key){indices[slot-1]=int32_t(i);break;}}
 assert(state320.pass.Active());assert(state320.pass.Commit(lights,count,indices.data(),true,true));
 assert(!state320.pass.Active());state320.committed=PlayerShadowAllocation::publicationEnabled;
}
void select(){packet();buildrow();realCommit320();Selected317();}
void copybank(unsigned bank){put(vehicle_map317::WriteBankRva,uint32_t(bank));const auto target=vehicle_map317::DeferredRowsRva+bank*0x880;
 std::memcpy(memory317.data()+target,memory317.data()+vehicle_map317::NativeRowsRva,0x880);
 put(Stack317Address,uint32_t(target));put(Stack317Address+4,uint32_t(vehicle_map317::NativeRowsRva));put(Stack317Address+8,uint32_t(0x880));
 SafetyHookContext r{bank,Stack317Address,0};Copied317(r);
}
uint64_t prepare(){const auto token=PreparePass317(uint32_t(packet317.mCastShadows),1);OwnHeadlightCaster::context.boxPlanGeneration317=token;return token;}
void next(){++CShadows::frame;tick317+=16;}
void reset(){std::fill(memory317.begin(),memory317.end(),uint8_t{});nativeGeneration317=3;validationInterleave317=nullptr;PlayerShadowAllocation::state.committed=false;PlayerShadowAllocation::state.depth=1;PlayerShadowAllocation::publicationEnabled=true;snapshot317=true;mapped317=false;
 markerPending372=false;markerDevice372=nullptr;
 state={};owner=0;current={};current.list=uint32_t(Source317Address);current.count=2;current.cars[0]={{0,0,1},2,1,1,0,1,100,2,3};current.cars[1]={{3,0,1},2,1,1,0,1,101,3,3};
 settings={};settings.perCar=0;settings.decideMs=0;settings.fadeInMs=0;
 nativeBoard317={};bankBoards317={};plans317={};invocations317={};nativeEpoch317=0;nextPlan317=0;commandSequence317=0;atlasResourceEpoch317=1;
 for(auto& record:commands317){record.status=0;record.handle=0;record.object=0;record.objectWords={};record.snapshot={};record.atlas=record.sourceTexture=0;}
 for(auto& tile:tileHandles317)tile=0;for(auto& epoch:bankEpoch317)epoch=0;boardLock317.clear();
 planned317=consumed317=selected317=copied317=projectionRejected317=bankGenerationRefused317=rejected317=0;
 OwnHeadlightCaster::context={};CShadows::frame=1;tick317=100;device317={};addonActive=true;bExtraNightShadows.value=&extra317;
 packet317={};packet317.mPosition={0,0,8};packet317.mDirection={0,0,-1};packet317.mRadius=20;packet317.mIntensity=10;packet317.mCastShadows=9;packet317.mFlags=4;packet317.mType=rage::LT_POINT;packet317.mInteriorIndex=3;packet317.mRoomIndex=1;packet317.mShadowCacheIndex=-1;
 put(vehicle_map317::TempTextureRva,uint32_t(0xa0000));put(vehicle_map317::AtlasTextureRva,uint32_t(0xb0000));put(0xc36780,uint8_t(1));
 put(fusionfix::shadows::ce::allocation::LightArrayPointerRva,uint32_t(Source317Address));put(fusionfix::shadows::ce::allocation::LightCountRva,uint32_t(1));packet();draw();assert(device317.outputCars==2);next();select();
}
uintptr_t produce(uint64_t token,uintptr_t object=0){
 auto* record=CommandFor317(token);assert(record);if(!object)object=0x80000+((token&127u)-1)*32;
 Plan317* plan=nullptr;for(auto& value:plans317)if(value.token==token)plan=&value;assert(plan);
 const std::array<uint32_t,4> words{uint32_t(game+vehicle_map317::CommandVtableRva),uint32_t(token>>7),uint32_t(game+vehicle_map317::CompletionThunkRva),plan->plan.slot+8};put(object,words);
 OwnHeadlightCaster::context.boxPlanGeneration317=token;SafetyHookContext regs{};regs.eax=uint32_t(object);CommandProduced317(regs);assert(record->status==2);FinishPass317(token);return object;
}
uintptr_t enter(uintptr_t object,uintptr_t stack=0x90000){
 std::array<uint32_t,4> words{};assert(Copy(object,words));put(stack,uint32_t(game+vehicle_map317::CommandReturnRva));put(stack+4,words[3]);
 SafetyHookContext regs{};regs.ecx=uint32_t(object);regs.esp=uint32_t(stack);AtlasThunk317(regs);return stack;
}
void commit(uint32_t slot=1,uintptr_t entry=0x90000){
 uint32_t source{},atlas{};Copy(vehicle_map317::TempTextureRva,source);Copy(vehicle_map317::AtlasTextureRva,atlas);
 put(entry-20,std::array<uint32_t,5>{source,atlas,slot+8,4,0});SafetyHookContext regs{};regs.esp=uint32_t(entry-20);AtlasCommitted317(regs);
}
void raster(uint64_t token){auto* r=CommandFor317(token);assert(r);auto object=produce(token);enter(object);commit(r->snapshot.plan.slot);}
void mapped(unsigned bank=0){put(vehicle_map317::ReadBankRva,uint32_t(bank));mapped317=true;}
int main(int argc,char** argv){
 _set_abort_behavior(0,_WRITE_ABORT_MSG|_CALL_REPORTFAULT);SetErrorMode(SEM_NOGPFAULTERRORBOX);
 // REAL successful Commit ends collection (Active=false), yet its current
 // committed receipt authorizes this post-selection observer until invocation
 // end. This used to be masked by an impossible always-Active fixture.
 reset();assert(!PlayerShadowAllocation::state.pass.Active());assert(selected317==1&&nativeEntries317==1);
 auto refused320=[] {const auto before=selected317.load();Selected317();assert(selected317==before);};
 auto& actual320=PlayerShadowAllocation::state;
 actual320.committed=false;refused320();actual320.committed=true;
 PlayerShadowAllocation::publicationEnabled=false;refused320();PlayerShadowAllocation::publicationEnabled=true;
 actual320.depth=2;refused320();actual320.depth=0;refused320();actual320.depth=1;
 --actual320.frame;refused320();++actual320.frame;
 put(fusionfix::shadows::ce::allocation::LightCountRva,uint32_t(2));refused320();put(fusionfix::shadows::ce::allocation::LightCountRva,uint32_t(1));
 put(fusionfix::shadows::ce::allocation::LightArrayPointerRva,uint32_t(Source317Address+sizeof(packet317)));refused320();put(fusionfix::shadows::ce::allocation::LightArrayPointerRva,uint32_t(Source317Address));
 actual320.pass.EndInvocation();refused320();
 realCommit320();Selected317();assert(selected317==2);
 actual320.pass.Cancel();refused320();
 realCommit320();actual320.pass.Begin({CShadows::frame,tick317,1,false},reinterpret_cast<void*>(Source317Address),1,true);refused320();
 fusionfix::shadows::budget::Candidate invalidated320{};invalidated320.key=9;invalidated320.index=0;invalidated320.kind=fusionfix::shadows::budget::Kind::Lamp;invalidated320.distanceSquared=1;invalidated320.engineEligible=true;invalidated320.influencesPlayer=true;invalidated320.generation=11;actual320.pass.Observe(invalidated320,reinterpret_cast<void*>(Source317Address));
 packet317.mColor.x=.25f;packet();std::array<int32_t,7> aborted320{};aborted320.fill(-1);aborted320[0]=0;
 assert(!actual320.pass.Commit(reinterpret_cast<void*>(Source317Address),1,aborted320.data(),true,true));refused320();
 if(argc==2&&!strcmp(argv[1],"--commit-only")){std::puts("PASS320 real Begin/Observe/Commit->actual Selected: committed Active=false accepted; uncommitted, unpublished, nested, stale input/frame, ended/new invocation and aborted receipt refused.");return 0;}
 reset();copybank(0);mapped();auto a=prepare();assert(a);assert(!Exclude(9,999,2));assert(!Exclude(9,100,1));assert(Exclude(9,100,2));
 // No record is a content witness until the real native atlas copy returns.
 draw();assert(!device317.outputCars);raster(a);draw();assert(device317.outputCars==1&&planned317==1&&consumed317==1);assert(device317.constants[0]==0);
 current.cars[0].centre.x=5;current.cars[0].fx=1;current.cars[0].fy=0;draw();assert(device317.outputCars==1&&device317.constants[0]==5&&device317.constants[4]==1);
 current.count=0;draw();assert(!device317.outputCars);
 // Occupant-only exclusion cannot authorize a car body.
 reset();copybank(0);mapped();a=prepare();assert(Exclude(9,1100,3));raster(a);draw();assert(!device317.outputCars);
 a=prepare();assert(Exclude(9,101,2));raster(a);draw();assert(device317.outputCars==1&&device317.constants[0]==3);
 // Precommit B leaves actual atlas A intact; committing B replaces its mask.
 reset();copybank(0);mapped();a=prepare();assert(Exclude(9,100,2));raster(a);draw();assert(device317.outputCars==1&&device317.constants[0]==0);
 auto b=prepare();assert(b&&b!=a);assert(Exclude(9,101,2));draw();assert(device317.outputCars==1&&device317.constants[0]==0);
 auto object=produce(b);enter(object);draw();assert(device317.outputCars==1&&device317.constants[0]==0);commit();draw();assert(device317.outputCars==1&&device317.constants[0]==3);
 // Metadata selection/copy is not texture replacement. No-Capture reuse keeps
 // the existing omitted-car compensation while fresh pool lifetime is valid.
 reset();copybank(0);mapped();a=prepare();assert(Exclude(9,100,2));raster(a);
 next();select();copybank(1);mapped(1);draw();assert(device317.outputCars==1&&device317.constants[0]==0);
 tick317+=2500;CShadows::frame+=120;current.cars[0].centre.x=7;current.cars[0].width=1.5f;draw();assert(device317.outputCars==1&&device317.constants[0]==7);snapshot317=false;draw();assert(!device317.outputCars);snapshot317=true;nativeGeneration317=4;draw();assert(!device317.outputCars);
 // Mutable brightness/color does not invalidate an unchanged atlas projection.
 reset();copybank(0);mapped();a=prepare();assert(Exclude(9,100,2));raster(a);packet317.mIntensity=1;packet317.mColor={1,0,0,1};packet();draw();assert(device317.outputCars==1);
 // Both key directions create their own actual rendered-content witness.
 for(unsigned key:{10u,9u}){reset();const auto oldKey=key==10?9u:10u;packet317.mCastShadows=int32_t(oldKey);select();copybank(0);mapped();a=prepare();assert(Exclude(oldKey,100,2));raster(a);
  next();packet317.mCastShadows=int32_t(key);select();copybank(1);mapped(1);b=prepare();assert(b);assert(!Exclude(oldKey,100,2));raster(b);draw();assert(!device317.outputCars);
  b=prepare();assert(Exclude(key,100,2));raster(b);draw();assert(device317.outputCars==1);
 }
 // Projection/context changes create a new plan/mask. With no body
 // exclusion in that new render, never borrow the prior grouping/mask.
 for(unsigned field=0;field<6;++field){reset();copybank(0);mapped();a=prepare();assert(Exclude(9,100,2));raster(a);
  if(field==0)packet317.mPosition.x+=.25f;if(field==1)packet317.mRadius+=1;if(field==2)packet317.mType=rage::LT_SPOT;
  if(field==3)++packet317.mInteriorIndex;if(field==4)++packet317.mRoomIndex;if(field==5)packet317.mFlags|=0x200;
  select();copybank(1);mapped(1);b=prepare();assert(b);
  for(const auto& prepared:plans317)if(prepared.token==b)for(bool omitted:prepared.plan.bodyExcluded)assert(!omitted);
  raster(b);draw();assert(!device317.outputCars);
  // A separate exact-current render can omit the body and publish its OWN mask.
  b=prepare();assert(b&&Exclude(9,100,2));raster(b);draw();assert(device317.outputCars==1);
 }
 for(unsigned field=0;field<5;++field){reset();copybank(0);if(field==0)packet317.mDirection.x=.1f;if(field==1)++packet317.mRoomIndex;
  if(field==2)packet317.mType=rage::LT_SPOT;if(field==3)packet317.mPosition.x=1;if(field==4)packet317.mRadius=19;packet();assert(!prepare());assert(!Exclude(9,100,2));}
 // Source membership is frozen within a render; next render uses new choices.
 reset();copybank(0);mapped();a=prepare();assert(Exclude(9,100,2));current.count=0;raster(a);draw();assert(!device317.outputCars);
 // No authenticated completion command: actual copy invalidates older masks;
 // source key equality is never enough to manufacture a content witness.
 reset();copybank(0);mapped();a=prepare();assert(Exclude(9,100,2));raster(a);commit(1,0x91000);draw();assert(!device317.outputCars);
 // Full room/source freshness is required before exclusion, not a boolean.
 reset();copybank(0);a=prepare();packet317.mRoomIndex=2;packet();assert(!Exclude(9,100,2));FinishPass317(a);
 reset();copybank(0);snapshot317=false;assert(!prepare());
 reset();copybank(0);put(fusionfix::shadows::ce::allocation::LightCountRva,uint32_t(2));assert(!prepare());
 // Refused metadata operations cannot erase actual retained atlas content.
 reset();copybank(0);mapped();a=prepare();assert(Exclude(9,100,2));raster(a);
 put(Stack317Address+8,uint32_t(0x881));SafetyHookContext badCopy{0,Stack317Address,0,0,0};Copied317(badCopy);draw();assert(device317.outputCars==1);
 PlayerShadowAllocation::state.committed=false;Selected317();assert(!prepare());draw();assert(device317.outputCars==1);
 // Unknown, moved projection and changed atlas resource refuse stale output.
 put(vehicle_map317::DeferredRowsRva+0x110+0xE0,19.f);draw();assert(!device317.outputCars);
 reset();copybank(0);mapped();a=prepare();assert(Exclude(9,100,2));raster(a);put(vehicle_map317::AtlasTextureRva,uint32_t(0xb1000));draw();assert(!device317.outputCars);
 // Two map slots at shared coordinates have independent actual tile masks.
 reset();auto secondPacket=packet317;secondPacket.mCastShadows=10;put(Source317Address+sizeof(packet317),secondPacket);put(fusionfix::shadows::ce::allocation::LightCountRva,uint32_t(2));
 packet317=secondPacket;buildrow(2);packet317.mCastShadows=9;packet();buildrow(1);realCommit320();Selected317();copybank(0);mapped();
 a=PreparePass317(9,1);b=PreparePass317(10,2);assert(a&&b);OwnHeadlightCaster::context.boxPlanGeneration317=a;assert(Exclude(9,100,2));raster(a);
 SafetyHookContext secondDraw{};secondDraw.edi=Source317Address+sizeof(packet317)+0x28;Lookup(secondDraw);assert(!device317.outputCars);
 OwnHeadlightCaster::context.boxPlanGeneration317=b;assert(!Exclude(9,100,2));assert(Exclude(10,101,2));raster(b);Lookup(secondDraw);assert(device317.outputCars==1&&device317.constants[0]==3);draw();assert(device317.outputCars==1&&device317.constants[0]==0);
 // A record pinned by a consumer survives replacing its tile, then recycles.
 auto old=tileHandles317[1].load();auto* pinned=PinTile317(old);assert(pinned);a=PreparePass317(9,1);OwnHeadlightCaster::context.boxPlanGeneration317=a;assert(Exclude(9,101,2));raster(a);
 assert((pinned->status.load()&7u)==5u);UnpinTile317(*pinned);assert(pinned->status==0);
 // Exact command object generation/bytes and invocation stack prevent reuse
 // and nested/wrong-object completion from borrowing a pending render.
 reset();copybank(0);mapped();a=prepare();assert(Exclude(9,100,2));object=produce(a);std::array<uint32_t,4> words{};Copy(object,words);words[1]^=1;put(object,words);enter(object);commit();draw();assert(!device317.outputCars);
 reset();copybank(0);mapped();a=prepare();assert(Exclude(9,100,2));auto objectA=produce(a);b=prepare();assert(Exclude(9,101,2));auto objectB=produce(b);enter(objectA,0x90000);enter(objectB,0x91000);commit(1,0x91000);draw();assert(device317.outputCars==1&&device317.constants[0]==3);commit(1,0x90000);draw();assert(device317.outputCars==1&&device317.constants[0]==0);
 // Post-validation authority check catches a resource invalidation while a
 // pinned old record still protects its bytes.
 reset();copybank(0);mapped();a=prepare();assert(Exclude(9,100,2));raster(a);
 validationInterleave317=+[]{SafetyHookContext r{};ResourceChanged317(r);};draw();assert(!device317.outputCars);
 reset();copybank(0);mapped();a=prepare();assert(Exclude(9,100,2));raster(a);
 validationInterleave317=+[]{put(vehicle_map317::DeferredRowsRva+0x110+0xE0,19.f);};draw();assert(!device317.outputCars);
 // Native resource lifetime changes invalidate even same-address objects;
 // an in-flight old preparation cannot exclude into the new lifetime.
 reset();copybank(0);mapped();a=prepare();assert(Exclude(9,100,2));raster(a);b=prepare();
 SafetyHookContext lifetime{};ResourceChanged317(lifetime);assert(!Exclude(9,101,2));draw();assert(!device317.outputCars);FinishPass317(b);
 a=prepare();assert(a);assert(Exclude(9,100,2));raster(a);draw();assert(device317.outputCars==1);
 // A constructor with an unrelated vtable cannot bind a pending exclusion.
 reset();copybank(0);mapped();a=prepare();assert(Exclude(9,100,2));auto* pending=CommandFor317(a);assert(pending);
 put(0x80000,std::array<uint32_t,4>{0x1234,0,uint32_t(game+vehicle_map317::CompletionThunkRva),9});
 OwnHeadlightCaster::context.boxPlanGeneration317=a;SafetyHookContext foreign{};foreign.eax=0x80000;CommandProduced317(foreign);assert(pending->status==1);FinishPass317(a);assert(pending->status==0);
 // Even a no-plan native constructor lifetime retires a pending witness at
 // the reused address, including an identical wrapped short header cookie.
 reset();copybank(0);mapped();a=prepare();assert(Exclude(9,100,2));object=produce(a);auto* obsolete=CommandFor317(a);assert(obsolete&&obsolete->status==2);
 OwnHeadlightCaster::context.boxPlanGeneration317=a;SafetyHookContext untracked{};untracked.eax=uint32_t(object);UntrackedCommandProduced317(untracked);assert(obsolete->status==0);
 enter(object);commit();draw();assert(!device317.outputCars);
 // Every invocation owns a distinct pre-reserved command record. Capacity is
 // matched to that global bound, so all 64 queued exclusions can complete.
 reset();copybank(0);mapped();std::array<uintptr_t,64> queued{};
 for(unsigned i=0;i<queued.size();++i){a=prepare();assert(a);assert(Exclude(9,100,2));queued[i]=produce(a);}
 assert(!prepare());for(unsigned i=0;i<queued.size();++i)enter(queued[i],0x90000+i*0x100);
 unsigned invoking=0;for(const auto& r:commands317)invoking+=r.status.load()==3;assert(invoking==queued.size());
 for(unsigned i=0;i<queued.size();++i)commit(1,0x90000+i*0x100);draw();assert(device317.outputCars==1);
 std::puts("vehicle-handoff317 actual native command/atlas-content generation callbacks: PASS");return 0;
}
