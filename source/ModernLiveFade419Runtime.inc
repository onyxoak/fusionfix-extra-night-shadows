// A live overlay includes its cached scenery. Native handover progress must
// continue, but must not fade that still-valid scenery in and out. Only freshly owned
// uncontested model caches with the complete supplemental receiver qualify.
#include "FusionLiveFade419.hpp"
#include "ModernFadeMailbox420.hpp"
namespace ModernLiveFade419 {
SafetyHookInline hook;
fusion_live419::Bindings bindings;
bool prepared{};std::atomic<bool> enabled{false};
std::atomic<uint32_t> applied{},foreign{},refused{};
struct Publication420 {
 uint32_t frame{},cache{};uint64_t epoch{};
 model_light20::Registry<>::Lifetime389 lifetime{};
 std::array<modern_cache413::Protected,16> entries{};
 std::array<ModernCache413::SourceProof444,16> proofs444{};
};
modern_fade420::Mailbox<Publication420> mailbox420;
std::atomic<uint32_t> publications420{},missed420{},stale420{};
void Publish420() noexcept {
 if(modern_native450::Enabled())return;
 if(!enabled.load(std::memory_order_acquire)||GetCurrentThreadId()!=ModernOwners396::ownerThread)return;
 Publication420 next{};
 if(!bExtraNightShadows||!ModernCache413::prepared||!ModernAtlas397::metadataAdmitted||!CShadows::pFrameCounter||
    ModernCache413::resourceEpoch!=ModernAtlas397::resourceEpoch){(void)mailbox420.Publish(next);return;}
 next.frame=*CShadows::pFrameCounter;next.epoch=ModernAtlas397::resourceEpoch;next.cache=ModernAtlas397::snapshot.cacheAddress;
 next.lifetime=ModelLightShadow20::registry.BeginLifetime389();
 const auto& table=ModernCache413::Table();
 if(!next.lifetime.valid||ModernCache413::policy.frame!=next.frame||table.frame!=next.frame||
    (*reinterpret_cast<const bool*>(ff+ModernCache413::bindings.haveCut)&&uint32_t(next.frame-*reinterpret_cast<const uint32_t*>(ff+ModernCache413::bindings.cutFrame))<=1)){
  (void)mailbox420.Publish(Publication420{});return;
 }
 for(const auto& p:ModernCache413::policy.protectedEntries)if(p.key){
  const int at=ModernCache413::Find(table,p.key);
  if(at<0||table.cache[at]!=p.index||!table.staticGeometry[at]||!table.dynamic[at]||
     !std::isfinite(table.waiting)||!std::isfinite(table.values[at])||table.values[at]<0||table.waiting<table.values[at]||
     !ModernCache413::CacheKey(p.index,p.key)||ModernCache413::sourceProofs444[size_t(p.index)].key!=p.key||
     !ModernCache413::CurrentOwner444(ModernCache413::sourceProofs444[size_t(p.index)],next.frame))continue;
  auto entry=p;entry.fade=std::max(entry.fade,modern_cache413::DistanceFade(table.values[at]));
  if(std::isfinite(entry.fade)&&entry.fade>=0&&entry.fade<=1){next.entries[size_t(p.index)]=entry;next.proofs444[size_t(p.index)]=ModernCache413::sourceProofs444[size_t(p.index)];}
 }
 if(!ModelLightShadow20::registry.Current389(next.lifetime)||*CShadows::pFrameCounter!=next.frame)next={};
 if(mailbox420.Publish(next))++publications420;else ++missed420;
}
bool Apply(int slot) noexcept {
 if(modern_native450::Enabled())return false;
 if(slot<1||slot>7||!CShadows::pFrameCounter||
    !VehicleBoxes216::active.load(std::memory_order_acquire)||!ProxyShadows278::active.load(std::memory_order_acquire))return false;
 const auto frame=*CShadows::pFrameCounter;
 Publication420 published{};
 if(!mailbox420.Read(published)){++missed420;return false;}
 if(!published.cache||published.frame!=frame||published.epoch!=VehicleBoxes216::atlasResourceEpoch317.load(std::memory_order_acquire)||
    !ModelLightShadow20::registry.Current389(published.lifetime)){++stale420;return false;}
 uint32_t bankPointer{},copies{},bank{};
 if(!Liberty20::Copy(ff+bindings.bankBinding,&bankPointer,4)||bankPointer!=game+vehicle_map317::ReadBankRva||
    !Liberty20::Copy(ff+bindings.copiesBinding,&copies,4)||copies!=game+vehicle_map317::DeferredRowsRva||
    !Liberty20::Copy(bankPointer,&bank,4)||bank>1)return false;
 const auto address=uintptr_t(copies)+bank*0x880+uint32_t(slot)*vehicle_map317::MapStride;
 std::array<uint8_t,vehicle_map317::MapStride> row{};
 vehicle_map317::Projection projection{};modern_map398::Geometry geometry{};
 if(!Liberty20::Copy(address,row.data(),row.size())||!vehicle_map317::DecodeMap(row,projection)||
    !modern_map398::Decode(row,geometry)||geometry.type!=0)return false;
 const auto key=projection.key;const auto index=std::bit_cast<int32_t>(projection.cache);
 if(index<0||index>=16)return false;
 const auto& entry=published.entries[size_t(index)];
 if(entry.key!=key||entry.index!=index||!std::isfinite(entry.fade)||entry.fade<0||entry.fade>1||published.proofs444[size_t(index)].key!=key||!ModernCache413::PublishedOwner444(published.proofs444[size_t(index)]))return false;
 const auto cacheKey=[&]() noexcept {
  uint32_t cache{},owner{},actual{};
  return Liberty20::Copy(ff+ModernAtlas397::bindings.cache,&cache,4)&&cache==published.cache&&
    Liberty20::Copy(uintptr_t(cache)+uint32_t(index)*0x100+0xe0,&actual,4)&&actual==key&&
    Liberty20::Copy(ff+ModernCache413::bindings.owners+uint32_t(index)*4,&owner,4)&&owner==key;
 };
 if(!cacheKey())return false;
 const float fade=entry.fade;
 float original{};
 if(!Liberty20::Copy(ff+bindings.slotFades+uint32_t(slot)*4,&original,4)||!std::isfinite(original)||original<0||original>1||original==fade)return false;
 auto* device=VehicleBoxes216::Device();if(!device)return false;
 // Recheck the current copied map, cache, frame and owner lifetime before the
 // draw-local upload. No slot/cache record or internal fade state is changed.
 std::array<uint8_t,vehicle_map317::MapStride> again{};vehicle_map317::Projection finalProjection{};modern_map398::Geometry finalGeometry{};uint32_t finalBank{};
 if(!Liberty20::Copy(address,again.data(),again.size())||!vehicle_map317::DecodeMap(again,finalProjection)||finalProjection!=projection||
    !modern_map398::Decode(again,finalGeometry)||finalGeometry!=geometry||!Liberty20::Copy(bankPointer,&finalBank,4)||finalBank!=bank||
    !cacheKey()||*CShadows::pFrameCounter!=frame||published.epoch!=VehicleBoxes216::atlasResourceEpoch317.load(std::memory_order_acquire)||
    !ModelLightShadow20::registry.Current389(published.lifetime)||published.proofs444[size_t(index)].key!=key||!ModernCache413::PublishedOwner444(published.proofs444[size_t(index)]))return false;
 // The exact upstream callback writes Y=0 for this validated warped copied
 // row and Z=W=0. Keep that contract while changing only its published fade.
 const float constant[4]{fade,0.f,0.f,0.f};
 if(FAILED(device->SetPixelShaderConstantF(205,constant,1))){++refused;return false;}
 ++applied;return true;
}
void __cdecl Consume(SafetyHookContext& regs){
 // This is FusionFix's SafetyHook callback ABI, not void(int shadow). Its
 // original ESP+4 supplies the current lighting shadow index.
 hook.ccall<void>(&regs);
 if(!enabled.load(std::memory_order_acquire)||!addonActive.load(std::memory_order_acquire))return;
 if(GetCurrentThreadId()!=ModernOwners396::ownerThread)++foreign;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 int slot{};if(regs.esp<=UINT32_MAX-8&&Liberty20::Copy(uintptr_t(regs.esp)+4,&slot,4))(void)Apply(slot);
}
void PrepareHooks(const pe::Image& image){
 static_assert(offsetof(SafetyHookContext,esp)==0xa0);
 Require(!prepared&&!hook&&ModernCache413::prepared,"modern_live419_preparation_order");
 fusion_cache413::ValidateLive(image,ModernCache413::bindings,[](uint32_t at,size_t n){return ReadMemory(at,n);});
 bindings=fusion_live419::Discover(image,ModernCache413::bindings);
 Prepare(hook,ff+ModernCache413::bindings.consumer,Consume);prepared=true;
}
bool Enable(bool completeReceiver) noexcept {
 if(!completeReceiver||!prepared||!hook||!ModernAtlas397::metadataAdmitted||GetCurrentThreadId()!=ModernOwners396::ownerThread||!hook.enable())return false;
 enabled.store(true,std::memory_order_release);return true;
}
void Close() noexcept {enabled.store(false,std::memory_order_release);if(hook)(void)hook.disable();}
}
