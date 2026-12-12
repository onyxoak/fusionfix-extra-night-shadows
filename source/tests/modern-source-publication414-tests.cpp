#include "ModelProjectionOwnership409.hpp"
#include "NativeProjectionRegistry66.hpp"
#include "TrafficSignalRegistry.hpp"
#include "TrafficSignalBrightness164.hpp"
#include <cassert>
#include <bit>
#include <cstring>
int main(){
 using Packet=native_projection66::Packet;
 for(bool modern:{false,true}){
  Packet input{},destination{};input[17]=0;input[18]=0x51;input[21]=std::bit_cast<uint32_t>(30.f);input[16]=std::bit_cast<uint32_t>(2.f);
  unsigned originalCalls{},assignCalls{};
  const auto result=native_projection66::ConstructOwned(destination.data(),[&](void* output)noexcept{
   ++originalCalls;std::memcpy(output,input.data(),sizeof(input));return 123u;
  },[&](Packet& packet)noexcept{
   const auto registerFresh=[](Packet& p)noexcept{p[24]=0x700000;p[18]|=4u;return true;};
   const auto route=model_projection409::Route(packet,modern,true,false,registerFresh,registerFresh);assert(route.issued);
  },[&](void* output,const void* source)noexcept{
   ++assignCalls;const auto& packet=*static_cast<const Packet*>(source);
   // This is the first copy visible to native submission, before any queued
   // manager callback. It must already carry the intended complete request.
   assert((packet[18]&6u)==(modern?6u:4u));std::memcpy(output,source,sizeof(Packet));
  });
  assert(result==123&&originalCalls==1&&assignCalls==1);
  destination[18]=input[18];destination[24]=0;assert(destination==input);
  traffic_signal::Registry<8> registry;assert(registry.Configure(0x100000,0x200000));
  const traffic_signal::Identity id{1,2,3,4,5,6,7};auto entry=registry.Observe(id,10,0,true);
  std::array<uint32_t,17> args{};args[2]=2;args[3]=0x200;args[8]=std::bit_cast<uint32_t>(2.f);const float rgb[]{1,0,0};
  assert(traffic_signal::ApplySignalSpill164(registry,entry.index,id,10,0x921029,0,false,args.data(),rgb,modern));
  assert((args[3]&6u)==(modern?6u:4u)&&args[16]);assert(std::bit_cast<float>(args[8])==2.f*1.05f);
  const auto before=args;assert(!traffic_signal::ApplySignalSpill164(registry,entry.index,id,10,0x921029,0,false,args.data(),rgb,modern));assert(args==before);
 }
}
