// Opt-in development experiment. Separate from the production lighting ASI.
// Retains FusionFix temporal AA; repairs only its demonstrated stale table when
// a validated ScriptHook wrapper takes over the exact pinned DXVK device.
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include "standalone-pe.hpp"
#include "FusionTemporal400.hpp"
#include <safetyhook.hpp>
#include <atomic>
#include <memory>
using namespace onyxoak;
namespace temporal_interop400 {
HMODULE self{};uint32_t fusion{},wrapper{};fusion_temporal400::Bindings bindings;
std::unique_ptr<pe::Image> renderer;SafetyHookInline installHook;
std::atomic<uint64_t> calls{},restored{},refused{},protectionErrors{};std::atomic<DWORD> owner{};
bool Read(uint32_t address,void* out,size_t count)noexcept{
 SIZE_T got{};return address>=0x10000&&count&&count<=106&&uint64_t(address)+count<=0x100000000ull&&ReadProcessMemory(GetCurrentProcess(),reinterpret_cast<void*>(uintptr_t(address)),out,count,&got)&&got==count;
}
bool Original(uint32_t address)noexcept{
 if(!renderer||address<renderer->mappedBase)return false;
 const auto rva=uint32_t(address-renderer->mappedBase);
 if(!fusion_discovery218::Section(*renderer,rva,16,IMAGE_SCN_MEM_READ|IMAGE_SCN_MEM_EXECUTE))return false;
 std::array<uint8_t,16> actual{};return Read(address,actual.data(),actual.size())&&!std::memcmp(actual.data(),renderer->bytes.data()+rva,actual.size());
}
bool Exchange(uint32_t address,uint32_t expected,uint32_t replacement)noexcept{
 MEMORY_BASIC_INFORMATION memory{};
 if(address%4||!VirtualQuery(reinterpret_cast<void*>(uintptr_t(address)),&memory,sizeof(memory))||memory.State!=MEM_COMMIT||memory.Type!=MEM_IMAGE||memory.AllocationBase!=reinterpret_cast<void*>(renderer->mappedBase)||memory.Protect&(PAGE_GUARD|PAGE_NOACCESS)||uint64_t(address)+4>uintptr_t(memory.BaseAddress)+memory.RegionSize)return false;
 DWORD old{},ignored{};if(!VirtualProtect(reinterpret_cast<void*>(uintptr_t(address)),4,PAGE_READWRITE,&old))return false;
 const auto previous=uint32_t(InterlockedCompareExchange(reinterpret_cast<volatile LONG*>(uintptr_t(address)),LONG(replacement),LONG(expected)));
 if(!VirtualProtect(reinterpret_cast<void*>(uintptr_t(address)),4,old,&ignored)){++protectionErrors;return false;}
 return previous==expected;
}
void __cdecl Install(){
 const auto lastError=GetLastError();++calls;const auto thread=GetCurrentThreadId();DWORD empty{};owner.compare_exchange_strong(empty,thread);
 if(owner.load()==thread){const auto result=fusion_temporal400::Repair(fusion,bindings,wrapper,Read,Exchange,Original);if(result==fusion_temporal400::Result::Restored)++restored;else if(result==fusion_temporal400::Result::Refused)++refused;}
 else ++refused;
 SetLastError(lastError);installHook.ccall<void>();
}
DWORD WINAPI Run(void*){
 std::filesystem::path report;
 try{
  const auto module=pe::ModulePath(self);auto ini=module;ini.replace_extension(L".ini");
 #ifndef LIBERTY_TEMPORAL_EMBEDDED402
  if(GetPrivateProfileIntW(L"interop",L"Enabled",0,ini.c_str())!=1)return 0;
 #endif
  wchar_t expected[32768]{},actual[32768]{};GetPrivateProfileStringW(L"interop",L"GameExecutable",L"",expected,32768,ini.c_str());
  if(!GetModuleFileNameW(nullptr,actual,32768))throw std::runtime_error("temporal400_game_path_missing");
 #ifndef LIBERTY_TEMPORAL_EMBEDDED402
  if(!*expected||_wcsicmp(expected,actual))throw std::runtime_error("temporal400_game_path_mismatch");
  if(GetModuleHandleW(L"OnyxOak.ExtraNightShadows.asi"))throw std::runtime_error("temporal400_requires_qualified_control");
 #endif
  if(pe::Hash(pe::Read(actual))!="08759a5516f9837920ea504436236bbab89d0826a8e4d04ff106345177b5345d")throw std::runtime_error("temporal400_requires_qualified_control");
  report=module.parent_path()/(L"TemporalInterop400-"+std::to_wstring(GetCurrentProcessId())+L".json");if(std::filesystem::exists(report))throw std::runtime_error("temporal400_report_exists");
  HMODULE ff{},sdk{},dxvk{},pin{};
  for(unsigned i=0;i<600;++i){ff=GetModuleHandleW(L"GTAIV.EFLC.FusionFix.asi");sdk=GetModuleHandleW(L"scripthook.dll");dxvk=GetModuleHandleW(L"vulkan.dll");if(ff&&sdk&&dxvk)break;Sleep(100);}
  if(!ff||!sdk||!dxvk)throw std::runtime_error("temporal400_required_modules_missing");
  const auto root=std::filesystem::path(actual).parent_path();
  for(auto pair:{std::pair<HMODULE,std::filesystem::path>{ff,root/L"plugins"/L"GTAIV.EFLC.FusionFix.asi"},{sdk,root/L"scripthook.dll"},{dxvk,root/L"vulkan.dll"}})if(_wcsicmp(pe::ModulePath(pair.first).c_str(),pair.second.c_str()))throw std::runtime_error("temporal400_module_path_mismatch");
  const auto ffRaw=pe::Read(pe::ModulePath(ff)),sdkRaw=pe::Read(pe::ModulePath(sdk)),dxvkRaw=pe::Read(pe::ModulePath(dxvk));
 #ifdef LIBERTY_TEMPORAL_EMBEDDED402
  // Older FusionFix retains the established lighting adapter. The narrow
  // experimentally qualified temporal repair is not applied to unknown builds.
  if(pe::Hash(ffRaw)!="08eda94d9f2f80e76a0e1fed41e382d9aee56bd62c85d78eb33ad02e332ae43c")return 0;
 #endif
  if(pe::Hash(ffRaw)!="08eda94d9f2f80e76a0e1fed41e382d9aee56bd62c85d78eb33ad02e332ae43c"||pe::Hash(sdkRaw)!="2b10866a374b52f8550f7d0e416b3550f9b58f9dc839f62c938197fe9f56fa8e"||pe::Hash(dxvkRaw)!="265888c31ca78dffa290c39cb7e50bfb02762590e41927906e46fb32f01497fa")throw std::runtime_error("temporal400_control_hash_mismatch");
  fusion=uint32_t(uintptr_t(ff));const pe::Image image(ffRaw,fusion),script(sdkRaw,uintptr_t(sdk));renderer=std::make_unique<pe::Image>(dxvkRaw,uintptr_t(dxvk));bindings=fusion_temporal400::Discover(image);
  const auto method=script.Find("8B 44 24 04 8B 40 04 8B 08 89 44 24 04 8B 81 48 01 00 00 FF E0");wrapper=uint32_t(uintptr_t(sdk)+method);
  std::array<uint8_t,21> live{};if(!Read(wrapper,live.data(),live.size())||std::memcmp(live.data(),script.bytes.data()+method,live.size()))throw std::runtime_error("temporal400_wrapper_changed");
  for(HMODULE modulePin:{self,ff,sdk,dxvk})if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_PIN|GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,reinterpret_cast<LPCWSTR>(modulePin),&pin))throw std::runtime_error("temporal400_module_pin_failed");
  fusion_temporal400::ValidateLive(image,bindings,Read);
  installHook=safetyhook::create_inline(reinterpret_cast<void*>(uintptr_t(fusion+bindings.install)),Install,safetyhook::InlineHook::StartDisabled);if(!installHook)throw std::runtime_error("temporal400_hook_prepare_failed");
  fusion_temporal400::ValidateLive(image,bindings,Read);if(!installHook.enable())throw std::runtime_error("temporal400_hook_enable_failed");
  for(unsigned i=0;i<900;++i){std::ofstream out(report);if(!out)throw std::runtime_error("temporal400_report_open_failed");out<<"{\"schema\":400,\"pid\":"<<GetCurrentProcessId()<<",\"hook_enabled\":true,\"calls\":"<<calls<<",\"restored\":"<<restored<<",\"refused\":"<<refused<<",\"protection_errors\":"<<protectionErrors<<",\"lighting_modified\":false,\"runtime_render_verified\":false}\n";out.close();Sleep(1000);}
 }catch(const std::exception& error){if(installHook&&installHook.enabled())(void)installHook.disable();if(!report.empty()){std::ofstream out(report);out<<"{\"schema\":400,\"error\":\""<<error.what()<<"\",\"runtime_render_verified\":false}\n";}}
 return 0;
}
}
