// Optional sampling-only adapter; existing375 families remain independent.
namespace HeadlightAtlas388Integration {
bool Read(std::uint32_t address,void*output,std::size_t size) noexcept {
 return headlight_atlas388::Address(address,std::uint32_t(size))&&Liberty20::CopyLocal(address,output,size);
}
std::uint32_t Frame() noexcept {
 std::uint32_t frame{};if(CShadows::pFrameCounter)(void)Liberty20::CopyLocal(reinterpret_cast<std::uintptr_t>(CShadows::pFrameCounter),&frame,4);return frame;
}
bool Issued(std::uint32_t key) noexcept {
 return Liberty20::dualActive.load(std::memory_order_acquire)&&
  Liberty20::publishedKeys127.Contains(std::uint32_t(reinterpret_cast<std::uintptr_t>(Liberty20::keyStorage)),key);
}
bool Package(const char*expected) noexcept {
 try {
  const auto path=pe::ModulePath(GetModuleHandleW(nullptr)).parent_path()/L"update/common/shaders/win32_30/deferred_lighting.fxc";
  return pe::Hash(pe::Read(path))==expected;
 }catch(...){return false;}
}
void Wire() noexcept {
 if(!HeadlightAtlas388::requested)return;
 ConsumerShadow75::lookupObserver388=HeadlightAtlas388::Lookup;
 ConsumerShadow75::gateObserver388=HeadlightAtlas388::Gate;
 ProxyShadows278::postDrawObserver388=HeadlightAtlas388::AfterDraw;
 ProxyShadows278::postDrawOnly388=true;
}
bool Shared() noexcept {
 if(ConsumerShadow75::lookupObserver388!=HeadlightAtlas388::Lookup||ConsumerShadow75::gateObserver388!=HeadlightAtlas388::Gate||
    ProxyShadows278::postDrawObserver388!=HeadlightAtlas388::AfterDraw)return false;
 if(!ConsumerShadow75::prepared||!ProxyShadows278::postPrepared372||
    !ConsumerShadow75::lookupHook||!ConsumerShadow75::gateHook||!ProxyShadows278::postDraw||
    ConsumerShadow75::lookupHook.target_address()!=game+0x6C123C||ConsumerShadow75::lookupHook.original_bytes().size()!=6||
    ConsumerShadow75::gateHook.target_address()!=game+0x6C14AC||ConsumerShadow75::gateHook.original_bytes().size()!=7||
    ProxyShadows278::postDraw.target_address()!=game+0x6C15D3||ProxyShadows278::postDraw.original_bytes().size()!=8)return false;
 if(HeadlightAtlas388::active.load(std::memory_order_acquire))return ConsumerShadow75::active.load(std::memory_order_acquire)&&
  ConsumerShadow75::lookupHook.enabled()&&ConsumerShadow75::gateHook.enabled()&&ProxyShadows278::postDraw.enabled();
 return true;
}
void Prepare() noexcept {
 if(!HeadlightAtlas388::requested)return;
 if(!HeadlightAtlas388::Configure({std::uint32_t(game),Read,Frame,Issued,Package,Shared})||!HeadlightAtlas388::PrepareHooks())
  Event(1,"HEADLIGHT_ATLAS388_REFUSED","optional_sampling_route_unprepared native375_preserved=1");
}
void Enable() noexcept {
 if(!HeadlightAtlas388::requested||!HeadlightAtlas388::prepared||!Liberty20::dualActive.load(std::memory_order_acquire)||
    !ConsumerShadow75::active.load(std::memory_order_acquire)||!ProxyShadows278::EnablePostDraw372()||!HeadlightAtlas388::EnableHooks())return;
 Event(1,"HEADLIGHT_ATLAS388_ACTIVE","sampling_only=1 new_maps=0 geometry_depth_illumination_unchanged=1 visual_fps_unverified=1");
}
} // namespace HeadlightAtlas388Integration
