#include "ModelProjectionOwnership409.hpp"
#include "NativeClassDomains105.hpp"
#include <cassert>
#include <bit>
#include <iostream>
using Packet=native_projection66::Packet;
Packet Light(float x){Packet p{};p[8]=std::bit_cast<uint32_t>(x);p[12]=std::bit_cast<uint32_t>(.7f);p[16]=std::bit_cast<uint32_t>(2.f);p[17]=0;p[18]=0x200;p[21]=std::bit_cast<uint32_t>(12.f);return p;}
int main(){
 native_class_domains105::Registry<2> tiny;assert(tiny.Init({0x10000,0x20000,0x30000,0x40000}));
 unsigned stableCalls{},projectionCalls{};
 auto stable=[&](Packet& p)noexcept{++stableCalls;p[24]=0x50000;p[18]|=4;return true;};
 auto projection=[&](Packet& p)noexcept{++projectionCalls;const auto key=tiny.Observe(p,1,[](uint32_t){return false;});if(key){p[24]=key;p[18]|=4;}return key!=0;};
 // Movement of one authenticated model keeps its emitter ID without consuming
 // projection tokens. Colour/intensity/position remain the original values.
 for(unsigned i=0;i<20;++i){auto p=Light(float(i));const auto original=p;const auto r=model_projection409::Route(p,true,true,false,stable,projection);assert(r.issued&&r.stableAttempted&&p[24]==0x50000&&(p[18]&6u)==6u);p[24]=0;p[18]&=~6u;assert(p==original);}
 assert(stableCalls==20&&projectionCalls==0&&tiny.Used()==0);
 // Ordinary and legacy sources still follow their established projection
 // domain, including its bounded exhaustion/refusal behaviour.
 for(unsigned i=0;i<3;++i){auto p=Light(float(i));const auto r=model_projection409::Route(p,false,true,false,stable,projection);assert(!r.stableAttempted&&r.issued==(i<2));}
 assert(tiny.Used()==2&&stableCalls==20&&projectionCalls==3);
 // A stable-owner refusal cannot silently become an unrelated projection ID.
 {auto p=Light(9);const auto before=p;const auto calls=projectionCalls;const auto r=model_projection409::Route(p,true,true,false,[](Packet&)noexcept{return false;},projection);assert(!r.issued&&r.stableAttempted&&p==before&&projectionCalls==calls);}
 {auto p=Light(1);const auto calls=stableCalls;const auto r=model_projection409::Route(p,true,false,false,stable,projection);assert(!r.stableAttempted&&stableCalls==calls);}
 // Explicitly relocated fixture projections retain their placement authority.
 {auto p=Light(99);unsigned placed{};const auto calls=stableCalls;const auto r=model_projection409::Route(p,true,true,true,stable,[&](Packet& v)noexcept{++placed;v[24]=0x60000;return true;});assert(r.issued&&!r.stableAttempted&&placed==1&&stableCalls==calls&&p[24]==0x60000);}
 std::cout<<"modern stable model identity, metadata preservation, refusal, legacy domains and relocated ownership passed; runtime visual verification pending\n";
}
