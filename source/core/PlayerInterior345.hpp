#pragma once
#include <cstdint>
#include <cstring>

// Native-backed player scene evidence only. No source, allocation, geometry,
// activation, map or fallback ownership change follows from capturing it.
namespace player_interior345 {
enum class Scene:uint32_t {Unknown,Exterior,Interior};
struct Inputs {uint32_t frame{},playerIndex{},playerInfoArray{},pedPool{},interiorPool{};};
struct Header {uint32_t storage{},flags{};int32_t size{},stride{},first{},used{};bool operator==(const Header&)const=default;};
static_assert(sizeof(Header)==24);
struct Identity {uint32_t root{},slot{},generation{};Header header{};bool operator==(const Identity&)const=default;};
struct Player {uint32_t index{},info{},ped{};bool operator==(const Player&)const=default;};
struct Room {uint32_t object{},owner{};int32_t index{};bool operator==(const Room&)const=default;};
struct Witness {
 uint32_t frame{};Player player{};Identity ped{},interior{};Room room{};
 uint32_t interiorHandle{};uint16_t pedModel{},interiorModel{};Scene scene=Scene::Unknown;
 bool operator==(const Witness&)const=default;
};
inline bool Range(uint64_t at,uint64_t n) noexcept {return at>=0x10000&&at<0x100000000ull&&n&&n<=0x100000000ull-at;}
template<class Read,class T> bool Copy(Read&& read,uint64_t at,T& out) noexcept {return Range(at,sizeof(out))&&read(at,&out,sizeof(out));}
template<class Read> bool PlayerNow(Read&& read,const Inputs& in,Player& out) noexcept {
 Player p{};
 if(!Copy(read,in.playerIndex,p.index)||p.index>=32||!Copy(read,uint64_t(in.playerInfoArray)+p.index*4u,p.info)||
    !Copy(read,uint64_t(p.info)+0x598,p.ped)||!Range(p.info,0x59c)||!Range(p.ped,0xbc))return false;
 out=p;return true;
}
template<class Read> bool Member(Read&& read,uint32_t global,uint32_t owner,Identity& out) noexcept {
 Identity id{};
 if(!Copy(read,global,id.root)||!Copy(read,id.root,id.header))return false;
 const auto& h=id.header;
 if(h.size<=0||h.size>65536||h.stride<0x34||h.stride>0x10000||
    !Range(h.storage,uint64_t(h.size)*uint32_t(h.stride))||!Range(h.flags,uint32_t(h.size))||owner<h.storage)return false;
 const uint32_t offset=owner-h.storage;
 if(offset%uint32_t(h.stride))return false;
 id.slot=offset/uint32_t(h.stride);uint8_t flag{};
 if(id.slot>=uint32_t(h.size)||!Copy(read,uint64_t(h.flags)+id.slot,flag)||(flag&0x80u))return false;
 id.generation=flag;out=id;return true;
}
template<class Read> bool Fresh(Read&& read,uint32_t global,uint32_t owner,const Identity& before) noexcept {
 Identity after{};return Member(read,global,owner,after)&&after==before;
}
template<class Read> bool Capture(Read&& read,const Inputs& in,Witness& out) noexcept {
 out={};Witness next{};uint32_t type{},againType{},againFrame{};uint16_t againPed{},againInterior{};Player againPlayer{};Room againRoom{};
 if(!Copy(read,in.frame,next.frame)||!PlayerNow(read,in,next.player)||
    !Member(read,in.pedPool,next.player.ped,next.ped)||next.ped.header.stride<0xbc||
    !Copy(read,uint64_t(next.player.ped)+0x28,type)||((type>>6)&15u)!=3u||
    !Copy(read,uint64_t(next.player.ped)+0x2e,next.pedModel)||next.pedModel>=31000||
    !Copy(read,uint64_t(next.player.ped)+0xb0,next.room))return false;
 if(next.room.object&&next.room.index>0){
  if(!Member(read,in.interiorPool,next.room.object,next.interior)||
     !Copy(read,uint64_t(next.room.object)+0x2e,next.interiorModel)||next.interiorModel>=31000)return false;
  next.interiorHandle=(next.interior.slot<<8)|next.interior.generation;next.scene=Scene::Interior;
 }else if(!next.room.object&&(next.room.index==0||next.room.index==-1))next.scene=Scene::Exterior;
 // A partial/doorway state remains Unknown; do not manufacture an exterior
 // observation or borrow an old room/object from a previous frame.
 if(next.scene==Scene::Interior&&(!Fresh(read,in.interiorPool,next.room.object,next.interior)||
    !Copy(read,uint64_t(next.room.object)+0x2e,againInterior)||againInterior!=next.interiorModel))return false;
 if(!Fresh(read,in.pedPool,next.player.ped,next.ped)||!Copy(read,uint64_t(next.player.ped)+0x28,againType)||againType!=type||
    !Copy(read,uint64_t(next.player.ped)+0x2e,againPed)||againPed!=next.pedModel||
    !Copy(read,uint64_t(next.player.ped)+0xb0,againRoom)||againRoom!=next.room||
    !PlayerNow(read,in,againPlayer)||againPlayer!=next.player||!Copy(read,in.frame,againFrame)||againFrame!=next.frame)return false;
 out=next;return true;
}
}
