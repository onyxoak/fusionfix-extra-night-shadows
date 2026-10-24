// GPL-3.0. Current producer witnesses for proxy ranking continuity only.
// Never emits/replays a light or replaces the per-draw complete packet checks.
namespace ProxyEmitter332 {
struct Witness {
 uint32_t family{},key{},frame{},index{},admission{},phase{},modelInfo{},kind{};
 traffic_signal::Identity identity{};
 model_light20::Registry<>::Entry model{};
 std::array<uint8_t,68> ownerPose{};
 std::array<float,16> pose{};
};
bool ModelEntry(uint32_t key,uint32_t frame,model_light20::Registry<>::Entry& out) noexcept {
 out={};if(!ModelLightShadow20::active.load(std::memory_order_acquire)||
  !ModelLightShadow20::registry.Contains(key)||!fixture_record329::TryAcquire(ModelLightShadow20::lock))return false;
 const auto* entry=ModelLightShadow20::registry.Lookup(key);
 const bool ok=entry&&entry->active&&entry->key==key&&entry->lastFrame==frame;
 if(ok)out=*entry;
 ModelLightShadow20::lock.clear(std::memory_order_release);return ok;
}
bool SameModel(const model_light20::Registry<>::Entry& a,const model_light20::Registry<>::Entry& b) noexcept {
 return a.active&&b.active&&a.id==b.id&&a.ordinal==b.ordinal&&a.descriptor==b.descriptor&&
  a.modelInfo==b.modelInfo&&a.lastFrame==b.lastFrame&&a.key==b.key&&a.bytes==b.bytes;
}
bool TrafficState(const Witness& w) noexcept {
 if(!TrafficSignal::enabled.load(std::memory_order_acquire)||TrafficSignal::fatal.load(std::memory_order_acquire)||
    !TrafficSignal::promotionRequested.load(std::memory_order_acquire)||TrafficSignal::KeyIndex(w.key)!=w.index||
    w.index>=TrafficSignal::snapshots.size())return false;
 const auto& s=TrafficSignal::snapshots[w.index];
 return s.state.load(std::memory_order_acquire)==1&&s.owner.load(std::memory_order_acquire)==w.identity.owner&&
  s.pool.load(std::memory_order_acquire)==w.identity.pool&&s.phase.load(std::memory_order_acquire)==w.phase&&
  s.lastAdmission.load(std::memory_order_acquire)==w.admission&&w.frame-w.admission<=2u;
}
bool Fresh(const Witness& w) noexcept {
 if(!w.family||w.frame!=ModelEffectObserver::Frame()||!addonActive.load(std::memory_order_acquire))return false;
 TrafficSignal::Match match{};std::array<uint8_t,0x6c> descriptor{};std::array<float,16> pose{};
 bool copied=false;
 if(w.family==1){
  model_light20::Registry<>::Entry entry{};
  if(!ModelEntry(w.key,w.frame,entry)||!SameModel(entry,w.model)||
     !TrafficSignal::MatchOwnerWithDescriptor48(w.identity.owner,match,w.model.descriptor,descriptor.data(),descriptor.size(),copied)||
     !copied||descriptor!=w.model.bytes)return false;
 }else if(w.family==2){
  if(!TrafficState(w)||!TrafficSignal::MatchOwner(w.identity.owner,match))return false;
 }else return false;
 if(match.identity!=w.identity||match.kind!=w.kind||match.modelInfo!=w.modelInfo||
    ((w.kind==2||w.kind==3)&&match.ownerPose109!=w.ownerPose)||
    !FixtureShadow244::Pose(w.identity.owner,pose)||pose!=w.pose)return false;
 // A free/retire/replacement during the owner read cannot grant continuity.
 if(w.family==1){model_light20::Registry<>::Entry entry{};if(!ModelEntry(w.key,w.frame,entry)||!SameModel(entry,w.model))return false;}
 else if(!TrafficState(w))return false;
 return w.frame==ModelEffectObserver::Frame();
}
bool Bind(const rage::CLightSource& light,uint32_t frame,Witness& out) noexcept {
 out={};const auto key=uint32_t(light.mCastShadows);
 if(!key||!addonActive.load(std::memory_order_acquire)||frame!=ModelEffectObserver::Frame())return false;
 Witness next{};next.key=key;next.frame=frame;TrafficSignal::Match match{};
 if(ModelLightShadow20::registry.Contains(key)){
  if(!ModelEntry(key,frame,next.model))return false;
  next.family=1;next.identity=next.model.id;
  bool copied=false;std::array<uint8_t,0x6c> descriptor{};
  if(!TrafficSignal::MatchOwnerWithDescriptor48(next.identity.owner,match,next.model.descriptor,descriptor.data(),descriptor.size(),copied)||
     !copied||descriptor!=next.model.bytes||match.identity!=next.identity||match.modelInfo!=next.model.modelInfo)return false;
 }else {
  next.index=TrafficSignal::KeyIndex(key);
  if(next.index==UINT32_MAX||next.index>=TrafficSignal::snapshots.size()||
     !traffic_signal::StoredPrivateTraffic(uint32_t(light.mType),light.mFlags,key,key))return false;
  const auto& state=TrafficSignal::snapshots[next.index];
  next.family=2;next.identity.owner=state.owner.load(std::memory_order_acquire);next.identity.pool=state.pool.load(std::memory_order_acquire);
  next.admission=state.lastAdmission.load(std::memory_order_acquire);next.phase=state.phase.load(std::memory_order_acquire);
  if(next.phase>2||!TrafficState(next)||!TrafficSignal::MatchOwner(next.identity.owner,match)||
     match.identity.owner!=next.identity.owner||match.identity.pool!=next.identity.pool)return false;
  next.identity=match.identity;
 }
 next.kind=match.kind;next.modelInfo=match.modelInfo;next.ownerPose=match.ownerPose109;
 if(!FixtureShadow244::Pose(next.identity.owner,next.pose))return false;
 if(next.family==1){model_light20::Registry<>::Entry entry{};if(!ModelEntry(key,frame,entry)||!SameModel(entry,next.model))return false;}
 else if(!TrafficState(next))return false;
 if(frame!=ModelEffectObserver::Frame())return false;
 out=next;return true;
}
}
