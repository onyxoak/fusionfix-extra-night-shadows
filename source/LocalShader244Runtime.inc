#include "LocalShaderBinding244.hpp"
namespace LocalShader244 {
bool Discover(uint32_t& epoch,uint32_t& group) noexcept {
 try {
  const auto module=modernBackend402?ModernBackend402::pinned:FusionBackend130::pinnedModule;
  if(!ff||(!modernBackend402&&!FusionBackend130::prepared)||reinterpret_cast<uintptr_t>(module)!=ff||
     reinterpret_cast<uintptr_t>(pe::ModuleAt(ff))!=ff)return false;
  const pe::Image image(pe::Read(pe::ModulePath(module)),ff);
  std::vector<local_shader244::Region> regions;
  for(const auto& section:image.sections)regions.push_back({section.VirtualAddress,section.Misc.VirtualSize,section.Characteristics});
  const auto binding=local_shader244::Discover(image.bytes,uint32_t(ff),regions);
  if(!binding||ReadMemory(ff+binding.registration,21)!=std::vector<uint8_t>(image.bytes.begin()+binding.registration,image.bytes.begin()+binding.registration+21)||
     ReadMemory(ff+binding.name,9)!=std::vector<uint8_t>(image.bytes.begin()+binding.name,image.bytes.begin()+binding.name+9))return false;
  if(binding.callBinding428){
   if(binding.registration<5||ReadMemory(ff+binding.registration-5,5)!=
      std::vector<uint8_t>(image.bytes.begin()+binding.registration-5,image.bytes.begin()+binding.registration))return false;
   uint32_t target{};
   if(!Liberty20::Copy(ff+binding.callBinding428,&target,4)||!original||target<game||
      !fusion_discovery218::Section(*original,uint32_t(target-game),16,IMAGE_SCN_MEM_READ|IMAGE_SCN_MEM_EXECUTE))return false;
   const auto code=ReadMemory(target,16);
   std::vector<local_shader244::Region> gameRegions;
   for(const auto& section:original->sections)gameRegions.push_back({section.VirtualAddress,section.Misc.VirtualSize,section.Characteristics});
   uint32_t again{};
   if(!local_shader244::RegisterTechnique429(code,uint32_t(game),gameRegions)||
      !Liberty20::Copy(ff+binding.callBinding428,&again,4)||again!=target||ReadMemory(target,16)!=code)return false;
  }
  epoch=binding.epoch;group=binding.group;
  Event(1,"LOCAL_SHADER244_BOUND","registered_wd_local=1 version_gate=0 epoch_rva="+std::to_string(epoch)+" group_rva="+std::to_string(group));
  return true;
 }catch(...){return false;}
}
}
