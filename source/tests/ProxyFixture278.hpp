#pragma once
#include "core/ProxyCapture278.hpp"
#include <functional>
#include <vector>
#include <cassert>
namespace fixture278 {
struct Memory {
 static constexpr uint32_t Begin=0x10000,End=0xa0000;
 static constexpr proxy278::Inputs Inputs{0x10004,0x10000,0x60000};
 std::vector<uint8_t> bytes=std::vector<uint8_t>(End-Begin);
 std::function<void(uint64_t)> observe{};
 template<class T> void Put(uint32_t at,const T& value){assert(at>=Begin&&uint64_t(at)+sizeof(T)<=End);std::memcpy(bytes.data()+at-Begin,&value,sizeof(T));}
 template<class T> T Get(uint32_t at)const {T value{};assert(at>=Begin&&uint64_t(at)+sizeof(T)<=End);std::memcpy(&value,bytes.data()+at-Begin,sizeof(T));return value;}
 bool Read(uint64_t at,void* out,size_t count){if(observe)observe(at);if(at<Begin||at+count>End)return false;std::memcpy(out,bytes.data()+at-Begin,count);return true;}
 void Reset(){
  bytes.assign(End-Begin,0);observe={};
  Put(Inputs.object,uint32_t(0x11000));Put(Inputs.ped,uint32_t(0x11040));
  Put(0x11000,proxy278::Pool32{0x20000,0x40000,20,0x320,0,0});
  Put(0x11040,proxy278::Pool32{0x30000,0x41000,8,0x400,0,0});
  for(unsigned n=0;n<20;++n)Put(0x40000+n,uint8_t(0x80));
  for(unsigned n=0;n<8;++n)Put(0x41000+n,uint8_t(0x80));
  Put(Inputs.models+7*4,uint32_t(0x90000));Put(0x90020,proxy278::V{-1,-1,0});Put(0x90030,proxy278::V{1,1,2});Put(0x9003c,uint32_t(0));
 }
 void Entity(bool object,unsigned slot,float x,float z=1.f){
  const uint32_t owner=(object?0x20000:0x30000)+slot*(object?0x320:0x400);
  const uint32_t matrix=(object?0x50000:0x58000)+slot*0x80;
  Put((object?0x40000:0x41000)+slot,uint8_t(1));
  Put(owner+0x20,matrix);Put(owner+0x28,uint32_t((object?4:3)<<6));Put(owner+0x2e,int16_t(7));
  proxy278::Pose pose{};pose[0]=pose[5]=pose[10]=pose[15]=1;pose[12]=x;pose[14]=object?0.f:z;Put(matrix,pose);
 }
};
}
