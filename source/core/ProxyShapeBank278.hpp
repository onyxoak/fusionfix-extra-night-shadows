#pragma once
// GPL-3.0. Constant-only upload layout for the ordered proxy278 prop stream.
#include "ProxyShadowShapes278.hpp"
#include "ShadowFloatingPointState.hpp"
namespace proxy278 {
using ShapeBank=std::array<std::array<float,4>,24>;
// Paired shaders use the two spare lanes of the existing c155 vector. Keep
// c143..150 unchanged for the unpaired vehicle fallback. Paired344 places
// the decoded radius in the draw-local C149.Y after this decode. These are the exact
// original shader operations, rounded after each binary32 operation; moving
// their uniform decode does not change the record count or GPU resources.
inline void DecodeCarAuxiliary(float encoded,std::array<float,2>& output) noexcept {
 fusionfix::shadows::FloatingPointState preserve;
 volatile float half=encoded*.5f;
 // The shader FRC model subtracts a positive integer zero. C/C++ floor
 // preserves negative zero, so normalize that intermediate explicitly;
 // retain the sign on the input and on every subsequent binary32 operation.
 volatile float whole=std::floor(half);
 if(whole==0.f)whole=0.f;
 volatile float fraction=half-whole;
 volatile float integer=half-fraction;
 volatile float inflation=fraction+fraction;
 volatile float taper=integer*.0500000007f;
 // Publish to memory before FXRSTOR restores caller XMM registers. Returning
 // a floating aggregate can otherwise leave a compiler-held return lane live
 // across that restoration. The output is consumed by address for upload.
 volatile float* destination=output.data();
 destination[0]=inflation;destination[1]=taper;
}
// Three interleaved banks keep record order 0,1,2,... across four shader
// iterations. Each bank has four A rows followed by four B rows. Reject every
// nonfinite lane, including inactive input, before one-hot DP4 selection can
// multiply it by zero. Failed packets publish an entirely cleared bank.
inline bool PackShapeBank(std::span<const Shape> shapes,ShapeBank& output) noexcept {
 output={};
 if(shapes.size()>12)return false;
 for(const auto& shape:shapes)for(const auto& vector:{shape.a,shape.b})
  for(float value:vector)if(!std::isfinite(value))return false;
 for(unsigned record=0;record<shapes.size();++record){
  const unsigned bank=record%3,column=record/3;
  for(unsigned lane=0;lane<4;++lane){
   output[bank*8+lane][column]=shapes[record].a[lane];
   output[bank*8+4+lane][column]=shapes[record].b[lane];
  }
 }
 return true;
}
}
