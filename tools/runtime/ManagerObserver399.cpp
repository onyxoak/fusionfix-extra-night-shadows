// Temporary GPL-3.0 development observer, separate from Liberty's Shadows.
// Chains validated upstream callbacks; never changes native lighting/slots.
// No ScriptHook SDK dependency and no production feature activation.
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include "../../source/standalone-pe.hpp"
#include "../../source/FusionNativeManager399.hpp"
#include <safetyhook.hpp>
#include <atomic>
#include <fstream>
#include <memory>
using namespace onyxoak;
namespace {
HMODULE self{};uintptr_t game{},fusion{},slots{};fusion_manager399::Bindings bindings;
SafetyHookInline updateHook,setupHook;
std::atomic<bool> recording{false},complete{false};
std::atomic<DWORD> owner{};std::atomic<uint32_t> inside{},eventCount{},dropped{},foreign{},completedFrames{},updateCalls{},setupCalls{};
thread_local bool frameRecording{};
constexpr uint32_t CaptureFrames=64,MaxEvents=4096;
struct Event {uint32_t phase{},frame{},thread{},slot{},renderList{},lights{},lightCount{},readOK{};int64_t tick{};std::array<uint8_t,8*0x110> rows{};};
std::array<Event,MaxEvents> events;
bool Read(uintptr_t at,void* out,size_t size)noexcept{
 SIZE_T got{};return at>=0x10000&&uint64_t(at)+size<=0x100000000ull&&ReadProcessMemory(GetCurrentProcess(),reinterpret_cast<const void*>(at),out,size,&got)&&got==size;
}
struct InFlight {InFlight(){inside.fetch_add(1,std::memory_order_acq_rel);}~InFlight(){inside.fetch_sub(1,std::memory_order_release);}};
void Capture(uint32_t phase,int list=-1,int slot=-1)noexcept{
 if(!recording.load(std::memory_order_acquire))return;
 const auto thread=GetCurrentThreadId();DWORD expected=0;owner.compare_exchange_strong(expected,thread,std::memory_order_acq_rel);
 if(owner.load(std::memory_order_acquire)!=thread){++foreign;return;}
 const auto index=eventCount.load(std::memory_order_relaxed);if(index>=MaxEvents){++dropped;return;}
 auto& event=events[index];event.phase=phase;event.thread=thread;event.slot=uint32_t(slot);event.renderList=uint32_t(list);
 LARGE_INTEGER now{};QueryPerformanceCounter(&now);event.tick=now.QuadPart;
 bool good=Read(game+fusionfix::shadows::ce::FrameCounterRva,&event.frame,4)&&
  Read(game+fusionfix::shadows::ce::allocation::LightArrayPointerRva,&event.lights,4)&&
  Read(game+fusionfix::shadows::ce::allocation::LightCountRva,&event.lightCount,4);
 if(slot<0)good=Read(slots,event.rows.data(),event.rows.size())&&good;
 else if(slot<8)good=Read(slots+uint32_t(slot)*0x110,event.rows.data()+uint32_t(slot)*0x110,0x110)&&good;
 else good=false;
 event.readOK=good;eventCount.store(index+1,std::memory_order_release);
}
void __cdecl Update(){
 InFlight guard;const auto ordinal=updateCalls.fetch_add(1,std::memory_order_acq_rel);
 frameRecording=recording.load(std::memory_order_acquire)&&ordinal<CaptureFrames;
 if(ordinal==CaptureFrames){recording.store(false,std::memory_order_release);complete.store(true,std::memory_order_release);}
 if(frameRecording)Capture(0);
 updateHook.ccall<void>();
 if(frameRecording){Capture(1);completedFrames.fetch_add(1,std::memory_order_release);}
}
void __cdecl Setup(int list,int slot){
 InFlight guard;setupHook.ccall<void>(list,slot);setupCalls.fetch_add(1,std::memory_order_relaxed);
 if(recording.load(std::memory_order_acquire)&&owner.load(std::memory_order_acquire)&&GetCurrentThreadId()!=owner.load(std::memory_order_acquire))++foreign;
 else if(frameRecording)Capture(2,list,slot);
}
DWORD WINAPI Run(void*){
 std::filesystem::path output;
 try{
  const auto modulePath=pe::ModulePath(self);auto ini=modulePath;ini.replace_extension(L".ini");
  if(GetPrivateProfileIntW(L"observer",L"Enabled",0,ini.c_str())!=1)return 0;
  wchar_t expected[32768]{},actual[32768]{};
  GetPrivateProfileStringW(L"observer",L"GameExecutable",L"",expected,32768,ini.c_str());
  if(!GetModuleFileNameW(nullptr,actual,32768)||!*expected||_wcsicmp(expected,actual))throw std::runtime_error("observer_game_path_mismatch");
  if(GetModuleHandleW(L"OnyxOak.ExtraNightShadows.asi"))throw std::runtime_error("observer_requires_fusionfix_only_control");
  game=uintptr_t(GetModuleHandleW(nullptr));
  const auto native=pe::Read(actual);if(pe::Hash(native)!="08759a5516f9837920ea504436236bbab89d0826a8e4d04ff106345177b5345d")throw std::runtime_error("observer_game_not_qualified");
  output=modulePath.parent_path()/(L"ManagerObserver399-"+std::to_wstring(GetCurrentProcessId())+L"-"+std::to_wstring(GetTickCount64())+L".json");
  if(std::filesystem::exists(output))throw std::runtime_error("observer_output_exists");
  HMODULE pin{};if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_PIN|GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,reinterpret_cast<LPCWSTR>(self),&pin))throw std::runtime_error("observer_pin_failed");
  for(unsigned i=0;i<300&&!fusion;++i){fusion=uintptr_t(GetModuleHandleW(L"GTAIV.EFLC.FusionFix.asi"));if(!fusion)Sleep(100);}
  if(!fusion)throw std::runtime_error("observer_fusionfix_missing");
  const auto fusionPath=pe::ModulePath(HMODULE(fusion));
  const auto expectedFusion=std::filesystem::path(actual).parent_path()/L"plugins"/L"GTAIV.EFLC.FusionFix.asi";
  if(_wcsicmp(fusionPath.c_str(),expectedFusion.c_str()))throw std::runtime_error("observer_fusionfix_path_mismatch");
  const auto raw=pe::Read(fusionPath);const pe::Image image(raw,fusion);
  const auto owners=fusion_owner396::Discover(image);const auto atlas=fusion_atlas397::Discover(image);bindings=fusion_manager399::Discover(image,owners,atlas);
  const auto read=[](uint32_t at,size_t size){std::vector<uint8_t> bytes(size);if(!Read(at,bytes.data(),size))bytes.clear();return bytes;};
  for(unsigned i=0;i<300;++i){uint32_t pointer{};if(Read(fusion+bindings.slots,&pointer,4)&&pointer==game+0xd9f100){slots=pointer;break;}Sleep(100);}
  if(!slots)throw std::runtime_error("observer_native_not_initialized");
  fusion_manager399::ValidateLive(image,bindings,uint32_t(game),read);
  fusion_owner396::ValidateLive(image,owners,uint32_t(game)+fusionfix::shadows::ce::FrameCounterRva,read);
  (void)fusion_manager399::ValidateInstalled(bindings,uint32_t(fusion),uint32_t(game),read);
  const uint32_t requestSeconds=GetPrivateProfileIntW(L"observer",L"CaptureWaitSeconds",900,ini.c_str());
  if(requestSeconds<60||requestSeconds>3600)throw std::runtime_error("observer_capture_wait_out_of_range");
  auto ready=output;ready+=L".ready.json";
  {std::ofstream notice(ready);if(!notice)throw std::runtime_error("observer_ready_open_failed");notice<<"{\"schema\":399,\"pid\":"<<GetCurrentProcessId()<<",\"manager_hook_validated\":true,\"hooks_enabled\":false,\"capture_requested\":false}\n";}
  bool requested{};for(uint32_t i=0;i<requestSeconds*10;++i){if(GetPrivateProfileIntW(L"observer",L"Capture",0,ini.c_str())==1){requested=true;break;}Sleep(100);}
  if(!requested)throw std::runtime_error("observer_capture_request_timeout");
  updateHook=safetyhook::create_inline(reinterpret_cast<void*>(fusion+bindings.update),Update,safetyhook::InlineHook::StartDisabled);
  setupHook=safetyhook::create_inline(reinterpret_cast<void*>(fusion+owners.setup),Setup,safetyhook::InlineHook::StartDisabled);
  if(!updateHook||!setupHook)throw std::runtime_error("observer_hook_prepare_failed");
  fusion_manager399::ValidateLive(image,bindings,uint32_t(game),read);
  fusion_owner396::ValidateLive(image,owners,uint32_t(game)+fusionfix::shadows::ce::FrameCounterRva,read);
  (void)fusion_manager399::ValidateInstalled(bindings,uint32_t(fusion),uint32_t(game),read);
  if(!setupHook.enable())throw std::runtime_error("observer_setup_enable_failed");
  if(!updateHook.enable()){(void)setupHook.disable();throw std::runtime_error("observer_update_enable_failed");}
  recording.store(true,std::memory_order_release);
  for(unsigned i=0;i<1250&&!complete.load(std::memory_order_acquire);++i)Sleep(40);
  recording.store(false,std::memory_order_release);
  const bool setupDisabled=bool(setupHook.disable()),updateDisabled=bool(updateHook.disable());
  if(!setupDisabled||!updateDisabled||setupHook.enabled()||updateHook.enabled())throw std::runtime_error("observer_hook_disable_failed");
  for(unsigned i=0;i<100&&inside.load(std::memory_order_acquire);++i)Sleep(10);
  if(inside.load(std::memory_order_acquire))throw std::runtime_error("observer_callbacks_still_inflight");
  LARGE_INTEGER frequency{};QueryPerformanceFrequency(&frequency);
  std::ofstream report(output);if(!report)throw std::runtime_error("observer_report_open_failed");
  report<<"{\n\"schema\":399,\"pid\":"<<GetCurrentProcessId()<<",\"fusion_sha256\":\""<<pe::Hash(raw)<<"\",\"libertys_shadows_loaded\":false,\"complete\":"<<(complete?"true":"false")
   <<",\"captured_frames\":"<<completedFrames<<",\"update_calls\":"<<updateCalls<<",\"setup_calls\":"<<setupCalls<<",\"foreign_thread_refusals\":"<<foreign<<",\"dropped_events\":"<<dropped
   <<",\"qpc_frequency\":"<<frequency.QuadPart<<",\"native_data_writes\":0,\"game_or_gpu_render_verified\":false,\"hooks_disabled\":true,\"events\":[\n";
  for(uint32_t i=0;i<eventCount;++i){const auto& event=events[i];if(i)report<<",\n";
   report<<"{\"phase\":"<<event.phase<<",\"frame\":"<<event.frame<<",\"thread\":"<<event.thread<<",\"slot\":"<<event.slot<<",\"render_list\":"<<event.renderList<<",\"qpc\":"<<event.tick
    <<",\"read_ok\":"<<event.readOK<<",\"light_array\":"<<event.lights<<",\"light_count\":"<<event.lightCount<<",\"rows\":[";
   const auto first=event.slot<8?event.slot:0,last=event.slot<8?event.slot+1:8;
   for(uint32_t slot=first;slot<last;++slot){if(slot!=first)report<<',';report<<'[';
    for(unsigned offset=0;offset<0x110;offset+=4){if(offset)report<<',';uint32_t value{};std::memcpy(&value,event.rows.data()+slot*0x110+offset,4);report<<value;}report<<']';
   }report<<"]}";
  }report<<"\n]}\n";
 }catch(const std::exception& error){
  recording.store(false,std::memory_order_release);if(setupHook)(void)setupHook.disable();if(updateHook)(void)updateHook.disable();
  if(!output.empty()&&!std::filesystem::exists(output)){std::ofstream report(output);report<<"{\"schema\":399,\"error\":\""<<error.what()<<"\",\"native_data_writes\":0,\"game_or_gpu_render_verified\":false}\n";}
 }
 return 0;
}
}
BOOL WINAPI DllMain(HMODULE module,DWORD reason,LPVOID){if(reason==DLL_PROCESS_ATTACH){self=module;HANDLE thread=CreateThread(nullptr,0,Run,nullptr,0,nullptr);if(thread)CloseHandle(thread);}return TRUE;}
