// Modern manager bridge: upstream owns allocation, eviction and live fading.
// The separate private-cache adapter preserves eligible static-map continuity.
// Additional source emission and both fallback consumers retain their own work.
namespace ModernManager401 {
fusion_manager399::Bindings bindings;
SafetyHookInline updateHook;
bool prepared{};std::atomic<bool> enabled{false};
std::atomic<uint32_t> updates{},refused{},sealed{};
void Seal(int slot) noexcept {
 if(enabled.load(std::memory_order_acquire)&&slot>0&&slot<8&&VehicleBoxes216::SealModern401(unsigned(slot)))++sealed;
}
void __cdecl Update(){
 const shadow_cpu29::Scope cpu443(shadow_cpu29::Phase::ModernManager443,16);
 if(!enabled.load(std::memory_order_acquire)||!addonActive.load(std::memory_order_acquire)){updateHook.ccall<void>();return;}
 if(GetCurrentThreadId()!=ModernOwners396::ownerThread){++refused;updateHook.ccall<void>();return;}
 {
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 VehicleBoxes216::BeginModern401();
 // Preserve current-source validation before the native manager consumes the
 // queue. This does not replace its selection or compare/eviction callbacks.
 if(PlayerShadowAllocation::prepareSources){
  uintptr_t lights{};uint32_t count{},frame{};
  if(VehicleBoxes216::Inputs317(lights,count,frame))PlayerShadowAllocation::prepareSources(reinterpret_cast<rage::CLightSource*>(lights),count);
 }
 }
 updateHook.ccall<void>();
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 std::array<uint32_t,7> keys{};
 for(int slot=1;slot<8;++slot)(void)ModernOwners396::ReadSlot(slot,&keys[size_t(slot-1)]);
 // Register the modern manager's selected keys for the existing
 // deferred-draw trace. The modern manager bypasses the legacy selector.
 if(CaptureDiagnostic44::sampleSources.load(std::memory_order_acquire)&&CShadows::pFrameCounter){
  const uint32_t frame=*CShadows::pFrameCounter;
  const uint32_t tick=GetTickCount();
  for(size_t i=0;i<keys.size();++i){
   if(!keys[i])continue;
   ShadowTrace34::Track(keys[i]);
   ShadowTrace34::Emit({436,frame,tick,keys[i],int(i+1),0,0,0,0,0,0,0});
  }
 }
 VehicleBoxes216::SelectedModern401(keys);ModernLiveFade419::Publish420();++updates;
}
void PrepareHooks(const pe::Image& image){
 Require(!prepared&&!updateHook&&ModernAtlas397::prepared&&ModernOwners396::prepared,"modern_manager401_preparation_order");
 bindings=fusion_manager399::Discover(image,ModernOwners396::bindings,ModernAtlas397::bindings);
 fusion_manager399::ValidateLive(image,bindings,uint32_t(game),[](uint32_t at,size_t n){return ReadMemory(at,n);});
 (void)fusion_manager399::ValidateInstalled(bindings,uint32_t(ff),uint32_t(game),[](uint32_t at,size_t n){return ReadMemory(at,n);});
 Prepare(updateHook,ff+bindings.update,Update);prepared=true;
}
bool Enable(bool resourcesAndShaderValidated) noexcept {
 if(!prepared||!resourcesAndShaderValidated||!ModernOwners396::enabled.load(std::memory_order_acquire))return false;
 VehicleBoxes216::modernManager401=true;ModernOwners396::afterSetup401=Seal;
 if(!updateHook.enable()){ModernOwners396::afterSetup401=nullptr;VehicleBoxes216::modernManager401=false;return false;}
 enabled.store(true,std::memory_order_release);return true;
}
void Close() noexcept {
 enabled.store(false,std::memory_order_release);ModernOwners396::afterSetup401=nullptr;
 if(updateHook)(void)updateHook.disable();
 // In-flight reads retain the native epoch/board guards. Do not free trampolines.
 VehicleBoxes216::modernManager401=false;
}
}
