#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <cmath>
#include <span>
#include <vector>
#include <string>
#include <fstream>
#include <set>
#include <Zydis.h>
#include "core/VehicleBoxFallback216.hpp"
#include "core/ShadowFloatingPointState.hpp"
#include "standalone-pe.hpp"
unsigned checks;
#define CHECK(x) do{++checks;if(!(x)){std::fprintf(stderr,"line %d: %s\n",__LINE__,#x);ExitProcess(31);}}while(false)
#include "TechniquePixelMapping372.hpp"
struct SafetyHookContext{uint32_t edi{};};
namespace ModelEffectObserver{struct LastErrorScope{DWORD error=GetLastError();~LastErrorScope(){SetLastError(error);}};}
namespace traffic_signal::fresh_page{struct Operation44{explicit Operation44(unsigned)noexcept{}};}
namespace immediate_region33{struct Scope{~Scope()noexcept{}};}
namespace fixture372 {
struct Write{unsigned at{},count{};std::vector<float> data;};
struct Device{std::array<float,4> car{},proxy{};std::vector<Write> writes;bool failClear{},failOn{},failPayload{};
 HRESULT SetPixelShaderConstantF(unsigned at,const float* p,unsigned n)noexcept{
  writes.push_back({at,n,{p,p+n*4}});
  const bool marker=at==150||at==180;
  if((marker&&!p[0]&&failClear)||(marker&&p[0]&&failOn)||(!marker&&failPayload))return E_FAIL;
  if(at==150)std::copy_n(p,4,car.begin());if(at==180)std::copy_n(p,4,proxy.begin());return S_OK;
 }}first,second;
Device* current=&first;bool output=true,mapped=false,snapshot=true,copy=true;
unsigned deviceReads{};bool clobberDeviceState=false;uint32_t frame=10;
}
using IDirect3DDevice9=fixture372::Device;
namespace rage{enum LightType{Point,Dir,Spot};struct V{float x{},y{},z{};};struct CLightSource{V mPosition{};float mRadius=30,mIntensity=1;int mCastShadows=123;uint32_t mFlags{};LightType mType=Point;int mInteriorIndex{},mRoomIndex{};};}
rage::CLightSource light372;
namespace CShadows{uint32_t* pFrameCounter=&fixture372::frame;}
namespace fusionfix::shadows{struct ShadowView{bool valid{};float view[4][4]{};};}
namespace PlayerShadowAllocation{bool enabled=true;bool Enabled()noexcept{return enabled;}void* SceneViewport()noexcept{return nullptr;}fusionfix::shadows::ShadowView ReadGameplayView()noexcept{return {};}}
std::atomic<bool> addonActive{true};bool bExtraNightShadows=true;
namespace proxy278{void DecodeCarAuxiliary(float x,std::array<float,2>& y)noexcept{y={x,x};}}
namespace VehicleBoxes216{
#include "car-state372.inc"
std::atomic<bool> active{true};std::atomic<bool> zeroLightGuard227{true};bool pairedProxy278=false;
thread_local std::array<float,2> proxyAuxiliary278{};thread_local uint32_t owner{};
vehicle_box216::Settings settings{};unsigned refused{},draws{};
struct{vehicle_box216::V focus{};std::array<vehicle_box216::Car,1> cars{};unsigned count=1;}current;
struct State{void Begin(uint32_t,uint32_t,unsigned)noexcept{}template<class...T>vehicle_box216::Output Select(T&&...)noexcept{
 vehicle_box216::Output out{};out.count=fixture372::output?1u:0u;out.constants.fill(3.f);return out;}}state;
IDirect3DDevice9* Device()noexcept{++fixture372::deviceReads;if(fixture372::clobberDeviceState){SetLastError(0xbad372);_mm_setcsr(_mm_getcsr()^0x2000u);}return fixture372::current;}
template<class T>bool Copy(uintptr_t p,T& out)noexcept{if(!fixture372::copy)return false;std::memcpy(&out,reinterpret_cast<void*>(p),sizeof(out));return true;}
bool CurrentSnapshot(uint32_t,uint32_t)noexcept{return fixture372::snapshot;}
bool Mapped(const rage::CLightSource&)noexcept{return fixture372::mapped;}
vehicle_box216::Output ConsumePlan317(const rage::CLightSource&,uint32_t,uint32_t)noexcept{return {};}
bool Validate(const vehicle_box216::Car&,uint32_t,uint32_t)noexcept{return true;}
#include "car-helpers372.inc"
#include "car-lookup372.inc"
}
namespace ConsumerShadow75{std::atomic<bool> active{true};}
namespace VehicleBoxes216{std::atomic<bool> handoverActive278{true};}
namespace ProxyShadows278{
bool markerPending{},requested=true,prepared=true,postPrepared372=true,postEnabled=false;
IDirect3DDevice9* pendingDevice{};std::atomic<bool> active{false};unsigned refused{},clears{},draws{};
struct Hook{unsigned attempts{};bool allowed=true;bool enable()noexcept{++attempts;return allowed;}}postDraw;
void Disable()noexcept{active=false;}
void Event(int,const char*,const char*)noexcept{}
#include "proxy-clear372.inc"
#ifdef MUTATE_SKIP_CAR372
#include "post-mutant372.inc"
#else
#include "post372.inc"
#endif
#include "enable-post372.inc"
}
// Extract the actual car startup activation too: a missing/failed shared post
// must not permit any native exclusion callback or fallback upload to activate.
struct CallbackSink372{unsigned assigns{};template<class T>CallbackSink372& operator=(T)noexcept{++assigns;return *this;}};
namespace OwnHeadlightCaster{CallbackSink372 boxExclude216,boxPrepare317,boxFinish317;}
namespace PlayerShadowAllocation{CallbackSink372 observeVehicleSelection317;}
namespace VehicleBoxes216{
 bool requested=true,prepared=true,mapPrepared317=true;
 using Hook=ProxyShadows278::Hook;
 Hook handover,mapCopy317,commandProducer317,untrackedCommandProducer317,atlasThunk317,atlasCommit317,atlasCreate317,tempCreate317,resourcesRelease317,resourceReset317;
 void Exclude()noexcept{}void PreparePass317()noexcept{}void FinishPass317()noexcept{}void Selected317()noexcept{}
 void Event(int,const char*,const char*)noexcept{}
 #include "car-enable372.inc"
}
namespace baseline_car371{using namespace VehicleBoxes216;
#include "tests/car-lookup371-reference.inc"
}
namespace baseline_post371{using namespace ProxyShadows278;
#include "tests/post371-reference.inc"
}
void Reset(){
 using namespace fixture372;first={};second={};current=&first;output=true;mapped=false;snapshot=copy=true;deviceReads=0;clobberDeviceState=false;
 VehicleBoxes216::markerPending372=false;VehicleBoxes216::markerDevice372=nullptr;
 VehicleBoxes216::active=true;VehicleBoxes216::owner=0;VehicleBoxes216::pairedProxy278=false;VehicleBoxes216::draws=VehicleBoxes216::refused=0;
 ProxyShadows278::markerPending=false;ProxyShadows278::pendingDevice=nullptr;ProxyShadows278::refused=ProxyShadows278::clears=0;
 ProxyShadows278::requested=ProxyShadows278::prepared=ProxyShadows278::postPrepared372=true;ProxyShadows278::postEnabled=false;
 ProxyShadows278::postDraw={};ProxyShadows278::active=false;ConsumerShadow75::active=true;VehicleBoxes216::handoverActive278=true;
 addonActive=true;bExtraNightShadows=true;PlayerShadowAllocation::enabled=true;light372={};
}
void ArmProxy(){const float marker[4]{278,-278,1,1};CHECK(SUCCEEDED(fixture372::first.SetPixelShaderConstantF(180,marker,1)));ProxyShadows278::markerPending=true;ProxyShadows278::pendingDevice=&fixture372::first;}
void Startup(){
 for(bool cars:{false,true})for(bool proxies:{false,true}){
  Reset();VehicleBoxes216::active=false;VehicleBoxes216::requested=cars;VehicleBoxes216::prepared=cars||proxies;VehicleBoxes216::mapPrepared317=true;VehicleBoxes216::handover={};VehicleBoxes216::mapCopy317={};VehicleBoxes216::handoverActive278=false;
  ProxyShadows278::requested=proxies;ProxyShadows278::prepared=proxies;ProxyShadows278::postPrepared372=cars||proxies;
  VehicleBoxes216::Enable();ProxyShadows278::Enable();
  CHECK(VehicleBoxes216::active==cars&&ProxyShadows278::active==proxies);
  CHECK(ProxyShadows278::postEnabled==(cars||proxies));
 }
 for(unsigned failure=0;failure<3;++failure){Reset();VehicleBoxes216::active=false;VehicleBoxes216::requested=VehicleBoxes216::prepared=true;VehicleBoxes216::mapPrepared317=true;VehicleBoxes216::handoverActive278=false;VehicleBoxes216::handover={};VehicleBoxes216::mapCopy317={};
  if(failure==0)ProxyShadows278::postPrepared372=false;if(failure==1)ProxyShadows278::postDraw.allowed=false;if(failure==2)ConsumerShadow75::active=false;
  const auto callback=OwnHeadlightCaster::boxExclude216.assigns;VehicleBoxes216::Enable();
  CHECK(!VehicleBoxes216::active&&!VehicleBoxes216::handoverActive278);
  CHECK(!VehicleBoxes216::handover.attempts&&!VehicleBoxes216::mapCopy317.attempts&&OwnHeadlightCaster::boxExclude216.assigns==callback);
 }
}
void Lifecycle(){
 SafetyHookContext r{uint32_t(reinterpret_cast<uintptr_t>(&light372))+0x28};
 for(bool cars:{false,true})for(bool proxies:{false,true}){
  Reset();VehicleBoxes216::active=cars;if(cars)VehicleBoxes216::Lookup(r);if(proxies)ArmProxy();
  CHECK((fixture372::first.car[0]!=0)==cars);CHECK((fixture372::first.proxy[0]!=0)==proxies);
  auto before=fixture372::first.writes.size();fixture372::deviceReads=0;SetLastError(0x372);
  const auto cwBefore=_control87(0,0);const auto mxBefore=_mm_getcsr();
  fixture372::clobberDeviceState=true;ProxyShadows278::AfterDraw(r);fixture372::clobberDeviceState=false;
  CHECK(!fixture372::first.car[0]&&!fixture372::first.proxy[0]);
  CHECK(!VehicleBoxes216::markerPending372&&!ProxyShadows278::markerPending);
  CHECK(fixture372::deviceReads==unsigned(cars||proxies));CHECK(GetLastError()==0x372);
  CHECK(_control87(0,0)==cwBefore&&_mm_getcsr()==mxBefore);
  CHECK(fixture372::first.writes.size()==before+unsigned(cars)+unsigned(proxies));
  // Next real native command may skip Lookup entirely; its pixel shader reads
  // C150 in lightVolumePoint, but now sees zero and cannot borrow boxes.
  CHECK(fixture372::first.car[0]!=216.f);before=fixture372::first.writes.size();
  ProxyShadows278::AfterDraw(r);CHECK(fixture372::first.writes.size()==before);
 }
 Reset();VehicleBoxes216::Lookup(r);CHECK(VehicleBoxes216::draws==1&&fixture372::first.car[0]==216.f);
 fixture372::current=&fixture372::second;ProxyShadows278::AfterDraw(r);
 CHECK(VehicleBoxes216::markerPending372&&fixture372::first.car[0]==216.f&&fixture372::second.writes.empty());
 fixture372::current=nullptr;ProxyShadows278::AfterDraw(r);CHECK(VehicleBoxes216::markerPending372);
 fixture372::current=&fixture372::first;fixture372::first.failClear=true;ProxyShadows278::AfterDraw(r);CHECK(VehicleBoxes216::markerPending372);
 fixture372::first.failClear=false;ProxyShadows278::AfterDraw(r);CHECK(!VehicleBoxes216::markerPending372&&!fixture372::first.car[0]);
 for(unsigned refusal=0;refusal<8;++refusal){Reset();
  if(refusal==0)VehicleBoxes216::active=false;if(refusal==1)fixture372::current=nullptr;
  if(refusal==2)fixture372::first.failClear=true;if(refusal==3)fixture372::copy=false;
  if(refusal==4)fixture372::snapshot=false;if(refusal==5)fixture372::output=false;
  if(refusal==6)fixture372::first.failPayload=true;if(refusal==7)fixture372::first.failOn=true;
  VehicleBoxes216::Lookup(r);CHECK(!VehicleBoxes216::markerPending372&&!VehicleBoxes216::draws);
 }
 Reset();fixture372::mapped=true;VehicleBoxes216::Lookup(r);CHECK(!fixture372::first.car[0]&&!VehicleBoxes216::markerPending372&&!VehicleBoxes216::draws);
 Reset();VehicleBoxes216::pairedProxy278=true;VehicleBoxes216::Lookup(r);CHECK(VehicleBoxes216::markerPending372&&fixture372::first.writes.size()==4);
 ProxyShadows278::AfterDraw(r);CHECK(!fixture372::first.car[0]);
 // The baseline's native Draw had no C150 cleanup at all; demonstrate the
 // prior leak without copying or weakening the new callback's assertions.
 Reset();baseline_car371::Lookup(r);CHECK(fixture372::first.car[0]==216.f);
 baseline_post371::AfterDraw(r);CHECK(fixture372::first.car[0]==216.f&&!ProxyShadows278::markerPending);
 Reset();VehicleBoxes216::Lookup(r);CHECK(VehicleBoxes216::markerPending372);
 // Disable after an in-flight upload still leaves exact owned cleanup usable.
 VehicleBoxes216::active=false;ProxyShadows278::Disable();ProxyShadows278::AfterDraw(r);CHECK(!fixture372::first.car[0]);
 for(unsigned failure=0;failure<4;++failure){Reset();
  if(failure==0)ProxyShadows278::postPrepared372=false;if(failure==1)ConsumerShadow75::active=false;
  if(failure==2)ProxyShadows278::postDraw.allowed=false;
  const bool ok=ProxyShadows278::EnablePostDraw372();CHECK(ok==(failure==3));CHECK(ProxyShadows278::postEnabled==ok);
 }
 Reset();ProxyShadows278::requested=false;CHECK(ProxyShadows278::EnablePostDraw372());CHECK(!ProxyShadows278::active); // car-only
 Reset();ProxyShadows278::Enable();CHECK(ProxyShadows278::active&&ProxyShadows278::postEnabled);
 Reset();ProxyShadows278::postDraw.allowed=false;ProxyShadows278::Enable();CHECK(!ProxyShadows278::active&&!ProxyShadows278::postEnabled);
}
bool AllPathsPost(const std::vector<uint8_t>& bytes){
 ZydisDecoder decoder;ZydisDecoderInit(&decoder,ZYDIS_MACHINE_MODE_LEGACY_32,ZYDIS_STACK_WIDTH_32);
 std::vector<uint32_t> todo{0x6c123c};std::set<uint32_t> seen;
 while(!todo.empty()){
  const auto at=todo.back();todo.pop_back();if(at==0x6c15d3)continue;
  if(at<0x6c123c||at>0x6c15d3)return false;if(!seen.insert(at).second)continue;
  ZydisDecodedInstruction instruction;ZydisDecodedOperand operands[ZYDIS_MAX_OPERAND_COUNT];
  if(!ZYAN_SUCCESS(ZydisDecoderDecodeFull(&decoder,bytes.data()+at,bytes.size()-at,&instruction,operands)))return false;
  if(instruction.meta.category==ZYDIS_CATEGORY_RET)return false;
  if(instruction.meta.category==ZYDIS_CATEGORY_UNCOND_BR||instruction.meta.category==ZYDIS_CATEGORY_COND_BR){
   if(operands[0].type!=ZYDIS_OPERAND_TYPE_IMMEDIATE||!operands[0].imm.is_relative)return false;
   const auto target=int64_t(at)+instruction.length+operands[0].imm.value.s;
   if(target<=at||target>0x6c15d3)return false;todo.push_back(uint32_t(target));
   if(instruction.meta.category==ZYDIS_CATEGORY_UNCOND_BR)continue;
  }
  todo.push_back(at+instruction.length);
 }
 return !seen.empty();
}
void NativeFlow(const char* path,const char* baseFxc,const char* pairedFxc){
 onyxoak::pe::Image image(onyxoak::pe::Read(path));auto& b=image.bytes;
 CHECK(b.size()>0x6c1625);CHECK(AllPathsPost(b));
 // Native no-shadow command skips our Lookup but remains on the draw path.
 const std::array<uint8_t,11> bypass{0x80,0x7d,0x0c,0x00,0xc6,0x44,0x24,0x0d,0x00,0x74,0x24};
 CHECK(std::equal(bypass.begin(),bypass.end(),b.begin()+0x6c1223));
 CHECK(b[0x6bd831]==0x25&&b[0x6bd832]==0&&b[0x6bd833]==0x20); // AND scene flag2000
 const std::array<uint8_t,12> boolean{0x83,0x79,0x30,0,0x0f,0x95,0xc0,0x0f,0xb6,0xc0,0x50,0x8d};
 CHECK(std::equal(boolean.begin(),boolean.end(),b.begin()+0x6bec60));
 const std::array<uint8_t,8> post{0x83,0xc4,0x18,0xe8,0x75,0x02,0x01,0};CHECK(std::equal(post.begin(),post.end(),b.begin()+0x6c15d3));
 // Execute the ACTUAL no-map TECHNIQUE-ENUM selector in isolated memory;
 // no game code/native is called. Internal relative branches stay unchanged.
 constexpr uint32_t begin=0x6c138c,end=0x6c13ef;std::vector<uint8_t> code{0x56,0x57,0x8b,0x7c,0x24,0x0c};
 code.insert(code.end(),b.begin()+begin,b.begin()+end);code.insert(code.end(),{0x8b,0xc6,0x5f,0x5e,0xc3});
 auto* executable=static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_EXECUTE_READWRITE));CHECK(executable);
 std::memcpy(executable,code.data(),code.size());FlushInstructionCache(GetCurrentProcess(),executable,code.size());
 using Select=int(__cdecl*)(uint32_t*);std::array<uint32_t,12> packet{};packet[8]=0x564;
 CHECK(reinterpret_cast<Select>(executable)(packet.data())==4); // BOTH20+40: native enum4, lightVolumePoint pass0 (patched fragment5)
 packet[8]=0x544;CHECK(reinterpret_cast<Select>(executable)(packet.data())==6);
 packet[8]=0x524;CHECK(reinterpret_cast<Select>(executable)(packet.data())==5);CHECK(VirtualFree(executable,0,MEM_RELEASE));
 technique_pixel372::Check(b,baseFxc,pairedFxc);
 // Mutants prove the all-exits assertion is not just a copied boundary check.
 auto bad=b;bad[0x6c1252]=0xc3;CHECK(!AllPathsPost(bad));
 bad=b;bad[0x6c1252]=0xe9;int32_t jump=0x6c161f-(0x6c1252+5);std::memcpy(bad.data()+0x6c1252+1,&jump,4);CHECK(!AllPathsPost(bad));
}
int main(int argc,char** argv){CHECK(argc==4);Lifecycle();Startup();NativeFlow(argv[1],argv[2],argv[3]);std::printf("PASS372 marker lifetime: %u checks, actual Lookup/shared post, no-Lookup native enum4/lightVolumePoint/fragment5 mapping, all source paths reach authenticated post, foreign/failure/startup and FP/LastError cases.\n",checks);}
