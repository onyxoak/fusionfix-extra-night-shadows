// Read-only native atlas admission, called during the modern resource
// transaction and after authenticated resource resets, never per light/frame.
namespace ModernAtlas397 {
fusion_atlas397::Bindings bindings;
fusion_atlas397::Snapshot snapshot;
DWORD ownerThread{};
bool prepared{},metadataAdmitted{};
uint64_t resourceEpoch{};
void PrepareBindings(const pe::Image& image) {
 Require(!prepared&&uintptr_t(image.mappedBase)==ff,"modern_atlas397_module_or_state_mismatch");
 bindings=fusion_atlas397::Discover(image);
 fusion_atlas397::ValidateLive(image,bindings,[](uint32_t at,size_t n){return ReadMemory(at,n);});
 ownerThread=GetCurrentThreadId();prepared=true;
}
void Invalidate() noexcept {metadataAdmitted=false;snapshot={};}
bool AdmitMetadata(uint64_t epoch) noexcept {
 Invalidate();if(!prepared||!original||GetCurrentThreadId()!=ownerThread||!CShadows::pFrameCounter)return false;
 try {
  const auto frame=*CShadows::pFrameCounter;
  const auto read=[](uint32_t at,size_t n){try{return ReadMemory(at,n);}catch(...){return std::vector<uint8_t>{};}};
  const auto nativeData=[](uint32_t at,size_t n){
   return at>=game&&fusion_discovery218::Section(*original,uint32_t(at-game),n,IMAGE_SCN_MEM_READ|IMAGE_SCN_MEM_WRITE);
  };
  fusion_atlas397::Snapshot next{};
  if(!fusion_atlas397::ReadSnapshot(uint32_t(ff),bindings,read,nativeData,next)||*CShadows::pFrameCounter!=frame)return false;
  snapshot=next;resourceEpoch=epoch;metadataAdmitted=true;return true;
 }catch(...){return false;}
}
// This is metadata admission only. A matching live texture, reset lifetime,
// shader contract and map-content witness remain separate mandatory gates.
bool MetadataReady(uint64_t epoch) noexcept {return prepared&&metadataAdmitted&&resourceEpoch==epoch;}
}
