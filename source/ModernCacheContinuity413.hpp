#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
// Only valid, uncontested static cache entries receive an independent arrival
// envelope. Live-slot handovers cannot erase that still-resident static map.
// Contested entries, actual departures and ordinary native lights pass through.
namespace modern_cache413 {
inline float DistanceFade(float value) noexcept {
 const float t=std::clamp((value-60.f)/20.f,0.f,1.f);
 return t*t*(3.f-2.f*t);
}
struct Resident {uint32_t key{},frame{};float fade=1.f;};
struct Protected {uint32_t key{};int index=-1;float fade=1.f;};
struct Policy {
 std::array<Resident,32> residents{};
 std::array<Protected,16> protectedEntries{};
 uint32_t frame{};
 void Clear() noexcept {*this={};}
 void Begin(uint32_t now) noexcept {frame=now;protectedEntries={};}
 // An absent/temporarily unvalidated submission is not cache eviction. This
 // updates numeric continuity only; it never grants publication authority.
 void KeepResident(uint32_t key) noexcept {
  for(auto& r:residents)if(r.key==key&&uint32_t(frame-r.frame)<=1){r.frame=frame;return;}
 }
 bool Admit(int index,uint32_t key,float value,float waiting,float seconds,float initialFade=1.f) noexcept {
  if(index<0||index>=16||!key||!std::isfinite(value)||value<0||
     !std::isfinite(waiting)||waiting<0||!std::isfinite(seconds)||seconds<0||!std::isfinite(initialFade)||initialFade<0||initialFade>1)return false;
  Resident* resident=nullptr;
  for(auto& r:residents)if(r.key==key){resident=&r;break;}
  if(!resident)resident=&*std::max_element(residents.begin(),residents.end(),
   [&](const auto& a,const auto& b){return uint32_t(frame-a.frame)<uint32_t(frame-b.frame);});
  // Losing cache residency is a genuine new admission, unlike losing a live
  // overlay. Retain continuity across cache-index moves in adjacent frames.
  if(resident->key!=key||uint32_t(frame-resident->frame)>1)*resident={key,frame,initialFade};
  resident->frame=frame;resident->fade=std::max(0.f,resident->fade-std::min(seconds,.1f)/.4f);
  if(waiting<value)return false;
  protectedEntries[index]={key,index,std::max(resident->fade,DistanceFade(value))};
  return true;
 }
 const Protected* Find(uint32_t key,int index) const noexcept {
  if(index<0||index>=16||!key)return nullptr;
  const auto& p=protectedEntries[index];return p.key==key&&p.index==index?&p:nullptr;
 }
 float Retain(uint32_t key,int index,float noted,float native) const noexcept {
  if(!Find(key,index)||!std::isfinite(noted)||noted<0||!std::isfinite(native)||native<0)return native;
  // The native helper has already noted the unprotected visual priority once.
  // This is its existing cache-retention multiplier, independently of whether
  // its combined release state was completed by a live-slot handover.
  return std::min(native,noted*.1f);
 }
};
}
