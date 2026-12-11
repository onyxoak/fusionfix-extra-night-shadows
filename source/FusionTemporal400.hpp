#pragma once
// GPL-3.0: guarded interoperation with FusionFix temporal.ixx, pinned revision
// e9475a748b5d4c74de4e4a0e8858282ba648653f, ThirteenAG and contributors.
// A single upstream forwarding target must not remain installed on two tables
// whose methods expect different COM object layouts.
#include "FusionDiscovery218.hpp"
namespace fusion_temporal400 {
struct Bindings {uint32_t install{},draw{},forward{},table{},hooked{},deviceReference{};};
inline constexpr const char* DrawPattern="55 8B EC 80 3D ? ? ? ? 00 74 ? 80 3D ? ? ? ? 00 75 ? FF 75 20 FF 75 1C FF 75 10 FF 75 08 E8 ? ? ? ? 83 C4 10 A1 ? ? ? ? 5D FF E0";
inline constexpr const char* InstallPattern="A1 ? ? ? ? 56 85 C0 74 5E 8B 30 85 F6 74 58 8B 36 8B 86 48 01 00 00 8D 96 48 01 00 00 3D ? ? ? ? 74 43 3B 35 ? ? ? ? 75 11 80 3D ? ? ? ? 00 74 08 3B 05 ? ? ? ? 75 2A 6A 01 68 ? ? ? ? 51 8B CC A3 ? ? ? ? 52 E8 ? ? ? ? E8 ? ? ? ? 83 C4 0C 89 35 ? ? ? ? C6 05 ? ? ? ? 01 5E C3";
template<class Image> Bindings Discover(const Image& image){
 using namespace fusion_discovery218;
 const auto i=uint32_t(image.Find(InstallPattern)),d=uint32_t(image.Find(DrawPattern)),base=uint32_t(image.mappedBase);
 const auto data=[&](uint32_t at,size_t size){const auto address=Word(image.bytes,at);if(address<base||!Section(image,address-base,size,IMAGE_SCN_MEM_READ|IMAGE_SCN_MEM_WRITE))throw std::runtime_error("temporal400_binding_outside_data");return address-base;};
 Bindings b{i,d,data(i+0x38,4),data(i+0x27,4),data(i+0x2f,1),data(i+1,4)};
 if(data(i+0x49,4)!=b.forward||data(d+42,4)!=b.forward||data(i+0x5d,4)!=b.table||data(i+0x63,1)!=b.hooked||Word(image.bytes,i+0x1f)!=base+d||Word(image.bytes,i+0x41)!=base+d)throw std::runtime_error("temporal400_repeated_bindings_disagree");
 for(uint32_t operand:{i+0x4f,i+0x54,d+34}){const auto target=uint32_t(operand+4+Word(image.bytes,operand));if(!Section(image,target,1,IMAGE_SCN_MEM_EXECUTE))throw std::runtime_error("temporal400_call_outside_code");}
 if(b.forward==b.table||b.forward==b.hooked||b.table==b.hooked||b.deviceReference==b.forward)throw std::runtime_error("temporal400_binding_alias");
 return b;
}
template<class Image,class Read> void ValidateLive(const Image& image,const Bindings& b,Read read){
 for(auto pair:{fusion_discovery218::Range{b.install,106},fusion_discovery218::Range{b.draw,49}}){
  std::array<uint8_t,106> bytes{};if(!read(uint32_t(image.mappedBase)+pair.rva,bytes.data(),pair.size)||std::memcmp(bytes.data(),image.bytes.data()+pair.rva,pair.size))throw std::runtime_error("temporal400_live_code_changed");
 }
}
enum class Result {Unchanged,Restored,Refused};
// Read and exchange are supplied by the host so the same guard can be exercised
// against owned pointer graphs. Exchange must compare ownership atomically.
template<class Read,class Exchange,class Original> Result Repair(uint32_t module,const Bindings& b,uint32_t wrapper,Read read,Exchange exchange,Original original){
 const auto word=[&](uint64_t at,uint32_t& value){return at>=0x10000&&at+4<=0x100000000ull&&read(uint32_t(at),&value,4);};
 uint32_t reference{},device{},table{},oldTable{},target{};uint8_t hooked{};
 if(!word(uint64_t(module)+b.deviceReference,reference))return Result::Refused;
 if(!reference)return Result::Unchanged;
 if(!word(reference,device))return Result::Refused;if(!device)return Result::Unchanged;
 if(!word(device,table)||!word(uint64_t(module)+b.table,oldTable)||!read(module+b.hooked,&hooked,1))return Result::Refused;
 if(!hooked||!oldTable||table==oldTable)return Result::Unchanged;
 uint32_t newDraw{},backing{},backingTable{},oldDraw{};
 const uint32_t draw=module+b.draw;
 if(!word(uint64_t(table)+82*4,newDraw)||newDraw!=wrapper||!word(uint64_t(device)+4,backing)||backing==device||!word(backing,backingTable)||backingTable!=oldTable||!word(uint64_t(oldTable)+82*4,oldDraw)||oldDraw!=draw||!word(uint64_t(module)+b.forward,target)||target==draw||target==wrapper||!original(target))return Result::Refused;
 // Repeat every mutable witness before changing the earlier table. A foreign
 // table/forwarder or a replacement during observation is never overwritten.
 uint32_t again{};uint8_t hookedAgain{};
 for(auto pair:{std::pair<uint32_t,uint32_t>{reference,device},{device,table},{device+4,backing},{backing,oldTable},{module+b.table,oldTable},{module+b.forward,target},{table+82*4,wrapper}})if(!word(pair.first,again)||again!=pair.second)return Result::Refused;
 if(!read(module+b.hooked,&hookedAgain,1)||hookedAgain!=hooked)return Result::Refused;
 return exchange(oldTable+82*4,draw,target)?Result::Restored:Result::Refused;
}
}
