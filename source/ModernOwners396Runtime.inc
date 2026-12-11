// Modern native-manager owner bridge. Prepare/Enable belong to the modern
// installation transaction; the legacy installer never calls them. It keeps
// native allocation, cache/fade state, exclusions and render workers upstream.
namespace ModelLightShadow20 {
// Private IDs remain private after retirement. Match the current pool identity,
// descriptor and frame using the existing concurrent-retirement validator.
uintptr_t CurrentOwner396(uint32_t key,uint32_t frame) noexcept {
 if(!active.load(std::memory_order_acquire)||!registry.Contains(key)||lock.test_and_set(std::memory_order_acquire))return 0;
 uintptr_t owner{};
 auto* entry=registry.Lookup(key);TrafficSignal::Match fresh{};std::array<uint8_t,0x6c> bytes{};
 if(entry&&entry->active&&TrafficSignal::MatchOwner(entry->id.owner,fresh)&&fresh.modelInfo==entry->modelInfo&&
    Liberty20::Copy(entry->descriptor,bytes.data(),bytes.size())&&registry.Validate(key,fresh.identity,bytes,frame))owner=entry->id.owner;
 lock.clear(std::memory_order_release);return owner;
}
}
namespace ModernOwners396 {
fusion_owner396::Bindings bindings;
SafetyHookInline ownerHook,setupHook,excludedHook;
DWORD ownerThread{};
bool prepared{};
std::atomic<bool> enabled{false};
std::atomic<uint32_t> vehicleRecords{0},fixtureOwners{0},refused{0};
void (*afterSetup401)(int) noexcept{};
bool __cdecl Excluded(int renderList,uintptr_t entity,uint32_t type) noexcept {
 if(excludedHook.ccall<bool>(renderList,entity,type))return true;
 if(!enabled.load(std::memory_order_acquire)||!addonActive.load(std::memory_order_acquire))return false;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 return OwnHeadlightCaster::Exclude(entity,type,true);
}
bool VehicleKey(uint32_t key) noexcept {
 return Liberty20::publishedKeys127.Contains(uint32_t(reinterpret_cast<uintptr_t>(Liberty20::keyStorage)),key)||TailLight20::Contains(key);
}
bool KnownKey(uint32_t key) noexcept {
 return VehicleKey(key)||ModelLightShadow20::registry.Contains(key)||NativeProjection66::OwnKey(key);
}
uintptr_t __cdecl Owner(uint32_t key) noexcept {
 const ModelEffectObserver::LastErrorScope error;
 const fusionfix::shadows::FloatingPointState fp;
 if(!enabled.load(std::memory_order_acquire)||!addonActive.load(std::memory_order_acquire)||!KnownKey(key))return ownerHook.ccall<uintptr_t>(key);
 // An issued private ID remains private after retirement. Never let the native
 // 600-frame entity-address cache reinterpret a stale private ID or cache 0.
 if(GetCurrentThreadId()!=ownerThread||!CShadows::pFrameCounter){++refused;return 0;}
 if(!ModelLightShadow20::registry.Contains(key))return 0;
 const auto value=ModelLightShadow20::CurrentOwner396(key,*CShadows::pFrameCounter);
 if(value)++fixtureOwners;else ++refused;return value;
}
// SEH leaves contain no C++ lifetime objects and make no memory permission
// changes. The immediately preceding upstream setup has written this record.
bool ReadSlot(int slot,uint32_t* key) noexcept {
 __try {
  using Enabled=bool(__cdecl*)(int);using Key=uint32_t(__cdecl*)(int);
  if(slot<=0||slot>=int(fusion_owner396::LiveSlots)||!reinterpret_cast<Enabled>(ff+bindings.slotEnabled)(slot))return false;
  *key=reinterpret_cast<Key>(ff+bindings.slotKey)(slot);return *key!=0;
 }__except(EXCEPTION_EXECUTE_HANDLER){return false;}
}
bool ReplaceRecord(uintptr_t address,const fusion_owner396::Exclusions* before,const fusion_owner396::Exclusions* after) noexcept {
 __try {
  if(std::memcmp(reinterpret_cast<const void*>(address),before,sizeof(*before)))return false;
  std::memcpy(reinterpret_cast<void*>(address),after,sizeof(*after));return true;
 }__except(EXCEPTION_EXECUTE_HANDLER){return false;}
}
void __cdecl SetUp(int renderList,int slot) noexcept {
 setupHook.ccall<void>(renderList,slot);
 if(enabled.load(std::memory_order_acquire)&&afterSetup401)afterSetup401(slot);
 if(!enabled.load(std::memory_order_acquire)||!addonActive.load(std::memory_order_acquire)||GetCurrentThreadId()!=ownerThread||
  renderList<0||renderList>=int(fusion_owner396::RenderLists)||!CShadows::pFrameCounter)return;
 const ModelEffectObserver::LastErrorScope error;
 const fusionfix::shadows::FloatingPointState fp;
 uint32_t key{};if(!ReadSlot(slot,&key)||!VehicleKey(key))return;
 const auto frame=*CShadows::pFrameCounter,owner=uint32_t(LightCasterOwner(key));
 uint32_t offset{},currentKey{};std::array<uint32_t,9> occupants{};
 fusion_owner396::Exclusions before{};
 const auto address=ff+bindings.records+uint32_t(renderList)*sizeof(before);
 if(!owner||!Liberty20::Copy(ff+bindings.occupantsOffsetBinding,&offset,4)||offset<0x100||offset>0x5000||(offset&3)||
  !Liberty20::Copy(uintptr_t(owner)+offset,occupants.data(),sizeof(occupants))||!Liberty20::Copy(address,&before,sizeof(before))||
  !ReadSlot(slot,&currentKey)||currentKey!=key||LightCasterOwner(key)!=owner||*CShadows::pFrameCounter!=frame){++refused;return;}
 auto after=before;
 if(!fusion_owner396::VehicleExclusions(after,frame,slot,key,currentKey,owner,occupants)||!ReplaceRecord(address,&before,&after)){++refused;return;}
 ++vehicleRecords;
}
void PrepareHooks(const pe::Image& image) {
 Require(!prepared&&!ownerHook&&!setupHook,"modern_owner396_already_prepared");
 Require(uintptr_t(image.mappedBase)==ff,"modern_owner396_module_mismatch");
 bindings=fusion_owner396::Discover(image);
 fusion_owner396::ValidateLive(image,bindings,uint32_t(reinterpret_cast<uintptr_t>(CShadows::pFrameCounter)),[](uint32_t at,size_t n){return ReadMemory(at,n);});
 ownerThread=GetCurrentThreadId();
 Prepare(ownerHook,ff+bindings.owner,Owner);Prepare(setupHook,ff+bindings.setup,SetUp);Prepare(excludedHook,ff+bindings.excluded,Excluded);prepared=true;
}
bool Enable(bool managerAndResourcesValidated) noexcept {
 if(!managerAndResourcesValidated||!prepared||GetCurrentThreadId()!=ownerThread)return false;
 if(!ownerHook.enable())return false;
 if(!setupHook.enable()){(void)ownerHook.disable();return false;}
 if(!excludedHook.enable()){(void)setupHook.disable();(void)ownerHook.disable();return false;}
 enabled.store(true,std::memory_order_release);return true;
}
void Close() noexcept {
 enabled.store(false,std::memory_order_release);
 // Trampolines remain resident for any in-flight native calls.
 if(setupHook)(void)setupHook.disable();if(ownerHook)(void)ownerHook.disable();
 if(excludedHook)(void)excludedHook.disable();
}
}
