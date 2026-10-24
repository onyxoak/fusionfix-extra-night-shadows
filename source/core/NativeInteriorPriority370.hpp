#pragma once
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace native_interior370 {
using Packet=std::array<uint32_t,30>;
using Cache=std::array<std::array<uint32_t,2>,8>;
struct Proof {Packet packet{};uint32_t index{};bool valid{};};
// Selection invocation only. These copied values rank existing native requests;
// they grant no source/map/caster/consumer permission or persistent ownership.
struct Scope {
 uint32_t frame{},thread{},ped{},interior{},room{},bank{},count{};
 Cache cache{};std::array<Proof,8> proofs{};bool valid{};
};
inline bool Context(const Scope& s,uint32_t frame,uint32_t thread,uint32_t bank,uint32_t count) noexcept {
 return s.valid&&s.frame==frame&&s.thread==thread&&thread&&s.ped>=0x10000&&s.interior&&
  int32_t(s.interior)>0&&s.room>0&&s.room<=127&&s.bank==bank&&s.count==count&&bank>=0x10000&&
  count&&count<=640&&uint64_t(bank)+uint64_t(count)*128<=0x100000000ull;
}
inline bool Qualifies(const Scope& s,const Packet& p,unsigned index,bool privateKey,bool ambiguous) noexcept {
 const auto key=p[24],slot=p[25];
 if(!s.valid||index>=s.count||privateKey||ambiguous||!key||key==UINT32_MAX||slot>=8||
    (p[17]!=0&&p[17]!=2)||(p[18]&6u)!=6u||(p[18]&0x500u)||
    p[26]!=s.interior||int32_t(p[27])<=0||int32_t(p[27])>127||s.cache[slot][1]!=key)return false;
 unsigned matches=0;for(const auto& row:s.cache)matches+=row[1]==key;
 if(matches!=1)return false;
 const float radius=std::bit_cast<float>(p[21]),intensity=std::bit_cast<float>(p[16]);
 if(!std::isfinite(radius)||radius<=0||!std::isfinite(intensity)||intensity<=0)return false;
 bool emission=false;for(unsigned i=12;i<15;++i){const float v=std::bit_cast<float>(p[i]);if(!std::isfinite(v))return false;emission|=v>0;}
 for(unsigned i:{8u,9u,10u})if(!std::isfinite(std::bit_cast<float>(p[i])))return false;
 return emission;
}
inline bool Remember(Scope& s,const Packet& p,unsigned index,bool privateKey,bool ambiguous) noexcept {
 if(!Qualifies(s,p,index,privateKey,ambiguous))return false;
 auto& proof=s.proofs[p[25]];
 if(proof.valid&&(proof.index!=index||proof.packet!=p)){s.valid=false;return false;}
 proof={p,index,true};return true;
}
inline bool SameProof(const Scope& s,const Packet& p,unsigned index) noexcept {
 return p[25]<8&&s.proofs[p[25]].valid&&s.proofs[p[25]].index==index&&s.proofs[p[25]].packet==p;
}
}
