// Included inside VehicleBoxes216. Owns a guarded read-only map-copy observer.
// The engine's selection -> map construction -> bank copy -> lighting order
// is the stability invariant. No callback changes a native packet/map/budget.
struct Source317 {
 bool valid{};uint32_t index{};uint64_t sourceGeneration{};
 rage::CLightSource packet{};vehicle_map317::Projection projection{};
 // Reserved for a validated modern observer after map construction. The
 // modern activation transaction is not yet installed and publishes no board.
 // Legacy publication keeps its existing packet/map contract unchanged.
 bool modern{};modern_map398::Geometry geometry{};
};
struct Board317 {
 uint64_t selection{},copyGeneration{};uint32_t frame{},tick{},count{};uintptr_t lights{};
 std::array<Source317,7> slots{};
};
std::atomic_flag boardLock317=ATOMIC_FLAG_INIT;
Board317 nativeBoard317;std::array<Board317,2> bankBoards317;
std::atomic<uint64_t> nativeEpoch317{};
// Modern selection identifies packets before native projection construction.
// Keep them pending until the upstream setup phase seals each slot's geometry.
bool modernManager401{};
thread_local uint64_t selectionEpoch401{};
Board317 pendingBoard401;
std::array<std::atomic<uint64_t>,2> bankEpoch317{};
SafetyHookMid mapCopy317;bool mapPrepared317=false;
struct Plan317 {vehicle_handoff317::Plan plan{};uint64_t token{};Source317 source{};uint64_t resourceEpoch{};uint32_t expectedSource{},expectedAtlas{};};
thread_local std::array<Plan317,64> plans317;
thread_local uint64_t nextPlan317{};
std::atomic<uint32_t> selected317{},copied317{},planned317{},rejected317{},consumed317{},projectionRejected317{},bankGenerationRefused317{},nativeEntries317{},prepareVisits317{},nativeRetained317{},bodyExcluded317{},occupantExcluded317{},snapshotRejected317{};
template<class T> std::span<const uint8_t> Bytes317(const T& value) noexcept {
 return {reinterpret_cast<const uint8_t*>(&value),sizeof(value)};
}
bool PacketEqual317(const rage::CLightSource& a,const rage::CLightSource& b) noexcept {
 // Full copied packet including exact type/interior/room; map roomBoolean is
 // deliberately not treated as an exact room or native lifetime certificate.
 return !memcmp(&a,&b,sizeof(a));
}
bool Inputs317(uintptr_t& lights,uint32_t& count,uint32_t& frame) noexcept {
 uint32_t address{};
 if(!CShadows::pFrameCounter||!Copy(uintptr_t(CShadows::pFrameCounter),frame)||
    !Copy(game+fusionfix::shadows::ce::allocation::LightArrayPointerRva,address)||address<0x10000||
    !Copy(game+fusionfix::shadows::ce::allocation::LightCountRva,count)||!count||count>4096||
    uint64_t(address)+uint64_t(count)*sizeof(rage::CLightSource)>UINT32_MAX)return false;
 lights=address;return true;
}
bool NativeProjection317(unsigned slot,vehicle_map317::Projection& out,modern_map398::Geometry* geometry=nullptr) noexcept {
 std::array<uint8_t,vehicle_map317::MapStride> row{};
 return slot>=1&&slot<=7&&Copy(game+vehicle_map317::NativeRowsRva+slot*vehicle_map317::MapStride,row)&&
        vehicle_map317::DecodeMap(row,out)&&(!geometry||modern_map398::Decode(row,*geometry));
}
bool BankProjection317(unsigned bank,unsigned slot,vehicle_map317::Projection& out,modern_map398::Geometry* geometry=nullptr) noexcept {
 std::array<uint8_t,vehicle_map317::MapStride> row{};
 return bank<2&&slot>=1&&slot<=7&&Copy(game+vehicle_map317::DeferredRowsRva+bank*0x880+slot*vehicle_map317::MapStride,row)&&
        vehicle_map317::DecodeMap(row,out)&&(!geometry||modern_map398::Decode(row,*geometry));
}
bool FreshSource317(const Board317& b,const Source317& s,unsigned slot) noexcept {
 uintptr_t lights{};uint32_t count{},frame{};rage::CLightSource packet{};vehicle_map317::Projection projection{};
 modern_map398::Geometry geometry{};
 return b.selection&&s.valid&&Inputs317(lights,count,frame)&&frame==b.frame&&lights==b.lights&&count==b.count&&s.index<count&&
        Copy(lights+uintptr_t(s.index)*sizeof(packet),packet)&&PacketEqual317(packet,s.packet)&&
        NativeProjection317(slot,projection,s.modern?&geometry:nullptr)&&projection==s.projection&&(!s.modern||geometry==s.geometry);
}
void Selected317() noexcept {
 if(!active.load(std::memory_order_acquire)||!addonActive.load(std::memory_order_acquire))return;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 const auto serial=nativeEpoch317.fetch_add(1,std::memory_order_acq_rel)+1;
 // Every native selection attempt invalidates the preceding generation, even
 // a refused/unsupported commit that happens to retain identical map fields.
 if(!PlayerShadowAllocation::Enabled()||!PlayerShadowAllocation::state.committed||
    !PlayerShadowAllocation::publicationEnabled||PlayerShadowAllocation::state.depth!=1)return;
 Board317 next{};next.selection=serial;next.tick=GetTickCount();
 if(!Inputs317(next.lights,next.count,next.frame)||next.frame!=PlayerShadowAllocation::state.frame)return;
 const auto commit320=PlayerShadowAllocation::state.pass.CommittedSelectionFor320(
  reinterpret_cast<const void*>(next.lights),next.count,next.frame);
 if(!commit320)return;
 const auto& selection=PlayerShadowAllocation::state.pass.LastSelection();
 for(unsigned i=0;i<7;++i){if(!(selection.validMask&(1u<<i)))continue;
  const auto& chosen=selection.slots[i];auto& entry=next.slots[i];
  if(chosen.index>=next.count||PlayerShadowAllocation::state.keyMultiplicity.Ambiguous(chosen.index))continue;
  rage::CLightSource after{};vehicle_map317::Projection native{},source{};
  const auto at=next.lights+uintptr_t(chosen.index)*sizeof(entry.packet);
  if(!Copy(at,entry.packet)||uint32_t(entry.packet.mCastShadows)!=chosen.key||
     !vehicle_map317::DecodeSource(Bytes317(entry.packet),source)||!NativeProjection317(i+1,native)||source!=native||
     !Copy(at,after)||!PacketEqual317(entry.packet,after))continue;
  entry.index=chosen.index;entry.sourceGeneration=chosen.generation;entry.projection=source;entry.valid=true;
 }
 uintptr_t lights{};uint32_t count{},frame{};
 if(!Inputs317(lights,count,frame)||lights!=next.lights||count!=next.count||frame!=next.frame||
    PlayerShadowAllocation::state.pass.CommittedSelectionFor320(reinterpret_cast<const void*>(lights),count,frame)!=commit320)return;
 if(boardLock317.test_and_set(std::memory_order_acquire)){++rejected317;return;}
 if(nativeEpoch317.load(std::memory_order_acquire)!=serial){boardLock317.clear(std::memory_order_release);return;}
 nativeBoard317=next;boardLock317.clear(std::memory_order_release);++selected317;
 for(const auto& entry:next.slots)if(entry.valid)++nativeEntries317;
}
void BeginModern401() noexcept {
 if(!modernManager401)return;
 selectionEpoch401=nativeEpoch317.fetch_add(1,std::memory_order_acq_rel)+1;
 if(boardLock317.test_and_set(std::memory_order_acquire)){++rejected317;return;}
 nativeBoard317={};pendingBoard401={};boardLock317.clear(std::memory_order_release);
}
void SelectedModern401(std::span<const uint32_t> keys) noexcept {
 if(!modernManager401||!selectionEpoch401||keys.size()!=7||!active.load(std::memory_order_acquire)||!addonActive.load(std::memory_order_acquire))return;
 Board317 next{};next.selection=selectionEpoch401;next.tick=GetTickCount();
 if(!Inputs317(next.lights,next.count,next.frame)||nativeEpoch317.load(std::memory_order_acquire)!=next.selection)return;
 std::array<unsigned,7> matches{};
 for(uint32_t index=0;index<next.count;++index){
  rage::CLightSource packet{};if(!Copy(next.lights+uintptr_t(index)*sizeof(packet),packet))return;
  const auto key=uint32_t(packet.mCastShadows);if(!key)continue;
  for(unsigned slot=0;slot<7;++slot)if(keys[slot]==key){
   ++matches[slot];auto& entry=next.slots[slot];entry.index=index;entry.sourceGeneration=next.selection;entry.packet=packet;entry.modern=true;
   if(!vehicle_map317::DecodeSource(Bytes317(packet),entry.projection))matches[slot]=2;
  }
 }
 for(unsigned slot=0;slot<7;++slot)if(matches[slot]!=1)next.slots[slot]={};
 uintptr_t lights{};uint32_t count{},frame{};
 if(!Inputs317(lights,count,frame)||lights!=next.lights||count!=next.count||frame!=next.frame||nativeEpoch317.load(std::memory_order_acquire)!=next.selection)return;
 if(boardLock317.test_and_set(std::memory_order_acquire)){++rejected317;return;}
 if(nativeEpoch317.load(std::memory_order_acquire)==next.selection){pendingBoard401=next;nativeBoard317=next;++selected317;}
 boardLock317.clear(std::memory_order_release);
}
bool SealModern401(unsigned slot) noexcept {
 if(!modernManager401||slot<1||slot>7||!active.load(std::memory_order_acquire)||!addonActive.load(std::memory_order_acquire))return false;
 Board317 pending{};
 if(boardLock317.test_and_set(std::memory_order_acquire)){++rejected317;return false;}
 pending=pendingBoard401;boardLock317.clear(std::memory_order_release);
 if(!pending.selection||nativeEpoch317.load(std::memory_order_acquire)!=pending.selection)return false;
 auto entry=pending.slots[slot-1];if(!entry.modern||!entry.sourceGeneration)return false;
 vehicle_map317::Projection projection{};modern_map398::Geometry geometry{};
 if(!NativeProjection317(slot,projection,&geometry)||projection!=entry.projection)return false;
 entry.geometry=geometry;entry.valid=true;
 if(!FreshSource317(pending,entry,slot))return false;
 if(boardLock317.test_and_set(std::memory_order_acquire)){++rejected317;return false;}
 const bool same=pendingBoard401.selection==pending.selection&&nativeBoard317.selection==pending.selection&&nativeEpoch317.load(std::memory_order_acquire)==pending.selection;
 if(same){nativeBoard317.slots[slot-1]=entry;++nativeEntries317;}
 boardLock317.clear(std::memory_order_release);return same;
}
void Copied317(SafetyHookContext& regs) noexcept {
 if(modernManager401)for(unsigned slot=1;slot<=7;++slot)(void)SealModern401(slot);
 if(!active.load(std::memory_order_acquire)||!addonActive.load(std::memory_order_acquire))return;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 uint32_t bank{},destination{},source{},size{};
 if(!Copy(game+vehicle_map317::WriteBankRva,bank)||bank>1){
  for(auto& epoch:bankEpoch317)epoch.fetch_add(1,std::memory_order_release);++rejected317;return;
 }
 // Invalidate the overwritten destination before any fallible reads/locks. An
 // unsupported copy must never leave an old identical-key bank authorized.
 const auto epoch=bankEpoch317[bank].fetch_add(1,std::memory_order_acq_rel)+1;
 if(regs.esi!=bank||
    !Copy(regs.esp,destination)||!Copy(regs.esp+4,source)||!Copy(regs.esp+8,size)||
    destination!=game+vehicle_map317::DeferredRowsRva+bank*0x880||
    source!=game+vehicle_map317::NativeRowsRva||size!=0x880){++rejected317;return;}
 Board317 next{};
 if(boardLock317.test_and_set(std::memory_order_acquire)){++rejected317;return;}
 next=nativeBoard317;boardLock317.clear(std::memory_order_release);
 for(unsigned i=0;i<7;++i){auto& entry=next.slots[i];vehicle_map317::Projection copied{};modern_map398::Geometry geometry{};
  if(!entry.valid||!FreshSource317(next,entry,i+1)||!BankProjection317(bank,i+1,copied,entry.modern?&geometry:nullptr)||copied!=entry.projection||
     (entry.modern&&geometry!=entry.geometry))entry={};
 }
 uint32_t after{};if(!Copy(game+vehicle_map317::WriteBankRva,after)||after!=bank){++rejected317;return;}
 if(boardLock317.test_and_set(std::memory_order_acquire)){++rejected317;return;}
 // Do not bind an old packet board if a newer selection appeared during reads.
 if(nativeBoard317.selection!=next.selection||nativeEpoch317.load(std::memory_order_acquire)!=next.selection)next={};
 next.copyGeneration=epoch;bankBoards317[bank]=next;
 boardLock317.clear(std::memory_order_release);++copied317;
}
vehicle_box216::Light Numeric317(const rage::CLightSource& light) noexcept {
 return {{light.mPosition.x,light.mPosition.y,light.mPosition.z},light.mRadius,light.mIntensity,
         uint32_t(light.mCastShadows),light.mFlags,uint32_t(light.mType),uint32_t(light.mInteriorIndex),uint32_t(light.mRoomIndex)};
}
vehicle_box216::V Eye317() noexcept {
 auto eye=current.focus;const auto* vp=PlayerShadowAllocation::SceneViewport();
 if(vp){const auto view=PlayerShadowAllocation::ReadGameplayView();if(view.valid){float e[3]{};
  for(unsigned i=0;i<3;++i)for(unsigned j=0;j<3;++j)e[i]-=view.view[3][j]*view.view[i][j];
  vehicle_box216::V camera{e[0],e[1],e[2]};if(vehicle_box216::Finite(camera))eye=camera;
 }}return eye;
}
#include "VehicleAtlasHandoff317Runtime.inc"
uint64_t PreparePass317(uint32_t key,uint32_t slot) noexcept {
 ++prepareVisits317;
 if(!active.load(std::memory_order_acquire)||!addonActive.load(std::memory_order_acquire)||
    (owner&&GetCurrentThreadId()!=owner)||slot<1||slot>7||!key)return 0;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 Board317 board{};
 if(boardLock317.test_and_set(std::memory_order_acquire)){++rejected317;return 0;}
 board=nativeBoard317;boardLock317.clear(std::memory_order_release);
 const auto& source=board.slots[slot-1];const auto now=GetTickCount();
 if(!board.selection||board.selection!=nativeEpoch317.load(std::memory_order_acquire)||!source.valid||uint32_t(source.packet.mCastShadows)!=key||now-board.tick>=200u||
    !FreshSource317(board,source,slot)){++rejected317;++projectionRejected317;return 0;}
 if(!CurrentSnapshot(board.frame,now)||current.list!=board.lights){++rejected317;++snapshotRejected317;return 0;}
 // The authenticated caster may run before this thread's first lighting lookup.
 // Claim its TLS domain only after source/map and shared-snapshot validation;
 // a distinct lighting thread imports its own snapshot and owns its own TLS.
 if(!owner)owner=GetCurrentThreadId();
 Plan317* free=nullptr;for(auto& old:plans317)if(!old.token){free=&old;break;}
 if(!free){++rejected317;return 0;}
 // Reserve command publication BEFORE any irreversible native exclusion.
 // The native tail producer later fills this exact reserved record.
 uint32_t sourceTexture{},atlasTexture{};const auto resourceEpoch=atlasResourceEpoch317.load(std::memory_order_acquire);
 if(!Resources317(sourceTexture,atlasTexture)){++resourceRejected317;return 0;}
 const auto handle=ReserveCommand317();if(!handle){++rejected317;return 0;}
 state.Begin(board.frame,now,settings.perCar);
 auto output=state.Select(Numeric317(source.packet),current.cars.data(),current.count,current.focus,Eye317(),true,settings,Validate,true);
 if(!FreshSource317(board,source,slot)){AbandonCommand317(handle);++rejected317;++projectionRejected317;return 0;}
 *free={};free->source=source;free->plan={board.selection,slot,board.frame,now,key,output,{}};free->token=handle;
 free->resourceEpoch=resourceEpoch;free->expectedSource=sourceTexture;free->expectedAtlas=atlasTexture;
 if(!CurrentResources317(*free)){free->token=0;AbandonCommand317(handle);++resourceRejected317;return 0;}
 if(output.count)++planned317;else ++nativeRetained317;
 return handle;
}
bool ExcludePlan317(uint32_t key,uint32_t entity,uint32_t type) noexcept {
 const auto token=OwnHeadlightCaster::context.boxPlanGeneration317;if(!token)return false;
 Board317 board{};
 if(boardLock317.test_and_set(std::memory_order_acquire)){++rejected317;return false;}
 board=nativeBoard317;boardLock317.clear(std::memory_order_release);
 for(auto& selected:plans317){if(selected.token!=token)continue;
  // An empty plan cannot exclude a body or occupant. Keep its completion
  // receipt intact; only avoid source/resource reads that cannot affect a draw.
  if(!selected.plan.output.count)return false;
  if(type==2){bool candidate=false;for(unsigned i=0;i<selected.plan.output.count;++i)candidate|=selected.plan.output.cars[i].owner==entity;if(!candidate)return false;}
  const auto slot=selected.plan.slot;
  if(slot<1||slot>7||board.selection!=selected.plan.selection||board.selection!=nativeEpoch317.load(std::memory_order_acquire)||
     !FreshSource317(board,selected.source,slot)||!CurrentResources317(selected))return false;
  const auto excludedBody=selected.plan.Exclude(board.selection,slot,board.frame,GetTickCount(),key,entity,type,Validate);
  if(excludedBody){if(type==2)++bodyExcluded317;else ++occupantExcluded317;}return excludedBody;
 }return false;
}
vehicle_box216::Output ConsumePlan317(const rage::CLightSource& light,uint32_t frame,uint32_t now) noexcept {
 vehicle_box216::Output none{};uint32_t bank{},atlas{};vehicle_map317::Projection lightProjection{};
 if(!Copy(game+vehicle_map317::ReadBankRva,bank)||bank>1||
    !Copy(game+vehicle_map317::AtlasTextureRva,atlas)||atlas<0x10000||
    !vehicle_map317::DecodeSource(Bytes317(light),lightProjection))return none;
 // Native lookup uses the FIRST matching dynamic key; never borrow a later
 // slot whose numeric projection happens to agree with an ambiguous key.
 for(unsigned slot=1;slot<=7;++slot){std::array<uint8_t,vehicle_map317::MapStride> row{};
  if(!Copy(game+vehicle_map317::DeferredRowsRva+bank*0x880+slot*vehicle_map317::MapStride,row))return none;
  if(vehicle_map317::Word(row,0xF8)!=uint32_t(light.mCastShadows))continue;
  vehicle_map317::Projection mapped{};uint32_t after{};
  if(!vehicle_map317::DecodeMap(row,mapped)||mapped!=lightProjection||
     !Copy(game+vehicle_map317::ReadBankRva,after)||after!=bank)return none;
  const auto handle=tileHandles317[slot].load(std::memory_order_acquire);
  auto* record=PinTile317(handle);if(!record)return none;
  vehicle_box216::Output result{};
  if(record->atlas==atlas&&record->snapshot.resourceEpoch==atlasResourceEpoch317.load(std::memory_order_acquire)&&record->snapshot.source.projection==mapped&&
     (!record->snapshot.source.modern||modern_map398::Matches(row,record->snapshot.source.geometry))&&
     CompatiblePacket317(record->snapshot.source.packet,light)&&
     tileHandles317[slot].load(std::memory_order_acquire)==handle){
   const auto& plan=record->snapshot.plan;
   result=plan.Consume(plan.selection,slot,frame,now,uint32_t(light.mCastShadows),Validate,true);
   // Atlas membership is immutable, but retained content must compensate the
   // CURRENT car pose. A pool generation alone cannot authenticate geometry.
   vehicle_box216::Output refreshed{};
   std::copy(result.constants.begin()+24,result.constants.end(),refreshed.constants.begin()+24);
   const float rounding=std::fmod(result.constants[25],2.f);
   for(unsigned i=0;i<result.count;++i){const auto& previous=result.cars[i];
    const vehicle_box216::Car* fresh=nullptr;
    for(unsigned j=0;j<current.count;++j)if(vehicle_box216::Same(previous,current.cars[j])){fresh=&current.cars[j];break;}
    if(!fresh||!Validate(*fresh,fresh->owner,2)||!vehicle_box216::Finite(fresh->centre)||
       !std::isfinite(fresh->fx)||!std::isfinite(fresh->fy)||
       !(fresh->length>0)||!(fresh->width>0)||!(fresh->height>0)||
       !std::isfinite(fresh->length)||!std::isfinite(fresh->width)||!std::isfinite(fresh->height))continue;
    const auto& car=*fresh;const auto previousBase=std::max(.05f,previous.length*settings.lengthScale-rounding);
    const float strengthCode=std::round((result.constants[i*8+3]-previousBase)/16.f);
    const auto position=Numeric317(light).position;
    const float dz=position.z-car.centre.z,flat=std::sqrt(std::max(0.f,vehicle_box216::D2(position,car.centre)-dz*dz));
    const float t=std::clamp((dz/std::max(.01f,std::sqrt(flat*flat+dz*dz))-.3f)/.6f,0.f,1.f);
    const float height=car.height*settings.heightScale*(1.f-.4f*(1.f-t*t*(3.f-2.f*t)));
    float* packed=refreshed.constants.data()+refreshed.count*8;
    packed[0]=car.centre.x;packed[1]=car.centre.y;packed[2]=car.centre.z-(car.height-height);
    packed[3]=std::max(.05f,car.length*settings.lengthScale-rounding)+16.f*strengthCode;
    packed[4]=car.fx;packed[5]=car.fy;packed[6]=std::max(.05f,car.width*settings.widthScale-rounding);packed[7]=std::max(.05f,height-rounding);
    refreshed.cars[refreshed.count++]=car;
   }
   if(!refreshed.count)refreshed.constants[27]=0;
   result=refreshed;
  }
  // Pinning protects immutable bytes, not continued native tile ownership.
  // Revalidate after fresh-car reads, which can race a native replacement.
  uint32_t finalAtlas{},finalBank{};vehicle_map317::Projection finalProjection{};modern_map398::Geometry finalGeometry{};
  if(tileHandles317[slot].load(std::memory_order_acquire)!=handle||
     record->snapshot.resourceEpoch!=atlasResourceEpoch317.load(std::memory_order_acquire)||
     !Copy(game+vehicle_map317::AtlasTextureRva,finalAtlas)||finalAtlas!=atlas||
     !Copy(game+vehicle_map317::ReadBankRva,finalBank)||finalBank!=bank||
     !BankProjection317(bank,slot,finalProjection,record->snapshot.source.modern?&finalGeometry:nullptr)||finalProjection!=mapped||
     (record->snapshot.source.modern&&finalGeometry!=record->snapshot.source.geometry))result={};
  UnpinTile317(*record);
  if(result.count)++consumed317;return result;
 }++bankGenerationRefused317;return none;
}
