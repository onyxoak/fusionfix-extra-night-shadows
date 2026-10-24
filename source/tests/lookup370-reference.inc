void Lookup(SafetyHookContext& regs) noexcept {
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
 proxy278::Selection selected{};proxy278::Upload output{};
 {
 const traffic_signal::fresh_page::Operation44 pages278(32);const immediate_region33::Scope regions278;
 if(!Frame(frame)||!Copy(address,light)||(light.mType!=rage::LT_POINT&&light.mType!=rage::LT_SPOT)||
    !std::isfinite(light.mIntensity)||light.mIntensity<=0)return;
 const auto now=GetTickCount();if(!CurrentSnapshot(frame,now))return;
 proxy278::Light numeric{};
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
 std::array<proxy278::Plane,5> planes{};unsigned planeCount=0;
 const auto view=PlayerShadowAllocation::ReadGameplayView();if(view.valid)planeCount=proxy278::Planes(view.view,view.projection,planes);
 bool fresh=false;
 // A recycled selected slot is removed and selection repeats over all the
 // remaining copied candidates. Never truncate the upload or dereference its
 // stale owner, and never discard valid candidates because cars selected zero.
 for(unsigned attempt=0;attempt<=current.propCount+current.pedCount;++attempt){
  selected=selector.Select(numeric,std::span(current.props.data(),current.propCount),
                           std::span(current.peds.data(),current.pedCount),current.focus,
                           std::span(planes.data(),planeCount),now,settings);
  if(SelectedFresh(selected)){fresh=true;break;}
 }
 if(!fresh||(!selected.pedCount&&!selected.shapeCount))return;
 if(!proxy278::MakeUpload(current,selected,settings,VehicleBoxes216::proxyAuxiliary278,output)||
    !ContextFresh(frame,light,address,GetTickCount())||(numeric.fixtureKnown&&!FixtureShadow244::Fresh(fixture)))return;
 }
 // Permission/read scopes end before each native device call. Revalidate
 // source, list/frame and selected generations in a new read-only phase.
 // The issuer witness is checked here before enabling the marker; no redundant
 // owner/descriptor validation is needed before the inactive constant upload.
 if(FAILED(device->SetPixelShaderConstantF(151,output.rows[0].data(),29))){(void)Clear(device);++refused;return;}
 {
 const traffic_signal::fresh_page::Operation44 pages278(32);const immediate_region33::Scope regions278;
 if(!SelectedFresh(selected)||!ContextFresh(frame,light,address,GetTickCount())||(fixtureKnown&&!FixtureShadow244::Fresh(fixture))||
    (emitter332.family&&!ProxyEmitter332::Fresh(emitter332)))return;
 }
 markerPending=true;pendingDevice=device;
 if(FAILED(device->SetPixelShaderConstantF(180,output.marker.data(),1))){(void)Clear(device);++refused;return;}
 ++draws;
}
