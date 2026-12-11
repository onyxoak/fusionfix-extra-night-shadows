#pragma once
// External diagnosis only: no injected code, device calls, hooks or memory writes.
// Instruction shapes derive from the credited pinned FusionFix temporal module.
#include <chrono>
#include <optional>
namespace onyxoak::temporal_trace400 {
inline std::vector<uint8_t> Read(HANDLE process,uint32_t address,size_t size){
 if(address<0x10000||!size||size>65536||uint64_t(address)+size>0x100000000ull)return {};
 std::vector<uint8_t> data(size);SIZE_T got{};
 if(!ReadProcessMemory(process,reinterpret_cast<const void*>(uintptr_t(address)),data.data(),size,&got)||got!=size)return {};
 return data;
}
inline std::optional<uint32_t> Word(HANDLE process,uint64_t address){
 if(address>UINT32_MAX)return {};const auto data=Read(process,uint32_t(address),4);if(data.size()!=4)return {};return pe::U32(data.data());
}
struct Bindings {uint32_t draw{},forward{},device{},gamePattern{},engineDevice{};};
inline Bindings Discover(HANDLE process,const pe::Image& native,const pe::Image& fusion){
 const auto draw=fusion.Find("55 8B EC 80 3D ? ? ? ? 00 74 ? 80 3D ? ? ? ? 00 75 ? FF 75 20 FF 75 1C FF 75 10 FF 75 08 E8 ? ? ? ? 83 C4 10 A1 ? ? ? ? 5D FF E0");
 const auto forward=pe::U32(fusion.bytes.data()+draw+42);
 if(forward<fusion.mappedBase||uint64_t(forward)+4>fusion.mappedBase+fusion.bytes.size())throw std::runtime_error("temporal forwarding binding outside module");
 bool writable{};for(const auto& section:fusion.sections)if(section.Characteristics&IMAGE_SCN_MEM_WRITE&&forward-fusion.mappedBase>=section.VirtualAddress&&uint64_t(forward-fusion.mappedBase)+4<=uint64_t(section.VirtualAddress)+section.Misc.VirtualSize)writable=true;
 if(!writable)throw std::runtime_error("temporal forwarding binding not writable data");
 const auto liveDraw=Read(process,uint32_t(fusion.mappedBase+draw),49);
 if(liveDraw.size()!=49||!std::equal(liveDraw.begin(),liveDraw.end(),fusion.bytes.begin()+draw))throw std::runtime_error("temporal draw code changed");
 // The CE image is packed on disk. Scan its actual executable sections once,
 // after process/module authentication; never poll the complete image per frame.
 auto live=native;
 for(const auto& section:native.sections){
  if(!(section.Characteristics&IMAGE_SCN_MEM_EXECUTE))continue;
  const auto size=size_t(section.Misc.VirtualSize),begin=size_t(section.VirtualAddress);
  if(begin+size>live.bytes.size())throw std::runtime_error("native section outside image");
  for(size_t offset=0;offset<size;){const auto count=(std::min<size_t>)(65536,size-offset);
   const auto data=Read(process,uint32_t(native.mappedBase+begin+offset),count);
   if(data.size()!=count)throw std::runtime_error("native executable section unreadable");
   std::copy(data.begin(),data.end(),live.bytes.begin()+begin+offset);offset+=count;
  }
 }
 const auto at=live.Find("A3 ? ? ? ? C7 05 ? ? ? ? ? ? ? ? E8 ? ? ? ? A1");
 const auto binding=pe::U32(live.bytes.data()+at+1);
 bool nativeWritable{};for(const auto& section:native.sections)if(section.Characteristics&IMAGE_SCN_MEM_WRITE&&binding>=native.mappedBase+section.VirtualAddress&&uint64_t(binding)+4<=native.mappedBase+section.VirtualAddress+section.Misc.VirtualSize)nativeWritable=true;
 if(!nativeWritable)throw std::runtime_error("native device binding outside writable module data");
 const auto enginePattern=live.Find("83 3D ? ? ? ? ? 74 17 8B 4D 14");
 const auto engineBinding=pe::U32(live.bytes.data()+enginePattern+2);bool engineWritable{};
 for(const auto& section:native.sections)if(section.Characteristics&IMAGE_SCN_MEM_WRITE&&engineBinding>=native.mappedBase+section.VirtualAddress&&uint64_t(engineBinding)+4<=native.mappedBase+section.VirtualAddress+section.Misc.VirtualSize)engineWritable=true;
 if(!engineWritable)throw std::runtime_error("engine device binding outside writable module data");
 return {uint32_t(fusion.mappedBase+draw),forward,binding,uint32_t(native.mappedBase+at),engineBinding};
}
inline int Trace(HANDLE process,const pe::Image& native,const pe::Image& fusion,const std::filesystem::path& output,uint32_t pid,uint64_t creation,unsigned seconds){
 if(seconds<5||seconds>600)throw std::runtime_error("trace duration outside 5..600 seconds");
 const auto bindings=Discover(process,native,fusion);
 HANDLE file=CreateFileW(output.c_str(),GENERIC_WRITE,FILE_SHARE_READ,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(file==INVALID_HANDLE_VALUE)throw std::runtime_error("trace output already exists or unavailable");
 try{
  const auto write=[&](const std::string& line){DWORD got{};if(line.size()>UINT32_MAX||!WriteFile(file,line.data(),DWORD(line.size()),&got,nullptr)||got!=line.size())throw std::runtime_error("trace write failed");};
  std::ostringstream header;header<<"{\"event\":\"start\",\"pid\":"<<pid<<",\"creation\":"<<creation<<",\"read_only\":true,\"instrumented_not_fps\":true,\"seconds\":"<<seconds<<",\"device_binding\":"<<bindings.device<<",\"engine_device_binding\":"<<bindings.engineDevice<<",\"draw\":"<<bindings.draw<<",\"forward_binding\":"<<bindings.forward<<"}\n";write(header.str());
  const auto start=std::chrono::steady_clock::now();auto previousWrite=start;std::string previous;uint64_t samples{},changes{},incoherent{};bool exited{};
  for(;;){
   DWORD exitCode{};if(!GetExitCodeProcess(process,&exitCode))throw std::runtime_error("process status unavailable");
   const auto now=std::chrono::steady_clock::now();const auto elapsed=std::chrono::duration_cast<std::chrono::milliseconds>(now-start).count();
   if(exitCode!=STILL_ACTIVE){std::ostringstream line;line<<"{\"event\":\"exit\",\"milliseconds\":"<<elapsed<<",\"exit_code\":"<<exitCode<<"}\n";write(line.str());exited=true;break;}
   if(elapsed>=int64_t(seconds)*1000)break;
   std::array<uint32_t,13> fields{};unsigned valid{};
   const auto get=[&](size_t index,uint64_t address){const auto value=Word(process,address);if(value){fields[index]=*value;valid|=1u<<index;}return value;};
   const auto device=get(0,bindings.device);if(device){const auto table=get(1,*device);if(table)get(2,uint64_t(*table)+82*4);const auto backing=get(3,uint64_t(*device)+4);if(backing){const auto table2=get(4,*backing);if(table2)get(5,uint64_t(*table2)+82*4);}}
   get(6,bindings.forward);const auto after=get(7,bindings.device);
   const auto engine=get(8,bindings.engineDevice);if(engine){const auto table=get(9,*engine);if(table)get(10,uint64_t(*table)+82*4);get(11,uint64_t(*engine)+4);}
   const auto engineAfter=get(12,bindings.engineDevice);const bool coherent=device&&after&&*device==*after&&engine&&engineAfter&&*engine==*engineAfter;if(!coherent)++incoherent;
   std::ostringstream state;state<<"\"valid_mask\":"<<valid<<",\"root_pointer_stable\":"<<(coherent?"true":"false")<<",\"atomic_snapshot\":false,\"values\":[";for(size_t i=0;i<fields.size();++i){if(i)state<<',';state<<fields[i];}state<<']';
   const auto current=state.str();const bool changed=current!=previous;
   if(changed||now-previousWrite>=std::chrono::seconds(1)){std::ostringstream line;line<<"{\"event\":\"sample\",\"milliseconds\":"<<elapsed<<",\"changed\":"<<(changed?"true":"false")<<','<<current<<"}\n";write(line.str());previousWrite=now;previous=current;if(changed)++changes;}
   ++samples;Sleep(10);
  }
  std::ostringstream footer;footer<<"{\"event\":\"end\",\"samples\":"<<samples<<",\"changes\":"<<changes<<",\"incoherent\":"<<incoherent<<",\"process_exited\":"<<(exited?"true":"false")<<"}\n";write(footer.str());FlushFileBuffers(file);
 }catch(...){CloseHandle(file);throw;}
 CloseHandle(file);return 0;
}
}
