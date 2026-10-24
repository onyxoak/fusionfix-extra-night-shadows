// Opt-in scene witness, captured once at a caller-authenticated frame boundary.
// The reusable numeric reader makes no native calls. This file changes no lights.
#include "core/PlayerInteriorBinding345.hpp"
namespace PlayerInterior345 {
bool requested=false,prepared=false;
player_interior345::Inputs inputs{};
std::atomic_flag lock=ATOMIC_FLAG_INIT;
player_interior345::Witness cached{};
bool valid=false,seenFrame=false;uint32_t lastFrame{};
std::atomic<uint32_t> captures{},refused{};
bool TryCurrent(uint32_t frame,player_interior345::Witness& out) noexcept {
 out={};if(!requested||!prepared||!addonActive.load(std::memory_order_acquire)||lock.test_and_set(std::memory_order_acquire))return false;
 const bool current=valid&&cached.frame==frame;
 if(current)out=cached;
 lock.clear(std::memory_order_release);return current;
}
// Caller supplies its already-authenticated owner/frame boundary. This is
// reusable before native producer copying; it is not tied to allocation order.
void CaptureAtBoundary(uint32_t owner,uint32_t frame) noexcept {
 if(!requested||!prepared||!owner||owner!=GetCurrentThreadId()||!addonActive.load(std::memory_order_acquire))return;
 if(lock.test_and_set(std::memory_order_acquire))return;
 struct Release {~Release(){lock.clear(std::memory_order_release);}}release;
 if(seenFrame&&lastFrame==frame)return;
 // Repeated producer calls in this frame do only integer/thread/lock checks;
 // they do not save FP state, establish permission scopes or read native data.
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 const traffic_signal::fresh_page::Operation44 pages345(32);const immediate_region33::Scope regions345;
 seenFrame=true;lastFrame=frame;valid=false;cached={};
 uint32_t current{};
 const auto read=[](uint64_t at,void* out,size_t n) noexcept {return player_interior345::Range(at,n)&&Liberty20::Copy(uintptr_t(at),out,n);};
 if(!player_interior345::Copy(read,inputs.frame,current)||current!=frame||
    !player_interior345::Capture(read,inputs,cached)||cached.frame!=frame){cached={};++refused;return;}
 valid=true;++captures;
}
void CaptureSelectionBoundary() noexcept {
 // The existing selection hook established one owner before invoking the
 // sources callback. Do not capture a nested or foreign-thread selection.
 if(!requested||!prepared||!PlayerShadowAllocation::Enabled()||
    PlayerShadowAllocation::unsupportedThread.load(std::memory_order_relaxed))return;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 const traffic_signal::fresh_page::Operation44 pages345(8);const immediate_region33::Scope regions345;
 uint32_t frame{};
 if(!inputs.frame||!Liberty20::Copy(inputs.frame,&frame,4))return;
 CaptureAtBoundary(PlayerShadowAllocation::ownerThread.load(std::memory_order_relaxed),frame);
}
void Disable() noexcept {
 prepared=false;
 if(!lock.test_and_set(std::memory_order_acquire)){cached={};valid=seenFrame=false;lock.clear(std::memory_order_release);}
}
#ifndef PLAYER_INTERIOR345_CALLBACK_TEST
void Prepare(std::span<const uint8_t> image) noexcept {
 if(!requested)return;
 try {
  Require(original&&CShadows::pFrameCounter&&image.size()==original->bytes.size(),"player_scene345_image_missing");
  Require(reinterpret_cast<uintptr_t>(CPlayer::getLocalPlayerPed)==game+0x53f050,"player_scene345_local_getter_changed");
  // Steam restores low-RVA helpers after launch. Match the actual normalized
  // native implementations, including relocation operands and index arithmetic.
  Require(player_interior345::Bind(image,uint32_t(game),uint32_t(reinterpret_cast<uintptr_t>(CShadows::pFrameCounter)),inputs),
   "player_scene345_native_body_or_globals_changed");
  prepared=true;
 }catch(...){prepared=false;inputs={};Event(1,"PLAYER_SCENE345_REFUSED","native_room_or_lifetime_binding_unavailable");}
}
#endif
}
