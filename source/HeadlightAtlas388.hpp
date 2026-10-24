#pragma once
// Unwired sampling-only contract. No map/caster/owner permission is created.
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
namespace headlight_atlas388 {
using U=std::uint32_t;
using Packet=std::array<U,30>;
using Read=bool(*)(U,void*,std::size_t)noexcept;
inline constexpr char PairedSha[]="acb300b0d83c34731101ef882a73520ec0604997612b1b34517fad8b8c1e45f7";
inline constexpr char NewName[]="lightVolumeShadowTexPointHeadlight388";
constexpr U Hash(const char* name)noexcept{U h{};for(;*name;++name){auto c=std::uint8_t(*name);if(c>='A'&&c<='Z')c+=32;h+=c;h+=h<<10;h^=h>>6;}h+=h<<3;h^=h>>11;return h+(h<<15);}
static_assert(Hash("lightVolumeShadowTexPoint")==0x3166e48cu);
inline bool Address(U p,U n)noexcept{return p>=0x10000&&std::uint64_t(p)+n<=UINT32_MAX;}
inline U Word(const std::array<std::uint8_t,0x110>& a,U at)noexcept{U r{};std::memcpy(&r,a.data()+at,4);return r;}
inline float Float(U v)noexcept{return std::bit_cast<float>(v);}
inline bool Candidate(const Packet&p)noexcept{
 if(p[17]!=2||(p[18]&0x104u)!=0x104u||(p[18]&0x200u)||!p[24]||p[24]==UINT32_MAX||p[25]!=UINT32_MAX||
    (p[26]!=UINT32_MAX&&std::bit_cast<std::int32_t>(p[27])>0))return false;
 for(U i=0;i<3;++i)if(!std::isfinite(Float(p[i]))||!std::isfinite(Float(p[8+i])))return false;
 return std::isfinite(Float(p[21]))&&Float(p[21])>0;
}
struct Map {
 U frame{},bank{},source{},slot{};Packet packet{};
 std::array<std::uint8_t,0x110>row{};std::array<U,4>uv{};U inset{};
 // Global frame advancement alone does not change this sampling contract.
 bool operator==(const Map&b)const noexcept{return bank==b.bank&&source==b.source&&slot==b.slot&&packet==b.packet&&row==b.row&&uv==b.uv&&inset==b.inset;}
};
inline bool ValidMap(const Map&m)noexcept{
 if(!Candidate(m.packet)||m.bank>1||m.slot<1||m.slot>7||Word(m.row,0)!=0||Word(m.row,0x28)!=0||
    m.row[0xED]!=1||m.row[0xEC]!=0||Word(m.row,0xFC)!=4||Word(m.row,0xF0)!=UINT32_MAX||
    Word(m.row,0xF8)!=m.packet[24]||Word(m.row,0xE0)!=m.packet[21])return false;
 // Native375 may consume an older rendered pose for this same immutable key.
 // Sampling correction does not grant a map or a new projection: preserve the
 // current native descriptor and require its own lifetime/stability instead.
 for(U i=0;i<3;++i)if(!std::isfinite(Float(Word(m.row,0xC0+i*4)))||!std::isfinite(Float(Word(m.row,0xD0+i*4))))return false;
 const U resolution=Word(m.row,4);if(!resolution||(resolution&(resolution-1))||resolution>65536)return false;
 // Native5268B0 takes inverse resolution from row+4, grid from D9F980,
 // and applies D9D02C * inverseResolution * .25 to its XY offsets.
 const float u=float((m.slot+8)%4)*.25f,v=float((m.slot+8)/4)*.25f;
 if(Float(m.uv[0])!=u||Float(m.uv[1])!=v||Float(m.uv[3])!=.25f)return false;
 const float inset=Float(m.inset)*(.25f/float(resolution));
 return std::isfinite(Float(m.inset))&&Float(m.inset)>=0&&std::isfinite(inset)&&inset<.125f;
}
struct Pass {std::array<U,8>words{};std::array<U,8>states{};bool operator==(const Pass&)const=default;};
struct Program {
 U effect{},definition{},table{},file{},fileName{};std::uint16_t fileIndex{};
 std::array<U,8>header{};std::array<char,64>name{};
 std::array<U,4>original{},added{};std::array<Pass,2>oldPass{},newPass{};
 bool operator==(const Program&)const=default;
};
inline bool Name(const std::array<char,64>&n)noexcept{
 constexpr char wanted[]="deferred_lighting";U i{};for(;i<sizeof(wanted)-1;++i)if(n[i]!=wanted[i])return false;
 return n[i]==0||(n[i]=='.'&&n[i+1]=='f'&&n[i+2]=='x'&&n[i+3]=='c'&&n[i+4]==0);
}
inline bool ValidProgram(const Program&p)noexcept{
 if(!Name(p.name)||(p.header[1]&0xffffu)!=20||(p.header[5]&0xffffu)!=21||(p.header[7]&0xffffu)!=43||
    p.original[0]!=Hash("lightVolumeShadowTexPoint")||p.added[0]!=Hash(NewName)||
    (p.original[3]&0xffffu)!=2||(p.added[3]&0xffffu)!=2)return false;
 constexpr std::array<U,8>states{6,3,0,1,2,0,7,5};
 for(U i=0;i<2;++i){const auto&a=p.oldPass[i];const auto&b=p.newPass[i];
  if(a.words[0]!=(i?6u:3u)||b.words[0]!=a.words[0]||a.words[3]!=17||b.words[3]!=42||
     (a.words[7]&0xffffu)!=4||(b.words[7]&0xffffu)!=4||a.states!=states||b.states!=states)return false;
 }return true;
}
inline bool ReadProgram(Read read,U game,Program&out)noexcept{
 Program p{};std::array<U,8>fileHeader{};
 if(!read(game+0x114E194,&p.effect,4)||!Address(p.effect,0x44)||!read(p.effect+0x18,&p.definition,4)||
    !read(p.effect+0xE,&p.fileIndex,2)||!Address(p.definition,32)||!read(p.definition,p.header.data(),32))return false;
 p.table=p.header[0];
 const std::uint64_t slot=std::uint64_t(game)+0x13F5638+U(p.fileIndex)*4;
 if(slot>UINT32_MAX||!read(U(slot),&p.file,4)||!Address(p.file,40)||!read(p.file,&p.fileName,4)||
    !Address(p.fileName,64)||!read(p.fileName,p.name.data(),64)||!read(p.file+8,fileHeader.data(),32)||fileHeader!=p.header||
    !Address(p.table,20*16)||!read(p.table+9*16,p.original.data(),16)||!read(p.table+19*16,p.added.data(),16))return false;
 for(U i=0;i<2;++i){auto one=[&](const std::array<U,4>&t,Pass&pass){
   return Address(t[2],64)&&read(t[2]+i*32,pass.words.data(),32)&&(pass.words[7]&0xffffu)==4&&
          Address(pass.words[6],32)&&read(pass.words[6],pass.states.data(),32);};
  if(!one(p.original,p.oldPass[i])||!one(p.added,p.newPass[i]))return false;
 }
 if(!ValidProgram(p))return false;out=p;return true;
}
struct Context {bool pending{},gate{};U source{},anchor{},slot{};std::uint64_t nonce{};Map map{};};
inline bool SameInvocation(const Context&c,U anchor,U pointer)noexcept{return c.pending&&c.anchor==anchor&&Address(pointer,1)&&pointer>=0x10028&&pointer-0x28==c.source;}
} // namespace headlight_atlas388
