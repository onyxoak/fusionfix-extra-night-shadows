// Diagnostic only, existing326 ring and six-second CaptureProtocol lease.
// A false skip is final mod admission, not proof of later native/GPU drawing.
namespace FinalCaster374 {
inline std::atomic<uint32_t> attempted{},critical{},limited{};
void Observe(uintptr_t entity,uint32_t type,uintptr_t stack,uint32_t mode,
 bool artificialKnown,bool artificial,bool skip,bool fast) noexcept {
 if(!fixture_trace326::Enabled()||!fixture_trace326::depth||!fixture_trace326::pass||
    (fixture_trace326::currentPass374.status&0x80000000u))return;
 const ModelEffectObserver::LastErrorScope error;
 const fusionfix::shadows::FloatingPointState fp;
 auto& metadata=fixture_trace326::currentPass374;
 const auto& context=OwnHeadlightCaster::context;
 // Numeric native-key comparisons are diagnostic candidates, never authority.
 const bool sourceCandidate=type==2&&entity&&entity<=UINT32_MAX&&
  (entity==context.car||entity==context.trafficBeamOwner||metadata.key==uint32_t(entity)||
   (entity<UINT32_MAX&&metadata.key==uint32_t(entity)+1u));
 if(!sourceCandidate&&metadata.sampled>=4){++limited;return;}
 if(sourceCandidate)++critical;else ++metadata.sampled;++attempted;
 fixture_trace326::Event e{};
 e.phase=uint32_t(fixture_trace326::Phase::FinalCaster374);
 e.reason=uint32_t(fixture_trace326::Reason::FinalDecision374);
 e.thread=GetCurrentThreadId();e.entity=uint32_t(entity);e.type=type;
 const auto& m=fixture_trace326::currentPass374;
 e.rawList=m.list;e.rawSlot=m.slot;e.rawKey=m.key;e.rawKind=m.kind;e.rawCache=m.cache;e.rawActive=m.active;
 e.metaStatus=m.status;e.rawFrameBefore=m.before;e.rawFrameAfter=m.after;
 e.rawX=m.x;e.rawY=m.y;e.rawZ=m.z;e.rawRadius=m.radius;
 e.key=m.key;e.slot=m.slot;e.kind=m.kind;
 e.frame=CShadows::pFrameCounter?*CShadows::pFrameCounter:UINT32_MAX;
 const auto& c=OwnHeadlightCaster::context;
 e.owner=uint32_t(c.car);e.selectedOwner=uint32_t(c.trafficBeamOwner);
 e.selectedKey=uint32_t(c.trafficBeamKey);e.recordKey=c.boxLightKey216;
 e.selectedFrame=c.ownBeam?1u:0u;e.selectedThread=mode;
 // recordFrame is a phase-specific availability/decision bitset:
 // skip1, artificial2, artificial-known4, fast8, model16, flags24 32, LOD64.
 e.recordFrame=(skip?1u:0u)|(artificial?2u:0u)|(artificialKnown?4u:0u)|(fast?8u:0u);
 if(!artificialKnown&&stack>=0x10000&&stack<=UINT32_MAX-12){uint8_t value{};
  if(Liberty20::CopyLocal(stack+11,&value,1)){e.recordFrame|=4u;if(!value)e.recordFrame|=2u;}}
 if(entity>=0x10000&&entity<=UINT32_MAX-0x50){
  uint16_t model{};uint32_t flags{},lod{};
  if(Liberty20::CopyLocal(entity+0x2e,&model,2)){e.firstFrame=model;e.recordFrame|=16u;}
  if(Liberty20::CopyLocal(entity+0x24,&flags,4)){e.hintFrame=flags;e.recordFrame|=32u;}
  if(Liberty20::CopyLocal(entity+0x4c,&lod,4)){e.hintOwner=lod;e.recordFrame|=64u;}
 }
 fixture_trace326::Push(e);
}
}
