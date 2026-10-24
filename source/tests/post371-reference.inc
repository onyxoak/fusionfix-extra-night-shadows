void AfterDraw(SafetyHookContext&) noexcept {
 if(!markerPending)return;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 auto* device=VehicleBoxes216::Device();if(device&&device==pendingDevice)(void)Clear(device);else ++refused;
}
