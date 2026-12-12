#include "ModernSourceCache410.hpp"
namespace ModernSourceCache410 {
std::atomic<uint32_t> admitted{},withdrawn{};
void Reconcile(rage::CLightSource* lights,uint32_t count) noexcept {
 if(!modernBackend402||!addonActive.load(std::memory_order_acquire)||!lights||count>640)return;
 // No new ownership or cached-read authority. These two existing private
 // domains started with neither shadow flag; their validators just withdrew
 // bit4 when owner/descriptor/lease validation failed. Vehicle, native and
 // unknown projection domains stay outside this operation.
 for(uint32_t i=0;i<count;++i){auto& light=lights[i];const auto key=uint32_t(light.mCastShadows);
  const bool model=ModelLightShadow20::registry.Contains(key);
  const bool signal=TrafficSignal::KeyIndex(key)!=UINT32_MAX;
  const auto flags=modern_source410::Flags(light.mFlags,true,model,signal);
  if(flags==light.mFlags)continue;
  if(flags&2u)++admitted;else ++withdrawn;
  light.mFlags=flags;
 }
}
}
