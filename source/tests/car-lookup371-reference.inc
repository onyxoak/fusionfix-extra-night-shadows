void Lookup(SafetyHookContext& regs) noexcept {
 if(!active.load(std::memory_order_acquire))return;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 const auto thread=GetCurrentThreadId();if(owner&&owner!=thread){++refused;return;}owner=thread;
 auto* device=Device();if(!device){++refused;return;}
 proxyAuxiliary278={};
 const float off[4]{};if(FAILED(device->SetPixelShaderConstantF(150,off,1))){++refused;return;}
 vehicle_box216::Output out{};
 {
 const traffic_signal::fresh_page::Operation44 pages216(32);const immediate_region33::Scope regions216;
 if(!addonActive.load(std::memory_order_acquire)||!PlayerShadowAllocation::Enabled()||!bExtraNightShadows||regs.edi<0x10028||!CShadows::pFrameCounter)return;
 uint32_t frame{};rage::CLightSource light{};
 if(!Copy(uintptr_t(CShadows::pFrameCounter),frame)||!Copy(uintptr_t(regs.edi)-0x28,light))return;
 const auto now=GetTickCount();if(!CurrentSnapshot(frame,now))return;
 state.Begin(frame,now,settings.perCar);
 vehicle_box216::V eye=current.focus;
 const auto* vp=PlayerShadowAllocation::SceneViewport();
 // Camera position is supplied by the already copied gameplay view when valid.
 if(vp){fusionfix::shadows::ShadowView view=PlayerShadowAllocation::ReadGameplayView();if(view.valid){float e[3]{};for(unsigned i=0;i<3;++i)for(unsigned j=0;j<3;++j)e[i]-=view.view[3][j]*view.view[i][j];vehicle_box216::V camera{e[0],e[1],e[2]};if(vehicle_box216::Finite(camera))eye=camera;}}
 vehicle_box216::Light numeric{{light.mPosition.x,light.mPosition.y,light.mPosition.z},light.mRadius,light.mIntensity,
  uint32_t(light.mCastShadows),light.mFlags,uint32_t(light.mType),uint32_t(light.mInteriorIndex),uint32_t(light.mRoomIndex)};
 out=Mapped(light)?ConsumePlan317(light,frame,now):
  state.Select(numeric,current.cars.data(),current.count,current.focus,eye,false,settings,Validate);
 }
 if(!out.count)return;
 if(pairedProxy278){
  proxy278::DecodeCarAuxiliary(out.constants[25],proxyAuxiliary278);
  // Paired344 shader reads the existing decoded radius directly from C149.Y.
  // Change this draw-local upload only after both auxiliary lanes are decoded.
  out.constants[25]=proxyAuxiliary278[0];
  const float auxiliary[4]{0.f,0.f,proxyAuxiliary278[0],proxyAuxiliary278[1]};
  if(FAILED(device->SetPixelShaderConstantF(155,auxiliary,1))){++refused;return;}
 }
 if(FAILED(device->SetPixelShaderConstantF(143,out.constants.data(),7))){++refused;return;}
 const float on[4]{216.f,-216.f,1.f,zeroLightGuard227.load(std::memory_order_relaxed)?1.f:0.f};
 if(SUCCEEDED(device->SetPixelShaderConstantF(150,on,1)))++draws;else ++refused;
}
