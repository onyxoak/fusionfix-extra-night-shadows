#pragma once
// GPL-3.0. Bounded copied-entity capture for the constant-only proxy backend.
#include "ProxyShapeBank278.hpp"
#include <cstring>
namespace proxy278 {
struct Pool32 {
 uint32_t storage{},flags{};int32_t size{},stride{},first{},used{};
 bool operator==(const Pool32&)const=default;
};
static_assert(sizeof(Pool32)==24);
struct PoolView {uint32_t root{};Pool32 header{};bool operator==(const PoolView&)const=default;};
struct Inputs {uint32_t ped{},object{},models{};};
inline bool Range(uint64_t address,uint64_t size) noexcept {
 return address>=0x10000&&address<0x100000000ull&&size&&size<=0x100000000ull-address;
}
template<class Read> bool ReadPool(Read&& read,uint32_t global,bool object,PoolView& out) noexcept {
 out={};uint32_t root{};Pool32 h{};
 if(!Range(global,4)||!read(global,&root,4)||!Range(root,sizeof(h))||!read(root,&h,sizeof(h))||
    h.size<=0||h.size>4096||h.stride<(object?0x214:0x34)||h.stride>0x10000||
    (object&&h.stride!=0x320)||!Range(h.storage,uint64_t(h.size)*uint32_t(h.stride))||
    !Range(h.flags,uint32_t(h.size)))return false;
 out={root,h};return true;
}
inline Identity EntityIdentity(const PoolView& p,uint32_t slot,uint8_t flag,uint32_t model) noexcept {
 return {p.header.storage+slot*uint32_t(p.header.stride),slot,flag,p.root,model,
         p.header.storage,p.header.flags,uint32_t(p.header.stride),uint32_t(p.header.size)};
}
struct EntityCopy {Identity id{};Pose pose{};V lo{},hi{};uint32_t hash{},flags{};};
template<class Read> bool ReadEntity(Read&& read,uint32_t global,uint32_t models,bool object,
                                    const PoolView& pool,uint32_t slot,EntityCopy& out,
                                    const V* focus=nullptr,float maximumDistanceSquared=0.f) noexcept {
 out={};const auto& h=pool.header;
 if(slot>=uint32_t(h.size))return false;
 const uint32_t owner=h.storage+slot*uint32_t(h.stride);
 uint8_t flag{},againFlag{};std::array<uint8_t,0x34> body{},againBody{};
 if(!read(uint64_t(h.flags)+slot,&flag,1)||(flag&0x80)||!read(owner,body.data(),body.size()))return false;
 uint32_t matrix{},type{};int16_t model{};
 std::memcpy(&matrix,body.data()+0x20,4);std::memcpy(&type,body.data()+0x28,4);std::memcpy(&model,body.data()+0x2e,2);
 if(model<0||model>=31000||((type>>6)&15)!=(object?4u:3u))return false;
 Pose raw{},againRaw{};
 if(matrix){if(!Range(matrix,sizeof(raw))||!read(matrix,raw.data(),sizeof(raw)))return false;}
 else {
  if(object)return false;
  raw[0]=raw[5]=raw[10]=raw[15]=1.f;
  std::memcpy(raw.data()+12,body.data()+0x10,12);
 }
 auto pose=raw;pose[3]=pose[7]=pose[11]=0.f;pose[15]=1.f;
 for(float x:pose)if(!std::isfinite(x))return false;
 // The caller already rejects this exact copied origin outside its radius.
 // Reject it before model/bounds reads; accepted entities still execute every
 // original slot/header/model/pose witness below. No cached pointer grants life.
 if(focus&&Finite(*focus)&&std::isfinite(maximumDistanceSquared)&&maximumDistanceSquared>=0.f&&
    vehicle_box216::D2(V{pose[12],pose[13],pose[14]},*focus)>maximumDistanceSquared)return false;
 uint32_t info{},hash{},flags{};V lo{},hi{};
 const uint64_t modelSlot=uint64_t(models)+uint32_t(model)*4;
 if(object&&(!Range(modelSlot,4)||!read(modelSlot,&info,4)||!Range(info,0x40)||
    !read(uint64_t(info)+0x20,&lo,sizeof(lo))||!read(uint64_t(info)+0x30,&hi,sizeof(hi))||
    !read(uint64_t(info)+0x3c,&hash,4)||!read(uint64_t(owner)+0x210,&flags,4)))return false;
 PoolView again{};
 if(!ReadPool(read,global,object,again)||again!=pool||!read(uint64_t(h.flags)+slot,&againFlag,1)||againFlag!=flag||
    !read(owner,againBody.data(),againBody.size())||againBody!=body)return false;
 if(matrix&&(!read(matrix,againRaw.data(),sizeof(againRaw))||std::memcmp(raw.data(),againRaw.data(),sizeof(raw))))return false;
 if(object){uint32_t againInfo{},againHash{},againFlags{};V againLo{},againHi{};
  if(!read(modelSlot,&againInfo,4)||againInfo!=info||!read(uint64_t(info)+0x20,&againLo,sizeof(againLo))||
     !read(uint64_t(info)+0x30,&againHi,sizeof(againHi))||std::memcmp(&lo,&againLo,sizeof(lo))||std::memcmp(&hi,&againHi,sizeof(hi))||
     !read(uint64_t(info)+0x3c,&againHash,4)||againHash!=hash||!read(uint64_t(owner)+0x210,&againFlags,4)||againFlags!=flags)return false;
 }
 // Close the slot/header witness after every payload/model read, too.
 if(!ReadPool(read,global,object,again)||again!=pool||!read(uint64_t(h.flags)+slot,&againFlag,1)||againFlag!=flag)return false;
 out={EntityIdentity(pool,slot,flag,uint32_t(model)),pose,lo,hi,hash,flags};return true;
}
template<class Read> bool ValidateIdentity(Read&& read,uint32_t global,bool object,const Identity& id) noexcept {
 PoolView pool{},again{};uint8_t flag{},tail{};uint16_t model{},lastModel{};uint32_t type{};
 if(!Valid(id)||!ReadPool(read,global,object,pool)||pool.root!=id.pool||
    pool.header.storage!=id.storage||pool.header.flags!=id.flags||uint32_t(pool.header.stride)!=id.stride||
    uint32_t(pool.header.size)!=id.size||id.slot>=id.size||uint64_t(id.storage)+uint64_t(id.slot)*id.stride!=id.owner||
    !read(uint64_t(id.flags)+id.slot,&flag,1)||flag!=id.generation||flag&0x80||
    !read(uint64_t(id.owner)+0x2e,&model,2)||model!=id.model||
    !read(uint64_t(id.owner)+0x28,&type,4)||((type>>6)&15)!=(object?4u:3u))return false;
 return ReadPool(read,global,object,again)&&again==pool&&read(uint64_t(id.flags)+id.slot,&tail,1)&&tail==flag&&
        read(uint64_t(id.owner)+0x2e,&lastModel,2)&&lastModel==model;
}
struct Snapshot {
 uint32_t list{},sequence{},tick{},frame{},propCount{},pedCount{};V focus{};
 std::array<Prop,512> props{};std::array<Ped,96> peds{};
};
inline bool InsideCar(const vehicle_box216::Car& car,V position) noexcept {
 if(!Finite(position)||!Finite(car.centre)||!std::isfinite(car.fx)||!std::isfinite(car.fy)||
    !std::isfinite(car.length)||!std::isfinite(car.width)||!std::isfinite(car.height)||
    car.length<=0||car.width<=0||car.height<=0)return false;
 const auto delta=Sub(position,car.centre);
 return std::abs(delta.x*car.fx+delta.y*car.fy)<car.length&&
        std::abs(delta.x*car.fy-delta.y*car.fx)<car.width&&std::abs(delta.z)<car.height+.5f;
}
// Copied geometry is rejection-only. A possible overlap still requires the
// original current-generation check immediately before suppressing the capsule.
template<class Validate> bool InsideFreshCar305(const vehicle_box216::Car& car,V position,Validate&& validate) noexcept {
 return InsideCar(car,position)&&validate(car);
}
inline bool Usable(const Snapshot& s,uint32_t list,uint32_t frame,uint32_t now) noexcept {
 return list&&s.list==list&&s.sequence&&now-s.tick<150u&&frame-s.frame<=3u&&
        s.propCount<=s.props.size()&&s.pedCount<=s.peds.size()&&Finite(s.focus);
}
template<class T,size_t N> void KeepNearest(std::array<T,N>& out,unsigned& count,std::array<float,N>& scores,
                                           const T& value,float score) noexcept {
 if(!std::isfinite(score))return;
 unsigned at=count;
 if(count<N)++count;
 else {at=unsigned(std::max_element(scores.begin(),scores.end())-scores.begin());if(score>=scores[at])return;}
 scores[at]=score;out[at]=value;
}
template<class Read> bool CaptureEntities(Read&& read,const Inputs& input,Snapshot& next,const Settings& settings) noexcept {
 PoolView objects{},peds{},again{};std::array<float,512> propScores{};std::array<float,96> pedScores{};
 next.propCount=next.pedCount=0;
 if(!Finite(next.focus)||!ReadPool(read,input.object,true,objects)||!ReadPool(read,input.ped,false,peds))return false;
 for(uint32_t i=0;i<uint32_t(objects.header.size);++i){EntityCopy e{};
  if(!ReadEntity(read,input.object,input.models,true,objects,i,e,&next.focus,settings.distance*settings.distance))continue;
  const V position{e.pose[12],e.pose[13],e.pose[14]};const float distance=vehicle_box216::D2(position,next.focus);
  if(distance>settings.distance*settings.distance)continue;
  Prop p{};if(!Build(p,e.pose,e.lo,e.hi,e.hash,e.id,(e.flags&0x800)!=0,settings))continue;
  KeepNearest(next.props,next.propCount,propScores,p,distance);
 }
 for(uint32_t i=0;i<uint32_t(peds.header.size);++i){EntityCopy e{};
  if(!ReadEntity(read,input.ped,input.models,false,peds,i,e,&next.focus,80.f*80.f))continue;
  Ped p{{e.pose[12],e.pose[13],e.pose[14]},e.id};const float distance=vehicle_box216::D2(p.position,next.focus);
  if(distance>80.f*80.f)continue;
  KeepNearest(next.peds,next.pedCount,pedScores,p,distance);
 }
 if(!ReadPool(read,input.object,true,again)||again!=objects||!ReadPool(read,input.ped,false,again)||again!=peds){next.propCount=next.pedCount=0;return false;}
 return true;
}
struct Upload {
 std::array<std::array<float,4>,29> rows{};std::array<float,4> marker{};
};
inline bool MakeUpload(const Snapshot& s,const Selection& selected,const Settings& settings,
                        const std::array<float,2>& carAuxiliary,Upload& output) noexcept {
 output={};if(selected.pedCount>4||selected.propCount>12||selected.shapeCount>12||
              s.pedCount>96||s.propCount>512)return false;
 if(!(std::isfinite(settings.pedRadius)&&settings.pedRadius>0&&std::isfinite(settings.pedHeight)&&settings.pedHeight>0&&
      std::isfinite(settings.pedFootBelow)&&std::isfinite(carAuxiliary[0])&&std::isfinite(carAuxiliary[1])))return false;
 Upload next{};next.rows[4]={settings.pedRadius,-(settings.pedRadius+.3f),carAuxiliary[0],carAuxiliary[1]};
 for(unsigned i=0;i<selected.pedCount;++i){if(selected.peds[i]>=s.pedCount)return false;const auto& p=s.peds[selected.peds[i]];
  if(!Valid(p.id)||!Finite(p.position))return false;
  next.rows[i]={p.position.x,p.position.y,p.position.z-settings.pedFootBelow,settings.pedHeight};
 }
 std::array<Shape,12> shapes{};unsigned count=0;
 for(unsigned i=0;i<selected.propCount;++i){if(selected.props[i]>=s.propCount)return false;const auto& p=s.props[selected.props[i]];
  if(!Valid(p.id)||!p.count||p.count>2||p.count>12-count)return false;
  for(unsigned n=0;n<p.count;++n)shapes[count++]=p.shapes[n];
 }
 if(count!=selected.shapeCount)return false;
 ShapeBank packed{};if(!PackShapeBank(std::span(shapes.data(),count),packed))return false;
 for(unsigned i=0;i<24;++i)next.rows[5+i]=packed[i];
 for(const auto& row:next.rows)for(float f:row)if(!std::isfinite(f))return false;
 next.marker={278.f,-278.f,float(selected.pedCount),float(count)};output=next;return true;
}
}
