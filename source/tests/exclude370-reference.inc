bool ExcludePlan317(uint32_t key,uint32_t entity,uint32_t type) noexcept {
 const auto token=OwnHeadlightCaster::context.boxPlanGeneration317;if(!token)return false;
 Board317 board{};
 if(boardLock317.test_and_set(std::memory_order_acquire)){++rejected317;return false;}
 board=nativeBoard317;boardLock317.clear(std::memory_order_release);
 for(auto& selected:plans317){if(selected.token!=token)continue;
  if(type==2){bool candidate=false;for(unsigned i=0;i<selected.plan.output.count;++i)candidate|=selected.plan.output.cars[i].owner==entity;if(!candidate)return false;}
  const auto slot=selected.plan.slot;
  if(slot<1||slot>7||board.selection!=selected.plan.selection||board.selection!=nativeEpoch317.load(std::memory_order_acquire)||
     !FreshSource317(board,selected.source,slot)||!CurrentResources317(selected))return false;
  const auto excludedBody=selected.plan.Exclude(board.selection,slot,board.frame,GetTickCount(),key,entity,type,Validate);
  if(excludedBody){if(type==2)++bodyExcluded317;else ++occupantExcluded317;}return excludedBody;
 }return false;
}
