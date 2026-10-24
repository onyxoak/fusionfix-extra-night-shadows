#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "NativeGraphicsMenu117.hpp"
#include "MenuSnapshot117.hpp"
#include <atomic>
#include <barrier>
#include <cassert>
#include <filesystem>
#include <functional>
#include <iostream>
#include <thread>
#include <type_traits>

namespace preset117 {
State applied=*Defaults(Preset::High);bool backendLimited{},vehicleDepthUnavailable119{},backendReadFailed119{};
unsigned refreshed{};
void RefreshApplied119() noexcept {++refreshed;}
bool Save(const std::filesystem::path&,const State&) noexcept {return true;}
void MenuEvent233(const char*,const char*) noexcept {}
}
namespace native_ui117 {
using namespace native_graphics117;
struct SafetyHookContext {};
#define NATIVE117_EXTRACT_MEMORY
#include <native-graphics-runtime117-extracted.inc>
#undef NATIVE117_EXTRACT_MEMORY
std::atomic<bool> active{false};std::atomic<DWORD> frontendThread{0};
std::atomic<unsigned> controllerReads{},forwarded{},disabled{};
std::atomic<bool> constructing{false};
struct ObservedController {
 std::optional<Controller> value;
 explicit operator bool() const {
  ++controllerReads;
  // Avoid a fixture data race when testing the old unsafe read ordering:
  // touching this wrapper while construction is held is itself the failure.
  assert(!constructing.load(std::memory_order_acquire));return bool(value);
 }
 Controller* operator->(){return &*value;}
 Controller& operator*(){return *value;}
} controller;
std::filesystem::path ini;
uint32_t game{},screenScalar{},screenTables{},fillEntry{},appendEntry{};
uint64_t generationSerial{};
std::array<Receipt,2> receipts{};std::array<std::array<wchar_t,66>,ControlCount> values{};
std::array<Snapshot,2> snapshots{};
thread_local InputRouter input;bool publishing{},blocked{};thread_local unsigned processDepth{};
bool publicationLogged233{};
std::barrier<>* firstFillBarrier{};
thread_local bool firstRead{};
std::function<void()> writeInterleave;
struct Memory:RuntimeMemory {
 std::atomic<unsigned> reads{},writes{};
 bool Read(uint32_t at,void* out,size_t n) noexcept {
  ++reads;
  const auto ok=RuntimeMemory::Read(at,out,n);
  if(firstFillBarrier&&at==screenScalar&&!firstRead){firstRead=true;firstFillBarrier->arrive_and_wait();}
  return ok;
 }
 bool Write(uint32_t at,const void* value,size_t n) noexcept {++writes;if(writeInterleave)writeInterleave();return RuntimeMemory::Write(at,value,n);}
} memory;
std::function<void()> disableInterleave;
struct Hook {
 bool enabled=true;
 explicit operator bool()const{return enabled;}
 bool disable(){++disabled;if(disableInterleave)disableInterleave();enabled=false;return true;}
 template<class T,class... Args>T unsafe_ccall(Args...){
  ++forwarded;if constexpr(std::is_pointer_v<T>)return reinterpret_cast<T>(uintptr_t(0x12345678));else return T(0x7b);
 }
} scrollHook,selectHook,processHook,valueHook,labelHook,fillBoundary;
using Fill=int32_t(__cdecl*)(int32_t);using Append=uint32_t(__thiscall*)(void*,int32_t);
#define NATIVE117_EXTRACT_CALLBACKS
#include <native-graphics-runtime117-extracted.inc>
#undef NATIVE117_EXTRACT_CALLBACKS
uint32_t AppendOwned(uint32_t,int) noexcept {assert(false&&"single spacer replacement must not append");return 0;}
#define NATIVE117_EXTRACT_FILL315
#include <native-graphics-runtime117-extracted.inc>
#undef NATIVE117_EXTRACT_FILL315
#define NATIVE117_EXTRACT_REFUSE315
#include <native-graphics-runtime117-extracted.inc>
#undef NATIVE117_EXTRACT_REFUSE315
}
namespace fixture315 {
using namespace native_ui117;
uint8_t* allocation{};
void Rows(){
 if(!allocation)allocation=static_cast<uint8_t*>(VirtualAlloc(nullptr,0x4000,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));assert(allocation);
 std::memset(allocation,0,0x4000);screenTables=uint32_t(reinterpret_cast<uintptr_t>(allocation));screenScalar=screenTables+0x700;
 *reinterpret_cast<int32_t*>(uintptr_t(screenScalar))=49;
 for(unsigned slot=0;slot<2;++slot){
  const unsigned screen=slot?62:49;auto* descriptor=reinterpret_cast<Screen32*>(allocation+screen*sizeof(Screen32));
  std::memcpy(descriptor->header,"MH_GFX",6);descriptor->options={screenTables+0x1000+slot*0x1000,26,48};
  auto* rows=reinterpret_cast<Option*>(uintptr_t(descriptor->options.data));
  for(unsigned row=0;row<25;++row){rows[row].action=1;rows[row].label[0]='X';rows[row].preference=int16_t(row);}
  std::memset(rows[14].label,0,16);std::memcpy(rows[14].label,"Antialiasing",12);
  rows[15]={};rows[15].display=100;
  std::memset(rows[16].label,0,16);std::memcpy(rows[16].label,"Volumetric Fog",14);rows[25].action=46;
 }
}
void Reset(){
 active=false;frontendThread=0;Rows();controller.value.emplace(*preset117::Defaults(preset117::Preset::High));
 controllerReads=forwarded=disabled=0;constructing=false;receipts={};snapshots={};values={};
 publishing=blocked=publicationLogged233=false;generationSerial=0;processDepth=0;input=InputRouter{};
 memory.reads=memory.writes=0;firstFillBarrier=nullptr;firstRead=false;disableInterleave={};writeInterleave={};
 for(auto* hook:{&scrollHook,&selectHook,&processHook,&valueHook,&labelHook,&fillBoundary})hook->enabled=true;
 preset117::refreshed=0;
}
void WorkerPublication(){
 Reset();frontendThread=GetCurrentThreadId();
 std::barrier ready(2),finish(2);
 std::thread worker([&]{
  constructing=true;ready.arrive_and_wait();finish.arrive_and_wait();
  controller.value.emplace(*preset117::Defaults(preset117::Preset::Medium));constructing=false;
  active.store(true,std::memory_order_release);
 });
 ready.arrive_and_wait();
 const auto before=controllerReads.load();
 for(unsigned i=0;i<1000;++i)assert(Value(0,49,1,15)==reinterpret_cast<wchar_t*>(uintptr_t(0x12345678)));
 assert(controllerReads==before&&memory.reads==0&&forwarded==1000);
 finish.arrive_and_wait();worker.join();
 SafetyHookContext context{};
 unsigned recursiveFills{};
 writeInterleave=[&]{++recursiveFills;OnFill(context);};
 OnFill(context);writeInterleave={};assert(recursiveFills==1);
 assert(controller.value->Pending().preset==preset117::Preset::Medium&&receipts[0].active&&memory.writes==1);
 assert(Value(0,49,1,15)==values[size_t(Control::Preset)].data());
 const auto ownerReads=controllerReads.load();
 std::thread foreign([&]{
  uint8_t adjusted{};
  assert(Scroll(15,1,1,&adjusted)==0x7b);
  assert(Select(0,15,0)==0x7b);assert(Process(0)==0x7b);
  assert(Value(0,49,1,15)==reinterpret_cast<wchar_t*>(uintptr_t(0x12345678)));
  wchar_t destination[66]{};
  assert(Label("foreign",destination)==reinterpret_cast<const char*>(uintptr_t(0x12345678)));
  OnFill(context);
 });foreign.join();assert(controllerReads==ownerReads&&memory.writes==1);
 // Refuse release-clears admission before it disables any hook. Call the
 // actual Value and Fill at each disabled hook boundary: all must forward or
 // return without reading owner-only controller/rows.
 const auto priorReads=controllerReads.load(),priorWrites=memory.writes.load();
 disableInterleave=[&]{
  assert(!active.load(std::memory_order_acquire));
  uint8_t adjusted{};wchar_t destination[66]{};
  (void)Value(0,49,1,15);(void)Scroll(15,1,1,&adjusted);
  (void)Select(0,15,0);(void)Process(0);(void)Label("inactive",destination);OnFill(context);
  assert(controllerReads==priorReads&&memory.writes==priorWrites);
 };
 Refuse();assert(disabled==6&&!active&&controller.value.has_value());disableInterleave={};
}
void CompetingFirstFills(){
 for(unsigned repetition=0;repetition<64;++repetition){
  Reset();active.store(true,std::memory_order_release);
  std::barrier rendezvous(2),finished(2);firstFillBarrier=&rendezvous;
  std::array<DWORD,2> threads{};std::array<bool,2> handled{};
  auto run=[&](unsigned i){
   threads[i]=GetCurrentThreadId();SafetyHookContext context{};OnFill(context);
   finished.arrive_and_wait();
   handled[i]=Value(0,49,1,15)==values[size_t(Control::Preset)].data();
  };
  std::thread a(run,0),b(run,1);a.join();b.join();firstFillBarrier=nullptr;
  assert(frontendThread==threads[0]||frontendThread==threads[1]);
  assert(handled[0]!=handled[1]&&receipts[0].active&&generationSerial==1&&memory.writes==1);
  assert(controllerReads>=1&&forwarded==1);
  auto* descriptor=reinterpret_cast<Screen32*>(allocation+49*sizeof(Screen32));
  auto* rows=reinterpret_cast<Option*>(uintptr_t(descriptor->options.data));
  assert(Stamp(rows[15])==Control::Preset&&rows[14].preference==14&&rows[16].preference==16&&descriptor->options.count==26);
 }
}
}
int main(){
 _set_abort_behavior(0,_WRITE_ABORT_MSG|_CALL_REPORTFAULT);_set_error_mode(_OUT_TO_STDERR);
 fixture315::WorkerPublication();fixture315::CompetingFirstFills();
 assert(VirtualFree(fixture315::allocation,0,MEM_RELEASE));
 std::cout<<"PASS315 actual Value/Owned/OnFill/Refuse: inactive worker publication barrier, acquire-published controller, simultaneous first Fill CAS/sole row writer, foreign-thread forwarding and disable interleavings; native rows unchanged; no live startup cause claim\n";
}
