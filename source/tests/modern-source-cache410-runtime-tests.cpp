#include <atomic>
#include <array>
#include <cassert>
#include <cstdint>
bool modernBackend402=true;std::atomic<bool> addonActive{true};
namespace rage{struct CLightSource{uint32_t mCastShadows,mFlags;std::array<uint32_t,3> rgb;};}
namespace ModelLightShadow20{struct Registry{bool Contains(uint32_t key)const{return key==100;}}registry;}
namespace TrafficSignal{uint32_t KeyIndex(uint32_t key){return key==200?0u:UINT32_MAX;}}
#include "ModernSourceCache410Runtime.inc"
int main(){
 std::array<rage::CLightSource,5> lights{{{100,0x44,{1,2,3}},{200,0x264,{4,5,6}},{300,0x504,{7,8,9}},{100,0x42,{10,11,12}},{200,0x262,{13,14,15}}}};
 const auto before=lights;
 modernBackend402=false;ModernSourceCache410::Reconcile(lights.data(),5);assert(lights[0].mFlags==0x44);
 modernBackend402=true;addonActive=false;ModernSourceCache410::Reconcile(lights.data(),5);assert(lights[0].mFlags==0x44);
 addonActive=true;ModernSourceCache410::Reconcile(lights.data(),641);assert(lights[0].mFlags==0x44);
 ModernSourceCache410::Reconcile(lights.data(),5);
 assert(lights[0].mFlags==0x46&&lights[1].mFlags==0x266&&lights[2].mFlags==0x504);
 assert(lights[3].mFlags==0x40&&lights[4].mFlags==0x260);
 assert(ModernSourceCache410::admitted==2&&ModernSourceCache410::withdrawn==2);
 for(unsigned i=0;i<lights.size();++i)assert(lights[i].mCastShadows==before[i].mCastShadows&&lights[i].rgb==before[i].rgb);
 ModernSourceCache410::Reconcile(lights.data(),5);assert(ModernSourceCache410::admitted==2&&ModernSourceCache410::withdrawn==2);
}
