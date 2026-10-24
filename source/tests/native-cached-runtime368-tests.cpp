#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <array>
#include <atomic>
#include <bit>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <map>
#include <vector>
#include "core/NativeCachedIndoor368.hpp"
#include "core/NativeCacheBody368.hpp"
#include "core/ShadowFloatingPointState.hpp"

static unsigned checks;
#define CHECK(value) do {++checks;if(!(value)){std::fprintf(stderr,"line %d: %s\n",__LINE__,#value);std::abort();}}while(false)
namespace fixture368 {
constexpr uint32_t frameAt=0x10000,indexAt=0x10010,infos=0x10100,pedGlobal=0x10200,interiorGlobal=0x10210;
constexpr uint32_t info=0x20000,pedRoot=0x30000,interiorRoot=0x30100,ped=0x40000;
constexpr uint32_t interior=0x90000,pedFlags=0xa0000,interiorFlags=0xa1000;
std::map<uint64_t,std::vector<uint8_t>> memory;
struct Region {uintptr_t at{};void* bytes{};size_t size{};};std::vector<Region> regions;
std::function<void(uintptr_t,size_t)> beforeRead;
std::function<void()> onCar;
std::function<void(native_cached368::Packet&)> afterOriginal;
uint32_t nativeFrame=1000,owner{},descriptor=0x220100,modelInfo=0x210000,ownerFlags=0xc004085d;
uint32_t interiorHandle=12550;int8_t sourceRoom=4;
traffic_signal::Identity identity{};std::array<uint8_t,108> descriptorBytes{};
std::array<uint8_t,68> ownerPose{};std::array<float,16> pose{};
native_cached368::Cache cache{};
unsigned readCalls{},ownerCalls{},cacheCalls{},carCalls{},producerCalls{},originalCalls{};
bool ownerFails{},poseFails{},roomFails{},cacheFails{},promote=true,tailPrivate{},publishedPrivate{},projectionPrivate{};
bool copyFails{};uintptr_t failAt{};uint32_t inCar{};
void Bytes(uint64_t at,size_t n){memory[at]=std::vector<uint8_t>(n);}
template<class T>void Put(uint64_t at,const T& value){for(auto& [base,b]:memory)if(at>=base&&at+sizeof(T)<=base+b.size()){
 std::memcpy(b.data()+size_t(at-base),&value,sizeof(value));return;}CHECK(false);}
bool Read(uintptr_t at,void* out,size_t n) noexcept {
 ++readCalls;if(beforeRead)beforeRead(at,n);
 SetLastError(901);_mm_setcsr(_mm_getcsr()|0x2000u);
 __asm fninit
 if(copyFails&&(!failAt||failAt==at))return false;
 for(const auto& r:regions)if(at>=r.at&&uint64_t(at)+n<=uint64_t(r.at)+r.size){
  std::memcpy(out,static_cast<uint8_t*>(r.bytes)+(at-r.at),n);return true;}
 for(const auto& [base,b]:memory)if(at>=base&&uint64_t(at)+n<=base+b.size()){
  std::memcpy(out,b.data()+size_t(at-base),n);return true;}
 return false;
}
uint32_t Car() noexcept {++carCalls;if(onCar)onCar();return inCar;}
void OriginalFp()noexcept {const uint16_t control=0x077f;__asm fldcw control
 _mm_setcsr(0x3f80);}
void Memory(){
 memory.clear();regions.clear();Bytes(0x10000,0x300);Bytes(info,0x59c);Bytes(pedRoot,24);Bytes(interiorRoot,24);
 Bytes(ped,0xbc);Bytes(interior,0x50);Bytes(pedFlags,120);Bytes(interiorFlags,1000);
 Put(frameAt,nativeFrame);Put(indexAt,uint32_t(0));Put(infos,info);Put(uint64_t(info)+0x598,ped);
 Put(pedGlobal,pedRoot);Put(interiorGlobal,interiorRoot);
 Put(pedRoot,player_interior345::Header{ped,pedFlags,120,0xef0,4,30});
 // A genuine packed handle from slot49/generation6; no guessed room ID.
 Put(interiorRoot,player_interior345::Header{interior-49u*0x160u,interiorFlags,1000,0x160,31,42});
 Put(pedFlags,uint8_t(2));Put(interiorFlags+49,uint8_t(6));Put(ped+0x28,uint32_t(3<<6));
 Put(ped+0x2e,uint16_t(7));Put(interior+0x2e,uint16_t(4369));
 Put(ped+0xb0,player_interior345::Room{interior,ped,10});
}
}
uint32_t game=0x400000;
std::atomic<bool> addonActive{true};
struct SafetyHookContext {uintptr_t esp{};uint32_t edi{};};
namespace ModelEffectObserver {
using Invocation=model_effect_observer::Invocation;
struct LastErrorScope {DWORD value=GetLastError();~LastErrorScope(){SetLastError(value);}};
struct Sample {uint32_t thread{},flags{};};
struct Local {model_light_submission20::State state;std::array<Sample,model_effect_observer::MaxDepth> samples{};};
thread_local Local local;std::atomic<bool> enabled{true};
uint32_t Frame() noexcept{return fixture368::nativeFrame;}
using PointCallback=void(*)(SafetyHookContext&,uint32_t,std::array<uint32_t,18>&,const Invocation&,Sample&) noexcept;
PointCallback nativeWorld347=nullptr;
}
namespace traffic_signal::fresh_page {struct Operation44 {explicit Operation44(unsigned)noexcept{}};}
namespace immediate_region33 {struct Scope {Scope()noexcept{}~Scope()noexcept{}};}
namespace Liberty20 {
bool Copy(uintptr_t at,void* out,size_t n)noexcept{return fixture368::Read(at,out,n);}
uint8_t keyStorage[1];struct Keys {bool Contains(uint32_t,uint32_t)const noexcept{return fixture368::publishedPrivate;}}publishedKeys127;
}
namespace rage {struct CLightSource {uint32_t first[24];uint32_t mCastShadows;uint32_t last[7];};static_assert(sizeof(CLightSource)==128);}
namespace PlayerShadowAllocation {
bool enabled=true;std::atomic<bool> unsupportedThread{false};std::atomic<uint32_t> ownerThread{};
rage::CLightSource* current{};uint32_t count{};
bool Enabled()noexcept{return enabled;}
rage::CLightSource* CurrentLights()noexcept{return current;}
uint32_t CurrentCount()noexcept{return count;}
}
namespace CShadows {uint32_t* pFrameCounter=&fixture368::nativeFrame;}
namespace CPlayer {uint32_t(*findPlayerCar)()noexcept=fixture368::Car;}
namespace TailLight20 {bool Contains(uint32_t)noexcept{return fixture368::tailPrivate;}}
namespace NativeProjection66 {
std::atomic<bool> active{true};bool OwnKey(uint32_t)noexcept{return fixture368::projectionPrivate;}
#include "native-pass368-extracted.inc"
}
namespace TrafficSignal {
struct Match {traffic_signal::Identity identity{};uint32_t modelInfo{},kind{};std::array<uint8_t,68> ownerPose109{};};
bool MatchOwnerWithDescriptor48(uint32_t owner,Match& match,uint32_t descriptor,void* bytes,size_t size,bool& copied)noexcept{
 ++fixture368::ownerCalls;copied=false;
 if(fixture368::ownerFails||owner!=fixture368::owner||descriptor!=fixture368::descriptor||size!=108)return false;
 match.identity=fixture368::identity;match.modelInfo=fixture368::modelInfo;match.kind=1;match.ownerPose109=fixture368::ownerPose;
 std::memcpy(bytes,fixture368::descriptorBytes.data(),size);copied=true;return true;
}
}
namespace FixtureShadow244 {bool Pose(uint32_t owner,std::array<float,16>& out)noexcept{
 if(fixture368::poseFails||owner!=fixture368::owner)return false;out=fixture368::pose;return true;}}
namespace InteriorProducer347 {
struct SourceRoom {int8_t room{};uint32_t interior{},flags{};};
struct CacheRows {native_cached368::Cache rows{};};
bool ReadRoom(uint32_t owner,SourceRoom& out)noexcept{
 if(fixture368::roomFails||owner!=fixture368::owner)return false;
 out={fixture368::sourceRoom,fixture368::interiorHandle,fixture368::ownerFlags};return true;
}
bool ReadCache(CacheRows& out,uint32_t key)noexcept{
 ++fixture368::cacheCalls;if(fixture368::cacheFails)return false;out.rows=fixture368::cache;
 return native_cached368::UniqueCache(out.rows,key)>=0;
}
void Point(SafetyHookContext&,uint32_t,std::array<uint32_t,18>& words,const ModelEffectObserver::Invocation&,ModelEffectObserver::Sample& sample)noexcept{
 ++fixture368::producerCalls;if(fixture368::promote){words[2]|=4;sample.flags=words[2];}
}
}
#define PLAYER_INTERIOR345_CALLBACK_TEST
#include "PlayerInterior345Runtime.inc"
#define NATIVE_CACHED368_RUNTIME_TEST
#include "NativeCachedIndoor368Runtime.inc"

namespace fixture368 {
struct Submission {
 std::array<uint32_t,18> words{};native_cached368::Packet ctor{};
 std::array<rage::CLightSource,3> bank{};SafetyHookContext regs{};
 native_projection66::ConstructorContext context{};uint32_t site{},returnValue=0xdead3344;
 explicit Submission(uint32_t selected=model_effect_observer::WrapperPoint,uint32_t flags=2):site(selected){
  NativeCachedIndoor368::Disable();nativeFrame+=100;Memory();
  beforeRead={};onCar={};afterOriginal={};readCalls=ownerCalls=cacheCalls=carCalls=producerCalls=originalCalls=0;
  ownerFails=poseFails=roomFails=cacheFails=tailPrivate=publishedPrivate=projectionPrivate=copyFails=false;
  failAt=0;inCar=0;promote=true;ownerFlags=0xc004085d;interiorHandle=12550;sourceRoom=4;
  owner=0x25000000+nativeFrame*128u;identity={0x120000,0x25000000,0x130000,owner,26,26,4256};
  descriptorBytes={};const uint32_t authored=0x4000;std::memcpy(descriptorBytes.data()+0x4c,&authored,4);
  ownerPose={};pose={};pose[0]=pose[5]=pose[10]=pose[15]=1.f;
  cache={};cache[3]={0,owner+9};
  addonActive=true;ModelEffectObserver::enabled=true;NativeProjection66::active=true;
  PlayerShadowAllocation::enabled=true;PlayerShadowAllocation::unsupportedThread=false;
  PlayerShadowAllocation::ownerThread=GetCurrentThreadId();
  PlayerInterior345::requested=PlayerInterior345::prepared=true;PlayerInterior345::lock.clear();
  PlayerInterior345::valid=PlayerInterior345::seenFrame=false;PlayerInterior345::cached={};
  PlayerInterior345::inputs={frameAt,indexAt,infos,pedGlobal,interiorGlobal};
  NativeCachedIndoor368::requested=NativeCachedIndoor368::prepared=true;
  NativeCachedIndoor368::privateBegin=0x50000000;NativeCachedIndoor368::privateEnd=0x51000000;
  ModelEffectObserver::nativeWorld347=InteriorProducer347::Point;NativeCachedIndoor368::Enable();
  ModelEffectObserver::local={};Enter(false);
  const auto abi=model_light_submission20::Layout(site);words[0]=0x220000;words[1]=abi.type;words[2]=flags;
  words[5]=0x800700;words[6]=0x800720;words[7]=std::bit_cast<uint32_t>(18.f);words[10]=std::bit_cast<uint32_t>(3.8f);
  words[abi.words-3]=interiorHandle;words[abi.words-2]=4;words[abi.words-1]=owner+9;
  regs.esp=reinterpret_cast<uintptr_t>(words.data());regs.edi=descriptor;
  const auto* inv=ModelEffectObserver::local.state.Current();CHECK(inv);
  CHECK(ModelEffectObserver::local.state.Submission({nativeFrame,inv->preStack,model_effect_observer::DispatchReturn,
   inv->effect,descriptor,site,abi.type,flags,words[abi.words-1]}));
  ModelEffectObserver::local.samples[0].thread=GetCurrentThreadId();
  regions.push_back({regs.esp,words.data(),sizeof(words)});
  context.caller=game+0x6bd194;context.returnSlot=model_native_association77::ReturnSlot(regs.esp,abi.words==16);
  context.destination=context.returnSlot+0xa8;context.position=words[5];context.color=words[6];context.type=abi.type;
  context.key=owner+9;context.interior=interiorHandle;context.room=4;
  regions.push_back({context.destination,ctor.data(),sizeof(ctor)});
  regions.push_back({reinterpret_cast<uintptr_t>(bank.data()),bank.data(),sizeof(bank)});
  PlayerShadowAllocation::current=bank.data();PlayerShadowAllocation::count=uint32_t(bank.size());
 }
 void Enter(bool nested){
  auto& state=ModelEffectObserver::local.state;const auto depth=state.Depth();
  model_effect_observer::Invocation inv{nativeFrame,100+uint32_t(depth),0x800600-uint32_t(depth)*0x100,
   owner,0x220000,0,0x220200,9,modelInfo,owner+9,true,false,false,false};
  CHECK(state.Enter(inv));CHECK(state.Resolve({nativeFrame,inv.preStack,model_effect_observer::DispatchReturn,
   inv.effect,inv.matrix,owner,inv.effect,descriptor,inv.proposedKey}));
  if(nested){const auto abi=model_light_submission20::Layout(site);
   CHECK(state.Submission({nativeFrame,inv.preStack,model_effect_observer::DispatchReturn,inv.effect,descriptor,site,abi.type,6,owner+9}));
   ModelEffectObserver::local.samples[depth].thread=GetCurrentThreadId();}
 }
 void Point(){const auto depth=ModelEffectObserver::local.state.Depth();const auto* inv=ModelEffectObserver::local.state.Current();CHECK(inv);
  ModelEffectObserver::nativeWorld347(regs,site,words,*inv,ModelEffectObserver::local.samples[depth-1]);
 }
 uint32_t Complete(){
  const auto abi=model_light_submission20::Layout(site);context.flags=(words[2]&(abi.words==16?~8u:UINT32_MAX))|0x60;
  // Native6BCFB3 writes the direct store's classified flags to[EBP+10].
  // This is the original Point array only for direct18. Wrapper16's nested
  // direct store has separate storage, leaving its original16 words intact.
  if(abi.words==18)words[2]=context.flags;
  const auto result=NativeProjection66::PassNative368(context,[&]()noexcept{
   ++originalCalls;ctor={};ctor[16]=std::bit_cast<uint32_t>(18.f);ctor[17]=abi.type;ctor[18]=context.flags;
   ctor[21]=std::bit_cast<uint32_t>(3.8f);ctor[24]=owner+9;ctor[25]=UINT32_MAX;ctor[26]=interiorHandle;ctor[27]=4;
   if(afterOriginal)afterOriginal(ctor);
   OriginalFp();SetLastError(345);return returnValue;
  });
  uint16_t restored{};__asm fnstcw restored
  CHECK(result==returnValue);CHECK(GetLastError()==345);CHECK(_mm_getcsr()==0x3f80);CHECK(restored==0x077f);
  std::memcpy(&bank[1],ctor.data(),sizeof(ctor));bank[1].last[0]=3;return result;
 }
 bool Source(){return NativeCachedIndoor368::Source(bank[1],1,bank.data(),uint32_t(bank.size()),nativeFrame);}
 void Ready(){Point();CHECK(producerCalls==1);CHECK((words[2]&6u)==6u);Complete();CHECK(originalCalls==1);CHECK(Source());}
};
}
static void FourAbis(){using namespace fixture368;
 for(const auto site:{model_effect_observer::WrapperPoint,model_effect_observer::DirectPoint,
  model_light_submission20::WrapperSpot,model_light_submission20::DirectSpot}){
  Submission s(site,0xa);s.Ready();CHECK(producerCalls==1);CHECK(carCalls==2);
  const auto abi=model_light_submission20::Layout(site);
  const auto& captured=NativeCachedIndoor368::pending[0].binding;
  // This is the actual368 failure: direct native6BCFB3 already changed the
  // original argument word2, so its old whole-array equality would refuse.
  CHECK((s.words==captured.words)==(abi.words==16));
  CHECK(native_cached368::CompletedStack369(captured,s.words,s.context));
  CHECK(NativeCachedIndoor368::lastBindingReason369.load()==uint32_t(native_cached368::BindingReason369::Accepted));
  CHECK(NativeCachedIndoor368::lastCompletionReason369.load()==13+uint32_t(native_cached368::PublishResult::Changed));
  const auto before=ownerCalls;carCalls=0;CHECK(s.Source());CHECK(s.Source());CHECK(carCalls==4&&ownerCalls==before+4);
  const auto key=owner+9;native_cached368::Record r{};uint64_t token{};
  CHECK(NativeCachedIndoor368::records.SelectCopy(3,key,r,token));CHECK(r.packet[18]==s.context.flags&&r.packet[25]==UINT32_MAX);
  const auto saved=token;NativeCachedIndoor368::Completed(s.context);
  CHECK(NativeCachedIndoor368::records.SelectCopy(3,key,r,token));CHECK(token==saved&&originalCalls==1);
 }
 // The actual gunshop native flags already request static AND dynamic shadows;
 // it must capture345 even though347's static-only repair has no work to do.
 {Submission s(model_effect_observer::WrapperPoint,0x7);promote=false;
  const auto captures=PlayerInterior345::captures.load();s.Ready();CHECK(PlayerInterior345::captures.load()==captures+1);}
}
static void MutationFailures(){using namespace fixture368;
 for(unsigned mutation=0;mutation<15;++mutation){Submission s;s.Ready();
  if(mutation==0)identity.reference++;
  if(mutation==1)descriptorBytes[7]^=1;
  if(mutation==2)pose[12]+=1.f;
  if(mutation==3)sourceRoom=5;
  if(mutation==4)cache[4][1]=owner+9;
  if(mutation==5)cache[3][1]++;
  if(mutation==6)s.bank[0].mCastShadows=owner+9;
  if(mutation==7)s.bank[1].first[3]^=1;
  if(mutation==8)Put(ped+0xb0,player_interior345::Room{0,ped,-1});
  if(mutation==9)Put(interiorFlags+49,uint8_t(7));
  if(mutation==10)tailPrivate=true;
  if(mutation==11)publishedPrivate=true;
  if(mutation==12)projectionPrivate=true;
  if(mutation==13)inCar=1;
  if(mutation==14){copyFails=true;failAt=reinterpret_cast<uintptr_t>(s.bank.data());}
  const auto before=ownerCalls;CHECK(!s.Source());if(mutation==14)CHECK(ownerCalls==before);
 }
 // Every completed constructor packet lane except the one audited cache
 // assignment must remain exact, including W lanes and volatile volume data.
 for(unsigned word=0;word<30;++word){if(word==25)continue;Submission s;s.Ready();
  reinterpret_cast<uint32_t*>(&s.bank[1])[word]^=1;CHECK(!s.Source());}
}
static void RacesAndLifecycle(){using namespace fixture368;
 {Submission s;s.Ready();carCalls=0;onCar=[&]{if(carCalls==2)s.bank[0].mCastShadows=owner+9;};CHECK(!s.Source());CHECK(carCalls==2);}
 {Submission s;s.Ready();carCalls=0;onCar=[&]{if(carCalls==2)cache[3][0]++;};CHECK(!s.Source());}
 {Submission s;s.Ready();carCalls=0;onCar=[&]{if(carCalls==2)Put(ped+0xb0,player_interior345::Room{interior,ped,11});};CHECK(!s.Source());}
 {Submission s;s.Ready();carCalls=0;onCar=[&]{if(carCalls==2){++nativeFrame;Put(frameAt,nativeFrame);}};CHECK(!s.Source());}
 {Submission s;s.Ready();carCalls=0;onCar=[&]{if(carCalls==2)PlayerShadowAllocation::count=2;};CHECK(!s.Source());}
 {Submission s;s.Ready();carCalls=0;onCar=[&]{if(carCalls==2)publishedPrivate=true;};CHECK(!s.Source());}
 {Submission s;s.Ready();CHECK(!NativeCachedIndoor368::Source(s.bank[0],1,s.bank.data(),3,nativeFrame));
  CHECK(!NativeCachedIndoor368::Source(s.bank[1],1,s.bank.data(),0,nativeFrame));
  CHECK(!NativeCachedIndoor368::Source(s.bank[1],1,s.bank.data(),641,nativeFrame));}
 {Submission s;s.Point();const auto depth=ModelEffectObserver::local.state.Depth();
  CHECK(NativeCachedIndoor368::pending[depth-1].binding.armed);identity.reference++;s.Complete();CHECK(!s.Source());
  CHECK(NativeCachedIndoor368::pending[depth-1].binding.consumed);}
 {Submission s;s.Point();s.Enter(true);s.Complete();CHECK(!s.Source());
  model_effect_observer::Invocation left{};auto* inner=ModelEffectObserver::local.state.Current();CHECK(inner);
  CHECK(ModelEffectObserver::local.state.Leave(inner->preStack,nativeFrame,left)==model_effect_observer::LeaveResult::Valid);
  s.Complete();CHECK(s.Source());}
 {Submission s;s.Point();auto* current=ModelEffectObserver::local.state.Current();CHECK(current);current->nonce++;
  s.Complete();CHECK(!s.Source());}
 {Submission s;s.Point();auto* current=ModelEffectObserver::local.state.Current();CHECK(current);
  model_effect_observer::Invocation left{};
  CHECK(ModelEffectObserver::local.state.Leave(current->preStack,nativeFrame,left)==model_effect_observer::LeaveResult::Valid);
  s.Complete();CHECK(!s.Source());}
 {Submission s;s.Point();s.Enter(true);s.Point();s.Complete();CHECK(s.Source());
  auto* current=ModelEffectObserver::local.state.Current();CHECK(current);model_effect_observer::Invocation left{};
  CHECK(ModelEffectObserver::local.state.Leave(current->preStack,nativeFrame,left)==model_effect_observer::LeaveResult::Valid);
  s.Complete();CHECK(s.Source());}
 {Submission s;s.Point();auto wrong=s.context;wrong.caller=game+0x6bd23b;NativeCachedIndoor368::Completed(wrong);
  CHECK(NativeCachedIndoor368::pending[0].binding.armed);s.Complete();CHECK(s.Source());}
 {Submission s;promote=false;s.Point();CHECK(producerCalls==1);CHECK(!NativeCachedIndoor368::pending[0].binding.armed);s.Complete();CHECK(!s.Source());}
 {Submission s;s.Point();copyFails=true;failAt=s.context.destination;s.Complete();CHECK(!s.Source());}
 {Submission s;s.Point();afterOriginal=[](native_cached368::Packet& packet){packet[25]=3;};s.Complete();CHECK(!s.Source());}
 for(const uint32_t result:{0u,1u,0xffffffffu}){Submission s;s.Point();s.returnValue=result;s.Complete();CHECK(s.Source());CHECK(originalCalls==1);}
 {Submission s;s.Ready();NativeCachedIndoor368::Disable();CHECK(!NativeCachedIndoor368::Enabled());
  CHECK(!NativeProjection66::nativeObserved368.load());CHECK(ModelEffectObserver::nativeWorld347==InteriorProducer347::Point);
  CHECK(!s.Source());NativeCachedIndoor368::Enable();CHECK(s.Source());}
 {Submission s;NativeCachedIndoor368::Disable();NativeCachedIndoor368::requested=false;NativeCachedIndoor368::Enable();
  CHECK(!NativeCachedIndoor368::Enabled());CHECK(ModelEffectObserver::nativeWorld347==InteriorProducer347::Point);}
 {Submission s;NativeCachedIndoor368::Disable();NativeProjection66::active=false;NativeCachedIndoor368::Enable();
  CHECK(!NativeCachedIndoor368::Enabled());CHECK(!NativeProjection66::nativeObserved368.load());}
 {Submission s;NativeCachedIndoor368::Disable();ModelEffectObserver::enabled=false;NativeCachedIndoor368::Enable();
  CHECK(!NativeCachedIndoor368::Enabled());CHECK(!NativeProjection66::nativeObserved368.load());}
 {Submission s;NativeCachedIndoor368::Disable();
  const auto foreign=+[](SafetyHookContext&,uint32_t,std::array<uint32_t,18>&,const ModelEffectObserver::Invocation&,ModelEffectObserver::Sample&)noexcept{};
  ModelEffectObserver::nativeWorld347=foreign;NativeCachedIndoor368::Enable();
  CHECK(!NativeCachedIndoor368::Enabled());CHECK(ModelEffectObserver::nativeWorld347==foreign);}
}
static void CompletedStackFailures(){using namespace fixture368;
 for(const auto site:{model_effect_observer::WrapperPoint,model_effect_observer::DirectPoint,
  model_light_submission20::WrapperSpot,model_light_submission20::DirectSpot}){
  const auto abi=model_light_submission20::Layout(site);
  for(unsigned word=0;word<abi.words;++word){Submission s(site);s.Point();
   afterOriginal=[&](native_cached368::Packet&){s.words[word]^=1;};s.Complete();
   CHECK(NativeCachedIndoor368::lastBindingReason369.load()==uint32_t(native_cached368::BindingReason369::Accepted));
   CHECK(NativeCachedIndoor368::lastCompletionReason369.load()==10);CHECK(!s.Source());}
  // Bits outside the classifier's60 cannot be tolerated in the original
  // direct array; wrappers may not change even their classification bits.
  for(unsigned bit=0;bit<32;++bit){Submission s(site);s.Point();
   afterOriginal=[&](native_cached368::Packet&){s.words[2]^=1u<<bit;};s.Complete();
   CHECK(NativeCachedIndoor368::lastCompletionReason369.load()==10);CHECK(!s.Source());}
 }
}
int main(){FourAbis();MutationFailures();RacesAndLifecycle();CompletedStackFailures();
 std::printf("native-cached-runtime368: %u checks passed\n",checks);}
