#include "ModernSourceCache410.hpp"
#include <array>
#include <cassert>
#include <cstdint>
int main(){
 using modern_source410::Flags;
 // In a crowded queue, permit native cached scenery without taking authority
 // over the seven dynamic slots or changing any unrelated packet fields.
 struct Packet{uint32_t flags,key;std::array<uint32_t,30> illumination;};
 Packet before{0x204u,0x123400u,{1,2,3,4,5,6}},after=before;
 after.flags=Flags(before.flags,true,true,false);
 assert(after.flags==0x206u&&after.key==before.key&&after.illumination==before.illumination);
 assert(Flags(0x204u,true,false,true)==0x206u);
 // Failed current validation already cleared bit4: do not leave static cache
 // authority behind, including a source withdrawn after a previous frame.
 assert(Flags(0x202u,true,true,false)==0x200u);
 assert(Flags(0x202u,true,false,true)==0x200u);
 for(uint32_t f=0;f<0x1000;++f){
  assert(Flags(f,false,true,true)==f); // qualified legacy behavior
  assert(Flags(f,true,false,false)==f); // native, vehicle, unknown projection
  assert((Flags(f,true,true,false)&~6u)==(f&~6u));
 }
 // Eligibility is repeatable; it cannot compound brightness or toggle a
 // surviving source's flags on successive frames.
 assert(Flags(Flags(0x204u,true,true,false),true,true,false)==0x206u);
}
