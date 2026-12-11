// Bounded read-only native atlas inspection. No injection or game/API calls.
#define NOMINMAX
#include "../../source/standalone-pe.hpp"
#include "../../source/FusionNativeAtlas397.hpp"
#include "../../source/FusionNativeOwners396.hpp"
#include "../../source/FusionNativeManager399.hpp"
#include "../../source/core/ShadowAdapterCE.hpp"
#include <psapi.h>
#include <iostream>
#include "TemporalDeviceTrace400.hpp"
using namespace onyxoak;
int wmain(int argc,wchar_t** argv){
 if(argc!=5&&argc!=6&&argc!=7)return 2;HANDLE process{};
 try{
  const bool managerCheck=argc==6,deviceTrace=argc==7;if((managerCheck&&std::wcscmp(argv[5],L"--manager"))||(deviceTrace&&std::wcscmp(argv[5],L"--device-trace")))throw std::runtime_error("unknown inspection mode");
  const auto pid=uint32_t(std::stoul(argv[1]));const auto creation=std::stoull(argv[2]);const std::filesystem::path expected(argv[3]),output(argv[4]);
  if(std::filesystem::exists(output))throw std::runtime_error("report already exists");
  process=OpenProcess(PROCESS_QUERY_INFORMATION|PROCESS_VM_READ,FALSE,pid);if(!process)throw std::runtime_error("read-only process access denied");
  wchar_t name[32768]{};DWORD length=32768;FILETIME began{},ended{},kernel{},user{};
  if(!QueryFullProcessImageNameW(process,0,name,&length)||_wcsicmp(name,expected.c_str())||!GetProcessTimes(process,&began,&ended,&kernel,&user)||
   ((uint64_t(began.dwHighDateTime)<<32)|began.dwLowDateTime)!=creation)throw std::runtime_error("process identity mismatch");
  std::array<HMODULE,1024> modules{};DWORD needed{};
  if(!EnumProcessModulesEx(process,modules.data(),DWORD(sizeof(modules)),&needed,LIST_MODULES_ALL)||needed>sizeof(modules))throw std::runtime_error("module enumeration failed");
  uintptr_t game{},fusion{};bool liberty{};std::filesystem::path fusionPath;
  for(size_t i=0;i<needed/sizeof(HMODULE);++i){
   wchar_t path[32768]{};if(!GetModuleFileNameExW(process,modules[i],path,32768))continue;
   const auto file=std::filesystem::path(path).filename();
   if(!_wcsicmp(path,expected.c_str()))game=uintptr_t(modules[i]);
   if(!_wcsicmp(file.c_str(),L"GTAIV.EFLC.FusionFix.asi")){if(fusion)throw std::runtime_error("ambiguous FusionFix module");fusion=uintptr_t(modules[i]);fusionPath=path;}
   if(!_wcsicmp(file.c_str(),L"OnyxOak.ExtraNightShadows.asi"))liberty=true;
  }
  const auto required=expected.parent_path()/L"plugins"/L"GTAIV.EFLC.FusionFix.asi";
  if(!game||!fusion||_wcsicmp(fusionPath.c_str(),required.c_str())||game>UINT32_MAX||fusion>UINT32_MAX)throw std::runtime_error("loaded module identity mismatch");
  const auto gameRaw=pe::Read(expected),fusionRaw=pe::Read(fusionPath);
  if(pe::Hash(gameRaw)!="08759a5516f9837920ea504436236bbab89d0826a8e4d04ff106345177b5345d")throw std::runtime_error("unqualified CE executable");
  const pe::Image native(gameRaw,game),image(fusionRaw,fusion);
  if(deviceTrace){
   if(liberty||pe::Hash(fusionRaw)!="08eda94d9f2f80e76a0e1fed41e382d9aee56bd62c85d78eb33ad02e332ae43c")throw std::runtime_error("device trace requires authenticated pinned FF-only control");
   const auto result=temporal_trace400::Trace(process,native,image,output,pid,creation,unsigned(std::stoul(argv[6])));CloseHandle(process);process=nullptr;return result;
  }
  const auto bindings=fusion_atlas397::Discover(image);
  const auto owners=fusion_owner396::Discover(image);
  const auto read=[&](uint32_t at,size_t n){
   if(at<0x10000||!n||n>131072||uint64_t(at)+n>0x100000000ull)return std::vector<uint8_t>{};
   std::vector<uint8_t> bytes(n);SIZE_T got{};
   if(!ReadProcessMemory(process,reinterpret_cast<const void*>(uintptr_t(at)),bytes.data(),n,&got)||got!=n)return std::vector<uint8_t>{};return bytes;
  };
  fusion_atlas397::ValidateLive(image,bindings,read);
  uint32_t managerTrampoline{};fusion_manager399::Bindings manager{};
  if(managerCheck){
   manager=fusion_manager399::Discover(image,owners,bindings);
   fusion_manager399::ValidateLive(image,manager,uint32_t(game),read);
   managerTrampoline=fusion_manager399::ValidateInstalled(manager,uint32_t(fusion),uint32_t(game),read);
  }
  std::vector<std::pair<uint32_t,size_t>> rejected;
  const auto range=[&](uint32_t at,size_t n){
   const bool valid=at>=game&&fusion_discovery218::Section(native,uint32_t(at-game),n,IMAGE_SCN_MEM_READ|IMAGE_SCN_MEM_WRITE);
   if(!valid)rejected.emplace_back(at,n);return valid;
  };
  const auto frameAt=uint32_t(game)+fusionfix::shadows::ce::FrameCounterRva;
  fusion_atlas397::Snapshot snapshot{};bool ready{};uint32_t frame{};unsigned attempts{};std::vector<uint8_t> rows;
  for(;attempts<10&&!ready;++attempts){
   const auto before=read(frameAt,4);if(before.size()!=4)break;
   ready=fusion_atlas397::ReadSnapshot(uint32_t(fusion),bindings,read,range,snapshot);
   if(ready){
    const auto pointer=read(uint32_t(fusion)+owners.slotsBinding,4);
    const auto address=pointer.size()==4?fusion_discovery218::Word(pointer,0):0;
    ready=range(address,8*0x110);if(ready){rows=read(address,8*0x110);ready=rows.size()==8*0x110;}
   }
   const auto after=read(frameAt,4);ready=ready&&before==after;if(ready)frame=fusion_discovery218::Word(before,0);else Sleep(2);
  }
  std::ofstream report(output);if(!report)throw std::runtime_error("report create failed");
  report<<"{\n  \"pid\": "<<pid<<",\n  \"creation\": "<<creation<<",\n  \"read_only\": true,\n  \"immutable_code_validated\": true,\n  \"observed_ready\": "<<(ready?"true":"false")<<",\n  \"frame\": "<<frame<<",\n  \"attempts\": "<<attempts<<",\n  \"libertys_shadows_loaded\": "<<(liberty?"true":"false")<<",\n  \"fusion_sha256\": \""<<pe::Hash(fusionRaw)<<"\",\n  \"tile_size\": "<<snapshot.tileSize<<",\n  \"slot_tile_size\": "<<snapshot.slotSize<<",\n  \"atlas_size\": "<<snapshot.atlasSize<<",\n  \"ultra\": "<<unsigned(snapshot.ultra)<<",\n  \"slot_records\": 8,\n  \"live_slots\": 7,\n  \"cache_entries\": 16,\n  \"atlas_columns\": 6,\n  \"gpu_render_verified\": false,\n  \"rejected_ranges\": [";
  for(size_t i=0;i<rejected.size();++i){if(i)report<<',';report<<"{\"address\":"<<rejected[i].first<<",\"bytes\":"<<rejected[i].second<<'}';}
  report<<"],\n  \"manager_checked\": "<<(managerCheck?"true":"false")<<",\n  \"manager_update_rva\": "<<manager.update<<",\n  \"manager_trampoline\": "<<managerTrampoline<<",\n  \"slot_details\": [";
  if(ready)for(unsigned i=0;i<8;++i){
   const auto at=i*0x110;const auto word=[&](unsigned off){return fusion_discovery218::Word(rows,at+off);};
   const auto number=[&](unsigned off){float f{};std::memcpy(&f,rows.data()+at+off,4);return std::isfinite(f)?f:0.f;};
   if(i)report<<',';
   report<<"{\"slot\":"<<i<<",\"projection_type\":"<<word(0)<<",\"tan_half_fov\":"<<number(0xc)<<",\"projection_far\":"<<number(0x14)<<",\"light_radius\":"<<number(0xe0)<<",\"key\":"<<word(0xf8)<<",\"cache_index\":"<<int32_t(word(0xf0))<<",\"enabled\":"<<unsigned(rows[at+0xed])<<",\"render_type\":"<<word(0xfc)<<'}';
  }
  report<<"]\n}\n";report.close();CloseHandle(process);process=nullptr;
  std::cout<<"native_atlas_ready="<<ready<<" read_only=1 gpu_render_verified=0\n";return ready?0:3;
 }catch(const std::exception& e){if(process)CloseHandle(process);std::cerr<<e.what()<<"\n";return 1;}
}
