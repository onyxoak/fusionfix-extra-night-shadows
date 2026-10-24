#pragma once
#include <array>
#include <cstdint>
#include <cstring>
#include <span>
#include <stdexcept>

namespace fusion_submit275 {
struct Installed {uint32_t player{},npc{};};
inline uint32_t Word(std::span<const uint8_t> bytes,size_t at) {
 if(at>bytes.size()||bytes.size()-at<4)throw std::runtime_error("fusionfix_integration_submit_operand_out_of_range");
 uint32_t value{};std::memcpy(&value,bytes.data()+at,4);return value;
}
template<class Image> bool Executable(const Image& image,uint32_t rva,size_t size) noexcept {
 if(uint64_t(rva)+size>image.bytes.size())return false;
 for(const auto& section:image.sections)
  if((section.Characteristics&0x20000000u)&&rva>=section.VirtualAddress&&
     uint64_t(rva)+size<=uint64_t(section.VirtualAddress)+section.Misc.VirtualSize)return true;
 return false;
}
// These callbacks inherit the native submit ABI from their authenticated game
// call sites. Their compiler's prologue/epilogue is not a compatibility identity.
// Resolve only the existing direct call or the single relay already supported
// by VerifyBranch. No scan, new native patch or unbounded branch traversal.
template<class Image,class Read>
Installed ReadInstalled(const Image& image,uint32_t game,std::span<const uint8_t> original,
 uint32_t nativeSubmit,const std::array<uint32_t,4>& sites,Read read) {
 if(!game||image.mappedBase>UINT32_MAX||!image.mappedBase)
  throw std::runtime_error("fusionfix_integration_submit_module_invalid");
 const auto base=uint32_t(image.mappedBase);
 struct Witness {uint32_t address{};std::array<uint8_t,5> bytes{};};
 std::array<Witness,8> witnesses{};unsigned count{};
 const auto capture=[&](uint32_t address){
  if(address<0x10000u||uint64_t(address)+5>uint64_t(UINT32_MAX)+1||count==witnesses.size())
   throw std::runtime_error("fusionfix_integration_submit_hook_out_of_range");
  const auto bytes=read(address,5);
  if(bytes.size()!=5)throw std::runtime_error("fusionfix_integration_submit_hook_unreadable");
  auto& witness=witnesses[count++];witness.address=address;
  std::memcpy(witness.bytes.data(),bytes.data(),5);return witness.bytes;
 };
 std::array<uint32_t,4> targets{};
 for(unsigned n=0;n<sites.size();++n){
  const auto rva=sites[n];
  if(uint64_t(rva)+5>original.size()||uint64_t(game)+rva+5>uint64_t(UINT32_MAX)+1||
     original[rva]!=0xe8||uint32_t(game+rva+5+Word(original,rva+1))!=nativeSubmit)
   throw std::runtime_error("fusionfix_integration_native_submit_call_changed");
  const auto call=capture(game+rva);
  if(call[0]!=0xe8)throw std::runtime_error("fusionfix_integration_submit_call_missing");
  auto target=uint32_t(game+rva+5+Word(call,1));
  if(target<base||!Executable(image,target-base,32)){
   const auto relay=capture(target);
   if(relay[0]!=0xe9)throw std::runtime_error("fusionfix_integration_submit_relay_unrecognized");
   target=uint32_t(target+5+Word(relay,1));
  }
  if(target<base||!Executable(image,target-base,32))
   throw std::runtime_error("fusionfix_integration_submit_callback_not_in_owner");
  targets[n]=target-base;
 }
 // Each role has two independently installed game calls. A partial install or
 // unrelated redirect cannot silently choose one of their destinations.
 if(targets[0]!=targets[1]||targets[2]!=targets[3]||targets[0]==targets[2])
  throw std::runtime_error("fusionfix_integration_submit_call_pairs_disagree");
 for(unsigned n=0;n<count;++n){const auto bytes=read(witnesses[n].address,5);
  if(bytes.size()!=5||std::memcmp(bytes.data(),witnesses[n].bytes.data(),5))
   throw std::runtime_error("fusionfix_integration_submit_hooks_changed_during_read");
 }
 return {targets[0],targets[2]};
}
}
