#pragma once
#include "VehicleBoxFallback216.hpp"
#include <cstring>
namespace vehicle_handoff317 {
// A plan is produced once BEFORE native caster filtering. Its geometry and
// ranked membership remain immutable until the matching deferred map draw.
// Serial/slot authority comes from guarded selection->native-copy callbacks;
// a light key or a numeric projection match cannot create that authority.
struct Plan {
 uint64_t selection{};uint32_t slot{},frame{},tick{},key{};
 vehicle_box216::Output output{};std::array<bool,3> bodyExcluded{};
 template<class Validate> bool Exclude(uint64_t serial,uint32_t mapSlot,uint32_t nowFrame,uint32_t nowTick,
                                    uint32_t lightKey,uint32_t entity,uint32_t type,Validate valid) noexcept {
  if(!selection||selection!=serial||slot!=mapSlot||key!=lightKey||nowFrame!=frame||nowTick-tick>=200u||
     (type!=2&&type!=3))return false;
  for(unsigned i=0;i<output.count;++i){const auto& car=output.cars[i];
   if(type==2&&entity!=car.owner)continue;
   if(!valid(car,entity,type))continue;
   // An occupant exclusion never certifies that the car body was omitted.
   if(type==2)bodyExcluded[i]=true;
   return true;
  }
  return false;
 }
 template<class Validate> vehicle_box216::Output Consume(uint64_t serial,uint32_t mapSlot,uint32_t nowFrame,
                                                        uint32_t nowTick,uint32_t lightKey,Validate valid,bool retainedRaster317=false) const noexcept {
  vehicle_box216::Output result{};
  if(!selection||selection!=serial||slot!=mapSlot||key!=lightKey||(!retainedRaster317&&(nowFrame-frame>2u||nowTick-tick>=200u)))return result;
  std::copy(output.constants.begin()+24,output.constants.end(),result.constants.begin()+24);
  for(unsigned i=0;i<output.count;++i){if(!bodyExcluded[i]||!valid(output.cars[i],output.cars[i].owner,2))continue;
   std::copy_n(output.constants.begin()+i*8,8,result.constants.begin()+result.count*8);
   result.cars[result.count++]=output.cars[i];
  }
  if(!result.count)result.constants[27]=0;
  return result;
 }
};
}
