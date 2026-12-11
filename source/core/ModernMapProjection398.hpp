#pragma once
// Modern native maps can change projection without changing the source packet.
// Keep this geometry certificate separate from source identity and from GPU
// resource/content lifetime. None of these certificates replaces the others.
#include "VehicleMapProjection317.hpp"
namespace modern_map398 {
struct Geometry {
 uint32_t type{},tanHalf{},farPlane{};
 std::array<uint32_t,16> camera{},worldToShadow{};
 bool operator==(const Geometry&)const noexcept=default;
};
inline bool Decode(std::span<const uint8_t> row,Geometry& result) noexcept {
 using vehicle_map317::Word;
 if(row.size()<vehicle_map317::MapStride)return false;
 vehicle_map317::Projection source{};
 if(!vehicle_map317::DecodeMap(row,source))return false;
 Geometry next{};next.type=Word(row,0);next.tanHalf=Word(row,0xc);next.farPlane=Word(row,0x14);
 // Only these two layouts are understood. A perspective slot is uncached;
 // cached overlays use the ordinary warped projection in the pinned upstream.
 const auto cache=std::bit_cast<int32_t>(source.cache);
 if((next.type!=0&&next.type!=2)||cache< -1||cache>=16||(next.type==2&&cache!=-1))return false;
 const float tangent=std::bit_cast<float>(next.tanHalf),farPlane=std::bit_cast<float>(next.farPlane);
 if(!std::isfinite(tangent)||tangent<=0||!std::isfinite(farPlane)||farPlane<=0)return false;
 for(unsigned i=0;i<16;++i){
  next.camera[i]=Word(row,0x40+i*4);next.worldToShadow[i]=Word(row,0x80+i*4);
  if(!std::isfinite(std::bit_cast<float>(next.camera[i]))||!std::isfinite(std::bit_cast<float>(next.worldToShadow[i])))return false;
 }
 // A zero/uninitialized matrix is not a usable native projection. Do not
 // prescribe a new FOV/range or replace the native matrices with our own.
 const auto nonzero=[](const auto& values){for(auto v:values)if(std::bit_cast<float>(v)!=0.f)return true;return false;};
 if(!nonzero(next.camera)||!nonzero(next.worldToShadow))return false;
 result=next;return true;
}
inline bool Matches(std::span<const uint8_t> row,const Geometry& expected) noexcept {
 Geometry actual{};return Decode(row,actual)&&actual==expected;
}
}
