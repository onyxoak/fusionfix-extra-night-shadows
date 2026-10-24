void CasterBefore374(SafetyHookContext& regs) {
 if(!addonActive.load(std::memory_order_acquire))return;
 // Unrelated geometry keeps the native allow continuation without FP work.
 // A bound fixture must still reach its independent fresh self-exclusion,
 // even when optional pole admission is disabled or irrelevant to this mode.
 if(regs.eax!=2&&regs.eax!=3&&!OwnHeadlightCaster::diagnosticCounters&&
    !OwnHeadlightCaster::context.staticFixtureKey328&&
    !PoleCasterDiagnostic134::requested&&
    (!PoleStaticPartition141::requested||(work_avoidance224::Enabled()&&!PoleStaticPartition141::NeedsSlowAdmission224(regs.esi,uint32_t(regs.eax),uint32_t(regs.edx))))&&
    !FixtureShadow244::NeedsCaster373(OwnHeadlightCaster::context.boxLightKey216,regs.esi)){
  regs.eip=game+0x6e374f;return;
 }
 const fusionfix::shadows::FloatingPointState fp;
 const traffic_signal::fresh_page::LocalReadScope233 casterReads233; // Ends before resuming native drawing.
 const bool artificial=!*reinterpret_cast<const uint8_t*>(regs.esp+0x0b);
 bool skip=OwnHeadlightCaster::Exclude(regs.esi,regs.eax,artificial);
 if(!bVehicleNightShadows&&regs.eax==3&&(*reinterpret_cast<const uint8_t*>(regs.esi+620)&4)&&artificial)skip=true;
 PoleCasterDiagnostic134::Observe(regs.esi,regs.eax,artificial,skip);
 PoleDrawWitness145::SunCaster(regs.esi,uint32_t(regs.eax),uint32_t(regs.edx),regs.ebp,skip);
 uint32_t eligibility142{};
 if(PoleStaticPartition141::Reclassify(regs.esi,uint32_t(regs.eax),uint32_t(regs.edx),regs.ebp,skip,&eligibility142)){regs.eax=eligibility142;regs.eip=game+0x6e3767;return;}
 regs.eip=game+(skip?0x6e3867:0x6e374f);
}
