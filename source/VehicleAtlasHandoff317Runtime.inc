// Native tail command object -> actual atlas copy -> immutable content record.
// A selection/copy epoch never substitutes for an atlas tile generation.
struct Command317 {
 // Low 3 bits: free,reserved,ready,invoking,published,retired. Upper bits pin
 // immutable published records so a reader cannot race slot recycling.
 std::atomic<uint32_t> status{};std::atomic<uint64_t> handle{};
 std::atomic<uintptr_t> object{};std::array<uint32_t,4> objectWords{};
 Plan317 snapshot{};uint32_t atlas{},sourceTexture{};
};
std::array<Command317,64> commands317;
std::atomic<uint64_t> commandSequence317{};
std::array<std::atomic<uint64_t>,8> tileHandles317{};
std::atomic<uint64_t> atlasResourceEpoch317{1};std::atomic<uint32_t> resourceRejected317{},resourceChanged317{};
struct Invocation317 {uintptr_t entryStack{};uint64_t handle{};uint32_t slot{};};
thread_local std::array<Invocation317,commands317.size()> invocations317;
SafetyHookMid commandProducer317,untrackedCommandProducer317,atlasThunk317,atlasCommit317,atlasCreate317,tempCreate317,resourcesRelease317,resourceReset317;
std::atomic<uint32_t> commandBound317{},commandRefused317{},atlasCommitted317{},atlasUntracked317{},atlasSkipped317{};
Command317* CommandFor317(uint64_t handle) noexcept {
 const auto encoded=unsigned(handle&127u);if(!handle||!encoded||encoded>commands317.size())return nullptr;
 auto& record=commands317[encoded-1];return record.handle.load(std::memory_order_acquire)==handle?&record:nullptr;
}
uint64_t ReserveCommand317() noexcept {
 for(unsigned i=0;i<commands317.size();++i){auto& record=commands317[i];uint32_t expected=0;
  if(!record.status.compare_exchange_strong(expected,1,std::memory_order_acq_rel))continue;
  const auto serial=commandSequence317.fetch_add(1,std::memory_order_relaxed)+1;
  const auto handle=(serial<<7)|uint64_t(i+1);record.handle.store(handle,std::memory_order_release);
  record.object=0;record.objectWords={};record.snapshot={};record.atlas=record.sourceTexture=0;return handle;
 }return 0;
}
void AbandonCommand317(uint64_t handle) noexcept {
 if(auto* record=CommandFor317(handle)){uint32_t expected=1;(void)record->status.compare_exchange_strong(expected,0,std::memory_order_acq_rel);}
}
void RetireTile317(uint64_t handle) noexcept {
 if(auto* record=CommandFor317(handle)){
  // A tile publishes a record once and retires its handle exactly once.
  const auto prior=record->status.fetch_or(1u,std::memory_order_acq_rel);
  if(prior==4){uint32_t expected=5;(void)record->status.compare_exchange_strong(expected,0,std::memory_order_acq_rel);}
 }
}
Command317* PinTile317(uint64_t handle) noexcept {
 auto* record=CommandFor317(handle);if(!record)return nullptr;
 auto value=record->status.load(std::memory_order_acquire);
 for(unsigned attempt=0;attempt<4&&((value&7u)==4u);++attempt){
  if(!record->status.compare_exchange_weak(value,value+8u,std::memory_order_acq_rel))continue;
  if(record->handle.load(std::memory_order_acquire)==handle)return record;
  const auto prior=record->status.fetch_sub(8u,std::memory_order_acq_rel);
  if(prior==13u){uint32_t expected=5;(void)record->status.compare_exchange_strong(expected,0,std::memory_order_acq_rel);}return nullptr;
 }return nullptr;
}
void UnpinTile317(Command317& record) noexcept {
 const auto prior=record.status.fetch_sub(8u,std::memory_order_acq_rel);
 if(prior==13u){uint32_t expected=5;(void)record.status.compare_exchange_strong(expected,0,std::memory_order_acq_rel);}
}
bool Resources317(uint32_t& source,uint32_t& atlas) noexcept {
 return Copy(game+vehicle_map317::TempTextureRva,source)&&Copy(game+vehicle_map317::AtlasTextureRva,atlas)&&
        source>=0x10000&&atlas>=0x10000&&source!=atlas&&!(source&3)&&!(atlas&3);
}
bool CurrentResources317(const Plan317& plan) noexcept {
 uint32_t source{},atlas{};
 return plan.resourceEpoch==atlasResourceEpoch317.load(std::memory_order_acquire)&&Resources317(source,atlas)&&
        source==plan.expectedSource&&atlas==plan.expectedAtlas;
}
void ResourceChanged317(SafetyHookContext&) noexcept {
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 atlasResourceEpoch317.fetch_add(1,std::memory_order_acq_rel);++resourceChanged317;
 for(auto& tile:tileHandles317){const auto old=tile.exchange(0,std::memory_order_acq_rel);if(old)RetireTile317(old);}
}
bool CompatiblePacket317(const rage::CLightSource& a,const rage::CLightSource& b) noexcept {
 // Brightness/color changes do not replace a shadow-map projection. Fresh full
 // source packets are checked before exclusion; retained atlas compatibility
 // separately binds exact projection, type and room/interior context.
 return a.mType==b.mType&&a.mInteriorIndex==b.mInteriorIndex&&a.mRoomIndex==b.mRoomIndex&&
        (a.mFlags&0x300u)==(b.mFlags&0x300u)&&a.mCastShadows==b.mCastShadows;
}
void FinishPass317(uint64_t token) noexcept {
 if(!token)return;for(auto& prepared:plans317)if(prepared.token==token){
  AbandonCommand317(token);prepared={};return;
 }
}
void ObserveCommandProduced317(SafetyHookContext& regs,bool bindPlan) noexcept {
 if(!active.load(std::memory_order_acquire))return;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 // Observe EVERY authenticated native constructor lifetime, even when this
 // pass kept all native bodies. Otherwise an untracked reuse after the native
 // short cookie wraps could borrow an old pending command witness.
 std::array<uint32_t,4> words{},after{};const auto object=uintptr_t(regs.eax);uint32_t slot{};
 if(object<0x10000||(object&3)||!Copy(object,words)||
    words[0]!=game+vehicle_map317::CommandVtableRva||words[2]!=game+vehicle_map317::CompletionThunkRva||
    !vehicle_map317::SlotFromAtlasTile(words[3],slot)||!Copy(object,after)||words!=after){++commandRefused317;return;}
 const auto token=bindPlan?OwnHeadlightCaster::context.boxPlanGeneration317:0;
 auto* record=CommandFor317(token);
 // Prefilter atomically: unrelated READY records must remain dispatchable.
 // Recheck handle/object after claiming, since the slot may have recycled.
 for(auto& old:commands317){const auto oldHandle=old.handle.load(std::memory_order_acquire);
  if(old.object.load(std::memory_order_acquire)!=object)continue;uint32_t ready=2;
  if(!old.status.compare_exchange_strong(ready,3,std::memory_order_acq_rel))continue;
  old.status.store(old.object.load(std::memory_order_acquire)==object&&old.handle.load(std::memory_order_acquire)==oldHandle?0u:2u,std::memory_order_release);
 }
 if(!record||record->status.load(std::memory_order_acquire)!=1)return;
 for(const auto& prepared:plans317){if(prepared.token!=token)continue;
  if(prepared.plan.slot!=slot){++commandRefused317;return;}
  record->object=object;record->objectWords=words;record->snapshot=prepared;
  record->status.store(2,std::memory_order_release);++commandBound317;return;
 }
}

void CommandProduced317(SafetyHookContext& regs) noexcept {ObserveCommandProduced317(regs,true);}
void UntrackedCommandProduced317(SafetyHookContext& regs) noexcept {ObserveCommandProduced317(regs,false);}
void AtlasThunk317(SafetyHookContext& regs) noexcept {
 if(!active.load(std::memory_order_acquire))return;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 uint32_t returnAddress{},tile{},slot{};std::array<uint32_t,4> words{},after{};
 if(!Copy(regs.esp,returnAddress)||returnAddress!=game+vehicle_map317::CommandReturnRva||!Copy(regs.esp+4,tile)||
    !vehicle_map317::SlotFromAtlasTile(tile,slot)||regs.ecx<0x10000||!Copy(regs.ecx,words)||
    words[0]!=game+vehicle_map317::CommandVtableRva||words[2]!=game+vehicle_map317::CompletionThunkRva||words[3]!=tile||!Copy(regs.ecx,after)||after!=words){++commandRefused317;return;}
 Invocation317* free=nullptr;for(auto& entry:invocations317)if(!entry.entryStack){free=&entry;break;}
 if(!free){++commandRefused317;return;}
 for(auto& record:commands317){if(record.object.load(std::memory_order_acquire)!=regs.ecx)continue;uint32_t expected=2;if(!record.status.compare_exchange_strong(expected,3,std::memory_order_acq_rel))continue;
  if(record.object!=regs.ecx||record.objectWords!=words){record.status.store(2,std::memory_order_release);continue;}
  if(record.snapshot.plan.slot!=slot){record.status=0;++commandRefused317;return;}
  *free={regs.esp,record.handle.load(std::memory_order_acquire),slot};return;
 }
 ++commandRefused317;
}
void AtlasCommitted317(SafetyHookContext& regs) noexcept {
 if(!active.load(std::memory_order_acquire))return;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 Invocation317 invocation{};
 for(auto& entry:invocations317)if(entry.entryStack==uintptr_t(regs.esp)+20){invocation=entry;entry={};break;}
 std::array<uint32_t,5> args{};vehicle_map317::AtlasCommit commit{};uint32_t slot{},source{},atlas{};uint8_t shadowEnabled{};
 const bool valid=Copy(regs.esp,args)&&vehicle_map317::DecodeAtlasCommit(Bytes317(args),commit)&&
  vehicle_map317::SlotFromAtlasTile(commit.tile,slot)&&
  Copy(game+vehicle_map317::TempTextureRva,source)&&source==commit.source&&
  Copy(game+vehicle_map317::AtlasTextureRva,atlas)&&atlas==commit.atlas&&Copy(game+0xc36780,shadowEnabled);
 if(!valid){if(auto* record=CommandFor317(invocation.handle))record->status=0;++commandRefused317;return;}
 if(!shadowEnabled){if(auto* record=CommandFor317(invocation.handle))record->status=0;++atlasSkipped317;return;}
 uint64_t published=0;
 if(auto* record=CommandFor317(invocation.handle);record&&invocation.slot==slot&&record->status.load(std::memory_order_acquire)==3&&
    record->snapshot.resourceEpoch==atlasResourceEpoch317.load(std::memory_order_acquire)&&
    record->snapshot.expectedAtlas==atlas&&record->snapshot.expectedSource==source){
  record->atlas=atlas;record->sourceTexture=source;record->status.store(4,std::memory_order_release);published=invocation.handle;
 }else {if(auto* failed=CommandFor317(invocation.handle);failed&&failed->status.load(std::memory_order_acquire)==3)failed->status.store(0,std::memory_order_release);++atlasUntracked317;}
 // Publication cannot fail due to a reader lock after a real content transfer.
 // Old records retire only once no reader pins their immutable snapshot.
 const auto old=tileHandles317[slot].exchange(published,std::memory_order_acq_rel);
 if(old)RetireTile317(old);++atlasCommitted317;
}
