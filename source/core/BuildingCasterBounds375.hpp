#pragma once
// Additional conservative admission envelope for the authenticated6314E0
// building getter. This never replaces the existing model-AABB test.
#include "NativeBounds229.hpp"
#include <limits>
namespace building_bounds375 {
inline receiver_bounds229::Sphere Enclose(const std::array<uint8_t,16>& bytes,
 const std::array<float,16>& matrix,bool posed,receiver_cull226::V origin)noexcept {
 using receiver_cull226::V;using receiver_cull226::Finite;
 const V local{receiver_bounds229::At<float>(bytes,0),receiver_bounds229::At<float>(bytes,4),receiver_bounds229::At<float>(bytes,8)};
 const double radius=receiver_bounds229::At<float>(bytes,12);
 if(!Finite(local)||!std::isfinite(radius)||radius<0)return {};
 receiver_bounds229::Sphere out{};
 if(posed){
  for(unsigned i=0;i<4;++i)for(unsigned j=0;j<3;++j)if(!std::isfinite(matrix[i*4+j]))return {};
  out.centre={local.x*matrix[0]+local.y*matrix[4]+local.z*matrix[8]+matrix[12],
   local.x*matrix[1]+local.y*matrix[5]+local.z*matrix[9]+matrix[13],
   local.x*matrix[2]+local.y*matrix[6]+local.z*matrix[10]+matrix[14]};
  double largest=0;
  // The infinity norm of A^T A bounds every affine scale/shear. Native6314E0
  // preserves the unscaled radius; max(1, norm) encloses that sphere too.
  for(unsigned i=0;i<3;++i){double row=0;for(unsigned j=0;j<3;++j){double dot=0;for(unsigned k=0;k<3;++k)dot+=double(matrix[i*4+k])*matrix[j*4+k];row+=std::abs(dot);}largest=std::max(largest,row);}
  if(!std::isfinite(largest))return {};
  out.radius=radius*std::max(1.,std::sqrt(largest));
  // Native SSE evaluates the centre in binary32. Enclose its rounding even
  // when large terms cancel to a small centre; final-plane slack alone does
  // not account for those hidden magnitudes. Overflow is unknown, so draw.
  double errorSquared=0;
  for(unsigned j=0;j<3;++j){
   const double magnitude=std::abs(local.x*matrix[j])+std::abs(local.y*matrix[4+j])+std::abs(local.z*matrix[8+j])+std::abs(double(matrix[12+j]));
   if(magnitude>std::numeric_limits<float>::max())return {};
   const double error=8.*std::numeric_limits<float>::epsilon()*magnitude+.001;
   errorSquared+=error*error;
  }
  out.radius+=std::sqrt(errorSquared);
 }else{
  // Position+heading placements are enclosed for every heading; do not guess
  // the native rotation convention or use padding as affine coefficients.
  out.centre=origin;out.radius=std::sqrt(local.x*local.x+local.y*local.y+local.z*local.z)+radius;
  const double magnitude=std::abs(local.x)+std::abs(local.y)+std::abs(local.z)+std::abs(origin.x)+std::abs(origin.y)+std::abs(origin.z);
  if(magnitude>std::numeric_limits<float>::max())return {};
  out.radius+=8.*std::numeric_limits<float>::epsilon()*magnitude+.001;
 }
 out.valid=Finite(out.centre)&&std::isfinite(out.radius)&&out.radius>=0;return out;
}
}
