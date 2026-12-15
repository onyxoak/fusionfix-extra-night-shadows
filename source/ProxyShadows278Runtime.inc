// GPL-3.0. MrBulkinAleksey proxy shapes, integrated with the retained native
// light/fixture/car paths. No native pool writes, textures or additional passes.
#include "core/ShadowCpuProfile29.hpp"
namespace ProxyShadows278 {
// Optional post-draw client; set only during startup, before preparation.
bool postDrawOnly388=false;
bool requested=false,prepared=false,completeReceiver418=false;
std::atomic<bool> active{false};
SafetyHookMid postDraw;
bool postEnabled=false,postPrepared372=false;
bool PostPrepared372() noexcept {return postPrepared372;}
proxy278::Inputs inputs{};
proxy278::Settings settings{};
struct Cell {std::atomic_flag busy=ATOMIC_FLAG_INIT;proxy278::Snapshot value{};};
std::array<Cell,8> snapshots{};
unsigned nextSnapshot{};uint32_t sequence{};
std::atomic<uint32_t> captureOwner{},renderOwner{};
thread_local proxy278::Snapshot current{};
thread_local proxy278::Selector selector{};
thread_local uint32_t copiedFrame=UINT32_MAX;
thread_local bool busy=false,markerPending=false;
thread_local IDirect3DDevice9* pendingDevice=nullptr;
std::atomic<uint32_t> captures{},draws{},clears{},refused{},matched{},unmatched{};
bool Read(uint64_t at,void* out,size_t size) noexcept {
 return proxy278::Range(at,size)&&Liberty20::Copy(uintptr_t(at),out,size);
}
template<class T> bool Copy(uint64_t at,T& value) noexcept {return Read(at,&value,sizeof(value));}
bool Frame(uint32_t& out) noexcept {return CShadows::pFrameCounter&&Copy(uintptr_t(CShadows::pFrameCounter),out);}
bool Clear(IDirect3DDevice9* device) noexcept {
 const float zero[4]{};
 if(!device||FAILED(device->SetPixelShaderConstantF(180,zero,1))){++refused;return false;}
 markerPending=false;pendingDevice=nullptr;++clears;return true;
}
// Included with the actual Clear/AfterDraw callbacks in isolated fixtures.
void(*postDrawObserver388)()noexcept{};
void Capture(SafetyHookContext&) noexcept {
 const shadow_cpu29::Scope cpu443(shadow_cpu29::Phase::ProxyCapture443);
 if(!active.load(std::memory_order_acquire)||!addonActive.load(std::memory_order_acquire)||
    !PlayerShadowAllocation::Enabled()||!bExtraNightShadows||!VehicleBoxes216::builtList)return;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 const auto thread=GetCurrentThreadId();auto expected=uint32_t(0);
 if(!captureOwner.load(std::memory_order_acquire))captureOwner.compare_exchange_strong(expected,thread);
 if(captureOwner.load(std::memory_order_acquire)!=thread){++refused;return;}
 const auto player=CPlayer::getLocalPlayerPed?CPlayer::getLocalPlayerPed():0;
 const traffic_signal::fresh_page::Operation44 pages278(32);const immediate_region33::Scope regions278;
 auto& cell=snapshots[nextSnapshot++%snapshots.size()];if(cell.busy.test_and_set(std::memory_order_acquire))return;
 struct Release {Cell& cell;~Release(){cell.busy.clear(std::memory_order_release);}}release{cell};
 auto& next=cell.value;next={};next.tick=GetTickCount();next.sequence=++sequence;if(!next.sequence)next.sequence=++sequence;
 if(!Frame(next.frame)||!Copy(uintptr_t(VehicleBoxes216::builtList),next.list)||!next.list||
    !player||!VehicleBoxes216::Position(player,next.focus)||
    !proxy278::CaptureEntities(Read,inputs,next,settings)){next.list=0;++refused;return;}
 // A ped seated inside a copied, generation-checked fallback car must not
 // add a standing capsule through that car. The handover owner calls us after
 // its independent car capture; an empty car list never skips proxy capture.
 thread_local VehicleBoxes216::Snapshot ridingCars278{};bool foundCars=false;uint32_t newestCarSequence{};
 for(auto& carCell:VehicleBoxes216::snapshots){
  if(carCell.busy.test_and_set(std::memory_order_acquire))continue;
  const auto& cars=carCell.value;
  if(cars.list==next.list&&cars.frame==next.frame&&cars.count<=cars.cars.size()&&next.tick-cars.tick<150u&&
     (!foundCars||int32_t(cars.sequence-newestCarSequence)>0)){
   ridingCars278=cars;newestCarSequence=cars.sequence;foundCars=true;
  }
  carCell.busy.clear(std::memory_order_release);
 }
 if(foundCars){
   for(unsigned p=0;p<next.pedCount;){bool inside=false;
    for(unsigned n=0;n<ridingCars278.count;++n){const auto& car=ridingCars278.cars[n];
     if(proxy278::InsideFreshCar305(car,next.peds[p].position,[](const auto& candidate) noexcept {
       return VehicleBoxes216::Validate(candidate,candidate.owner,2);
     })){inside=true;break;}
    }
    if(inside)next.peds[p]=next.peds[--next.pedCount];else ++p;
   }
 }
 uint32_t frame{},list{};
 if(!Frame(frame)||frame!=next.frame||!Copy(uintptr_t(VehicleBoxes216::builtList),list)||list!=next.list||
    !active.load(std::memory_order_acquire)||!addonActive.load(std::memory_order_acquire)){next={};++refused;return;}
 ++captures;
}
bool CurrentSnapshot(uint32_t frame,uint32_t now) noexcept {
 uint32_t list{};if(!VehicleBoxes216::drawnList||!Copy(uintptr_t(VehicleBoxes216::drawnList),list)||!list)return false;
 if(copiedFrame!=frame||current.list!=list||!proxy278::Usable(current,list,frame,now)){
  uint32_t best=0;bool found=false;
  for(auto& cell:snapshots){if(cell.busy.test_and_set(std::memory_order_acquire))continue;
   const auto& candidate=cell.value;
   if(proxy278::Usable(candidate,list,frame,now)&&(!found||int32_t(candidate.sequence-best)>0)){
    current=candidate;best=candidate.sequence;found=true;
   }
   cell.busy.clear(std::memory_order_release);
  }
  copiedFrame=frame;if(!found){current={};++unmatched;return false;}++matched;
 }
 return proxy278::Usable(current,list,frame,now);
}
bool Fixture(uint32_t key,uint32_t frame,FixtureShadow244::Record& record) noexcept {
 record={};if(!key||!FixtureShadow244::requested||!fixture_record329::TryAcquire(FixtureShadow244::lock))return false;
 if(const auto* entry=FixtureShadow244::Find259(key,frame))record=*entry;
 FixtureShadow244::lock.clear(std::memory_order_release);
 return record.owner&&record.frame==frame&&record.key==key&&FixtureShadow244::Fresh(record);
}
bool SelectedFresh(const proxy278::Selection& selected) noexcept {
 bool valid=true;
 for(unsigned i=0;i<selected.propCount;++i){auto& prop=current.props[selected.props[i]];
  if(!proxy278::ValidateIdentity(Read,inputs.object,true,prop.id)){prop.id={};valid=false;}}
 for(unsigned i=0;i<selected.pedCount;++i){auto& ped=current.peds[selected.peds[i]];
  if(!proxy278::ValidateIdentity(Read,inputs.ped,false,ped.id)){ped.id={};valid=false;}}
 return valid;
}
bool ContextFresh(uint32_t frame,const rage::CLightSource& light,uint64_t address,uint32_t now) noexcept {
 uint32_t againFrame{},list{};rage::CLightSource again{};
 return active.load(std::memory_order_acquire)&&addonActive.load(std::memory_order_acquire)&&
  PlayerShadowAllocation::Enabled()&&bExtraNightShadows&&Frame(againFrame)&&againFrame==frame&&
  VehicleBoxes216::drawnList&&Copy(uintptr_t(VehicleBoxes216::drawnList),list)&&
  proxy278::Usable(current,list,frame,now)&&Copy(address,again)&&!std::memcmp(&again,&light,sizeof(light));
}
void Lookup(SafetyHookContext& regs) noexcept {
 const shadow_cpu29::Scope cpu443(shadow_cpu29::Phase::ProxyLookup443);
 // Capture-only record of what the fallback supplied to each tracked receiver.
 struct LookupTrace437 {
  uint32_t key{},frame{},tick{};
  int stage{},snapshotAge{-1},selection{},carMarker{};
  uint32_t payload{};
  ~LookupTrace437() noexcept {
   if(key)ShadowTrace34::Emit({437,frame,tick,key,stage,snapshotAge,selection,carMarker,
                              float(payload&0xffffu),float(payload>>16),0,0});
  }
  void Ready(const proxy278::Upload& output) noexcept {
   if(!key)return;
   uint32_t hash=2166136261u;
   for(const auto& row:output.rows)for(float value:row)hash=(hash^std::bit_cast<uint32_t>(value))*16777619u;
   payload=hash;
  }
 };
 if(!active.load(std::memory_order_acquire))return;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 auto* device=VehicleBoxes216::Device();if(!device){++refused;return;}
 // Clear before every remaining gate, including Off, owner and recursion.
 if(!Clear(device))return;
 if(busy)return;busy=true;struct Leave {~Leave(){busy=false;}}leave;
 const auto thread=GetCurrentThreadId();auto expected=uint32_t(0);
 if(!renderOwner.load(std::memory_order_acquire))renderOwner.compare_exchange_strong(expected,thread);
 if(renderOwner.load(std::memory_order_acquire)!=thread){++refused;return;}
 if(!addonActive.load(std::memory_order_acquire)||!PlayerShadowAllocation::Enabled()||!bExtraNightShadows||
    regs.edi<0x10028||uint64_t(regs.edi)-0x28+sizeof(rage::CLightSource)>0x100000000ull)return;
 uint32_t frame{};rage::CLightSource light{};const uint64_t address=uint64_t(regs.edi)-0x28;
 FixtureShadow244::Record fixture{};bool fixtureKnown=false;
 ProxyEmitter332::Witness emitter332{};
 LookupTrace437 trace;
 proxy278::Light numeric{};
 std::array<proxy278::Plane,5> planes{};
 unsigned planeCount=0;
 uint32_t now{};
 {
 const traffic_signal::fresh_page::Operation44 pages278(32);const immediate_region33::Scope regions278;
 if(!Frame(frame)||!Copy(address,light)||(light.mType!=rage::LT_POINT&&light.mType!=rage::LT_SPOT)||
    !std::isfinite(light.mIntensity)||light.mIntensity<=0)return;
 now=GetTickCount();
 // Opt-in evidence from the actual deferred light callback. High-mounted
 // point lights remain observable if their key or eligibility changes; a
 // partial asynchronous source-bank sample cannot establish their absence.
 if(CaptureDiagnostic44::sampleSources.load(std::memory_order_relaxed)&&
    (ShadowTrace34::Tracked(uint32_t(light.mCastShadows))||
     (light.mType==rage::LT_POINT&&light.mPosition.z>30.f))){
  if(light.mCastShadows)ShadowTrace34::Track(uint32_t(light.mCastShadows));
  ShadowTrace34::Emit({444,frame,now,uint32_t(light.mCastShadows),int(light.mType),int(light.mFlags),light.mShadowCacheIndex,0,
                      light.mPosition.x,light.mPosition.y,light.mPosition.z,light.mRadius});
  static_assert(offsetof(rage::CLightSource,mIntensity)==0x40);
  std::array<float,4> colour443{};
  std::memcpy(colour443.data(),reinterpret_cast<const uint8_t*>(&light)+0x30,sizeof(colour443));
  ShadowTrace34::Emit({445,frame,now,uint32_t(light.mCastShadows),int(light.mType),int(light.mFlags),light.mShadowCacheIndex,0,
                      colour443[0],colour443[1],colour443[2],light.mIntensity});
 }
 if(CaptureDiagnostic44::sampleSources.load(std::memory_order_relaxed)&&ShadowTrace34::Tracked(uint32_t(light.mCastShadows))){
  trace.key=uint32_t(light.mCastShadows);trace.frame=frame;trace.tick=now;
  trace.carMarker=VehicleBoxes216::markerPending372;
 }
 if(!CurrentSnapshot(frame,now))return;
 if(trace.key){trace.stage=1;trace.snapshotAge=int(frame-current.frame);}
 numeric.position={light.mPosition.x,light.mPosition.y,light.mPosition.z};numeric.direction={light.mDirection.x,light.mDirection.y,light.mDirection.z};
 numeric.radius=light.mRadius;numeric.outer=light.mOuterConeAngle;numeric.key=uint32_t(light.mCastShadows);
 numeric.flags=light.mFlags;numeric.type=uint32_t(light.mType);numeric.mapped=VehicleBoxes216::Mapped(light);numeric.cached=light.mShadowCacheIndex>=0;
 static_assert(sizeof(numeric.source.packet)==sizeof(light));std::memcpy(numeric.source.packet.data(),&light,sizeof(light));
 static_assert(offsetof(rage::CLightSource,mShadowCacheIndex)==25*sizeof(uint32_t));
 if(Fixture(numeric.key,frame,fixture)){
  fixtureKnown=numeric.fixtureKnown=true;numeric.fixturePose=fixture.pose;numeric.fixtureModel=fixture.modelIndex;
  const auto& id=fixture.identity;numeric.source.issuer={id.owner,id.slot,id.reference,id.pool,id.model,id.storage,id.flags,0,0};
 }
 // Existing lookup already accepts all native point/spot families. Attach
 // current environmental/traffic producer identity for ranking continuity;
 // activation, photometry and full packet validation remain per draw.
 if(!fixtureKnown&&ProxyEmitter332::Bind(light,frame,emitter332)){
  const auto& id=emitter332.identity;
  numeric.source.issuer={id.owner,id.slot,id.reference,id.pool,id.model,id.storage,id.flags,0,0};
 }
 if(numeric.mapped&&(numeric.flags&0x100u)){
  // This family selects no prop or ped proxy. Run the ordinary empty
  // transition so mapped->unmapped source retention stays exactly unchanged.
  (void)selector.Select(numeric,{}, {},current.focus,{},now,settings);
  return;
 }
 const auto view=PlayerShadowAllocation::ReadGameplayView();
 if(view.valid)planeCount=proxy278::Planes(view.view,view.projection,planes);
 }
 for(;;){
  proxy278::Selection selected{};
  proxy278::Upload output{};
  {
   const traffic_signal::fresh_page::Operation44 pages278(32);const immediate_region33::Scope regions278;
   // A recycled caster can be replaced by another current caster from this
   // draw list. Never truncate a prop or carry forward an older upload.
   bool fresh=false;
   for(unsigned attempt=0;attempt<=current.propCount+current.pedCount;++attempt){
    selected=selector.Select(numeric,std::span(current.props.data(),current.propCount),
                             std::span(current.peds.data(),current.pedCount),current.focus,
                             std::span(planes.data(),planeCount),now,settings);
    if(SelectedFresh(selected)){fresh=true;break;}
   }
   if(trace.key){trace.stage=2;trace.selection=int(selected.pedCount*256u+selected.shapeCount);}
   if(!fresh||(!selected.pedCount&&!selected.shapeCount))return;
   if(trace.key)trace.stage=6;
   if(!proxy278::MakeUpload(current,selected,settings,VehicleBoxes216::proxyAuxiliary278,output)||
      !ContextFresh(frame,light,address,GetTickCount())||(fixtureKnown&&!FixtureShadow244::Fresh(fixture)))return;
  }
  // The marker stays clear during the upload and the following verification.
  if(trace.key)trace.stage=7;
  if(FAILED(device->SetPixelShaderConstantF(151,output.rows[0].data(),29))){(void)Clear(device);++refused;return;}
  {
   const traffic_signal::fresh_page::Operation44 pages278(32);const immediate_region33::Scope regions278;
   if(trace.key)trace.stage=8;
   if(!SelectedFresh(selected)||!ContextFresh(frame,light,address,GetTickCount())||
      (fixtureKnown&&!FixtureShadow244::Fresh(fixture)))return;
   if(emitter332.family&&!ProxyEmitter332::Fresh(emitter332)){
    // Issuer validation grants a ranking bonus only. If it changes after
    // selection, discard that selection and rank the current packet again
    // without an issuer history. All draw and caster validation still runs.
    emitter332={};
    numeric.source.issuer={};
    if(trace.key)trace.carMarker|=2;
    continue;
   }
  }
  if(trace.key){trace.stage=4;trace.Ready(output);}
  markerPending=true;pendingDevice=device;
  if(FAILED(device->SetPixelShaderConstantF(180,output.marker.data(),1))){(void)Clear(device);++refused;return;}
  if(trace.key)trace.stage=5;
  ++draws;
  return;
 }
}
void AfterDraw(SafetyHookContext&) noexcept {
 if(postDrawObserver388)postDrawObserver388();
 if(!markerPending&&!VehicleBoxes216::markerPending372)return;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 auto* device=VehicleBoxes216::Device();
 VehicleBoxes216::AfterDraw372(device);
 if(markerPending){if(device&&device==pendingDevice)(void)Clear(device);else ++refused;}
}
void PrepareHooks() noexcept {
 if(!requested&&!VehicleBoxes216::requested&&!postDrawOnly388)return;
 try {
  Require(ConsumerShadow75::prepared&&original,"proxy278_consumer_or_image_missing");
  const auto live=ReadMemory(game+proxy_input278::PostDrawRva,proxy_input278::PostDraw.size());
  Require(std::equal(live.begin(),live.end(),proxy_input278::PostDraw.begin())&&
          OriginalCall(proxy_input278::PostDrawRva+3)==game+0x6d1850,"proxy278_post_draw_changed");
  Prepare(postDraw,game+proxy_input278::PostDrawRva,AfterDraw);
  Require(postDraw.original_bytes().size()==proxy_input278::PostDraw.size(),"proxy278_post_draw_span");
  postPrepared372=true;
  if(!requested)return;

  const auto shader=pe::ModulePath(GetModuleHandleW(nullptr)).parent_path()/L"update/common/shaders/win32_30/deferred_lighting.fxc";
  const auto shaderHash402=pe::Hash(pe::Read(shader));
  completeReceiver418=box_shader216::CompleteModernReceiver(shaderHash402);
  Require(box_shader216::SupportsProxy(shaderHash402),"proxy278_exact_paired_shader_missing");
  if(box_shader216::Modern402(shaderHash402)){
   auto* device=VehicleBoxes216::Device();D3DCAPS9 caps{};
   Require(device&&SUCCEEDED(device->GetDeviceCaps(&caps))&&caps.PixelShaderVersion>=D3DPS_VERSION(3,0)&&caps.MaxPixelShader30InstructionSlots>=box_shader216::ModernInstructionSlots418(shaderHash402),"modern402_receiver_device_caps_insufficient");
  }
  std::vector<proxy_input278::Region> regions;
  for(const auto& section:original->sections)regions.push_back({section.VirtualAddress,section.Misc.VirtualSize,section.Characteristics});
  const auto binding=proxy_input278::Discover(original->bytes,uint32_t(game),regions);
  Require(bool(binding)&&proxy_input278::Live(original->bytes,uint32_t(game),binding,Read),"proxy278_pool_or_model_instructions_changed");
  Require(pole_mode141::Validate(original->bytes,uint32_t(game),Read),"proxy278_native_map_filter_changed");
  inputs=binding.input;
  prepared=true;
 }catch(const std::exception& e){prepared=false;Event(1,"PROXY278_REFUSED",e.what());}
 catch(...){prepared=false;Event(1,"PROXY278_REFUSED","unknown_prepare_failure");}
}
void Disable() noexcept {
 active=false;prepared=false;
 // Keep an already enabled post-draw cleanup boundary for an in-flight draw.
 // It reads no pools and does no work unless this thread published a marker.
 // The ASI and trampoline allocations already have process lifetime.
 if(!postEnabled&&postDraw)(void)postDraw.disable();
}
bool EnablePostDraw372() noexcept {
 if(postEnabled)return true;
 if(!postPrepared372||!ConsumerShadow75::active.load())return false;
 if(!postDraw.enable())return false;
 postEnabled=true;return true;
}
void Enable() noexcept {
 if(!requested||!prepared||!ConsumerShadow75::active.load()||!VehicleBoxes216::handoverActive278.load())return;
 if(EnablePostDraw372()){
  active=true;
  Event(1,"PROXY278_ACTIVE","paired_shader=1 peds=4 prop_shapes=12 constants_only=1 extra_passes=0 native_filters_preserved=1 visual_fps_pending=1");
 }else {Disable();Event(1,"PROXY278_REFUSED","post_draw_enable_failed");}
}
void Publish() {
 if(!requested)return;static uint32_t last{};const auto now=GetTickCount();if(now-last<5000u)return;last=now;
 Event(1,"PROXY278_COUNTS","active="+std::to_string(active.load())+" captures="+std::to_string(captures.load())+
       " matched="+std::to_string(matched.load())+" unmatched="+std::to_string(unmatched.load())+" draws="+std::to_string(draws.load())+
       " clears="+std::to_string(clears.load())+" refused="+std::to_string(refused.load())+" gpu_visual_fps_unverified=1");
}
}
