#define NOMINMAX
#include <cassert>
#include <iostream>
#include "core/ProxyShadowShapes278.hpp"
int main(){
 using namespace proxy278;
 Source a{};a.packet[25]=UINT32_MAX;auto b=a;b.packet[25]=3;
 assert(!SameRetentionSource279(a,b)); // No issuer: unknown sources do not merge.
 a.issuer={0x20000,1,1,0x11000,7,0x20000,0x40000,0x320,20};b.issuer=a.issuer;
 assert(SameRetentionSource279(a,b)); // Native cache assignment can change.
 for(unsigned word=0;word<32;++word){if(word==12||word==13||word==14||word==16||word==25)continue;auto changed=b;changed.packet[word]^=1;
  assert(!SameRetentionSource279(a,changed));}
 auto recycled=b;++recycled.issuer.generation;assert(!SameRetentionSource279(a,recycled));
 auto moved=b;++moved.issuer.owner;assert(!SameRetentionSource279(a,moved));
 auto replacement=b;++replacement.issuer.model;assert(!SameRetentionSource279(a,replacement));
 auto slot=b;++slot.issuer.slot;assert(!SameRetentionSource279(a,slot));
 Light light{};light.position={0,0,8};light.radius=30;light.key=9;light.source=a;
 std::array<Prop,2> props{};
 for(unsigned n=0;n<2;++n){Pose pose{};pose[0]=pose[5]=pose[10]=pose[15]=1;pose[12]=2.f+float(n);
  const Identity caster{0x30000+n*0x320,n,1,0x12000,7,0x30000,0x42000,0x320,20};
  assert(Build(props[n],pose,{-1,-1,0},{1,1,2},0,caster,false));}
 Settings settings;settings.perLight=1;Selector selector;
 assert(selector.Select(light,props,{}, {},{},100,settings).props[0]==0);
 std::swap(props[0].centre,props[1].centre);light.source=b;light.cached=true;
 const auto held=selector.Select(light,props,{}, {},{},116,settings);
 assert(held.propCount==1&&held.props[0]==0);
 light.source=recycled;
 const auto fresh=selector.Select(light,props,{}, {},{},132,settings);
 assert(fresh.propCount==1&&fresh.props[0]==1);
 std::cout<<"Cache and photometry changes retain authenticated emitters; unknown/recycled/moved sources and all geometry/room fields stay distinct.\n";
 return 0;
}
