#include "standalone-pe.hpp"
#include "core/NativeCachedIndoor368.hpp"
#include "NativeStoreMachine369.hpp"
#include <cstdio>

int main(int argc,char** argv){
 assert(argc==2);onyxoak::pe::Image image(onyxoak::pe::Read(argv[1]));
 using namespace native_cached368;using namespace model_effect_observer;
 unsigned cases=0,mutations=0;
 for(uint32_t site:{WrapperPoint,DirectPoint,model_light_submission20::WrapperSpot,model_light_submission20::DirectSpot}){
  const auto abi=model_light_submission20::Layout(site);
  for(unsigned padding:{0u,4u,8u,12u})for(uint32_t flags:{6u,7u,14u,15u,0x67u,0x6fu}){
   Pending p{};p.armed=true;p.site=site;p.thread=77;
   p.invocation={10,93,0x800600,0x25000000,0x220000,0x220100,0x220200,9,0x210000,0x25000009,true,true,true,false};
   p.words[0]=p.invocation.effect;p.words[1]=abi.type;p.words[2]=flags;
   p.words[3]=0x11220000;p.words[4]=0x11220010;p.words[5]=0x11220020;p.words[6]=0x11220030;
   p.words[7]=std::bit_cast<uint32_t>(8.f);p.words[10]=std::bit_cast<uint32_t>(4.f);
   p.words[abi.words-3]=12550;p.words[abi.words-2]=1;p.words[abi.words-1]=p.invocation.proposedKey;
   const auto o=native_store_machine369::Run(image.bytes,p.words,abi.words==16,padding);
   p.arguments=o.arguments;
   native_projection66::ConstructorContext c{};c.caller=0x400000+o.caller;c.returnSlot=o.returnSlot;c.destination=o.destination;
   c.type=o.constructor[0];c.flags=o.constructor[1];c.direction=o.constructor[2];c.tangent=o.constructor[3];
   c.position=o.constructor[4];c.color=o.constructor[5];c.interior=o.constructor[14];c.room=o.constructor[15];c.key=o.constructor[16];
   assert(o.caller==0x6bd194);
   assert(c.returnSlot==model_native_association77::ReturnSlot(p.arguments,abi.words==16));
   assert(c.destination==c.returnSlot+0xa8&&c.direction==c.returnSlot+0x78&&c.tangent==c.returnSlot+0x88);
   assert(c.position==p.words[5]&&c.color==p.words[6]&&c.color!=c.tangent);
   const auto classified=(flags&(abi.words==16?~8u:UINT32_MAX))|0x60u;
   assert(c.flags==classified&&o.storeFlagsAfter==classified);
   assert(o.pointFlagsAfter==(abi.words==16?flags:classified));
   assert(BindingMatches(p,p.invocation,c,0x400000,10,77));
   auto wrong=c;wrong.color=wrong.returnSlot+0x88;assert(!BindingMatches(p,p.invocation,wrong,0x400000,10,77));
   wrong=c;wrong.position=wrong.returnSlot+0x88;assert(!BindingMatches(p,p.invocation,wrong,0x400000,10,77));
   ++cases;
  }
 }
 // Test every authenticated instruction span byte. The execution fixture will
 // not run a different prolog/argument-copy/color-PUSH/call/cleanup contract.
 using namespace native_store_body369;
 for(const auto [at,n]:std::array<std::pair<uint32_t,size_t>,10>{{
  {WrapperRva,WrapperBytes.size()},{PrologRva,PrologBytes.size()},{AllocateRva,AllocateBytes.size()},
  {SaveRva,SaveBytes.size()},{ClassifyRva,ClassifyBytes.size()},{WriteFlagsRva,WriteFlagsBytes.size()},
  {PositionRva,PositionBytes.size()},{ReloadRva,ReloadBytes.size()},{PushRva,PushBytes.size()},{EpilogRva,EpilogBytes.size()}}}){
  for(size_t i=0;i<n;++i){image.bytes[at+i]^=1;assert(!Bind(image.bytes));image.bytes[at+i]^=1;++mutations;}
 }
 assert(Bind(image.bytes)&&!Bind({}));
 std::printf("PASS369 actual native machine binding: %u four-ABI/alignment/flags cases; %u body mutations refused; color ORIGINAL, tangent returnSlot+88; direct flags classified in caller stack.\n",cases,mutations);
}
