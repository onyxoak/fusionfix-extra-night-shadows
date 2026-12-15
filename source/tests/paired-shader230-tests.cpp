#include "BoxShaderIdentity216.hpp"
#include <cassert>
#include <string>
#include <iostream>
int main(){
 const std::string fade="2c2c8711e477d0ba2ceb9bdc493fc058f8f0bb3c0d497c8338d0e0e677631cfa";
 assert(box_shader216::SupportsSceneryFade(fade));
 assert(!box_shader216::SupportsFallback(fade));
 for(std::string hash:{std::string(BOX216_SHADER_HASH),std::string(BOX227_SHADER_HASH)}){
  assert(box_shader216::SupportsFallback(hash));assert(box_shader216::SupportsSceneryFade(hash));
  for(size_t i=0;i<hash.size();++i){auto changed=hash;changed[i]=(changed[i]=='a'?'b':'a');
   assert(!box_shader216::SupportsSceneryFade(changed));assert(!box_shader216::SupportsFallback(changed));}
  assert(!box_shader216::SupportsSceneryFade(hash.substr(1)));
  assert(!box_shader216::SupportsSceneryFade(hash+"0"));
 }
 for(const auto hash:{"","unrecognized shader","86DB809154F3B1249BB4BB6EA3ADAA388FF40AE5C91BB232CEDC215EB09E1BA4"}){
  assert(!box_shader216::SupportsSceneryFade(hash));assert(!box_shader216::SupportsFallback(hash));
 }
 const std::string proxy=PROXY278_SHADER_HASH;
 assert(box_shader216::SupportsProxy(proxy)&&box_shader216::SupportsFallback(proxy)&&box_shader216::SupportsSceneryFade(proxy));
 assert(!box_shader216::SupportsProxy(BOX216_SHADER_HASH)&&!box_shader216::SupportsProxy(BOX227_SHADER_HASH));
 for(size_t i=0;i<proxy.size();++i){auto changed=proxy;changed[i]=changed[i]=='a'?'b':'a';
  assert(!box_shader216::SupportsProxy(changed)&&!box_shader216::SupportsFallback(changed)&&!box_shader216::SupportsSceneryFade(changed));}
 assert(!box_shader216::SupportsProxy(proxy.substr(1))&&!box_shader216::SupportsProxy(proxy+"0"));
 for(const std::string hash:{
  "4cf3b763c727200366576d86ca3f48ef4c0aaaf898c0149836af5ba40888918a",
  "0a6c6ad04c9e9f894226dd4cd71eaccac2fdbf856f9e5c9864ce27f15dc588da",
  "ea93608bf95dab58b2324eca8fe831a16e75c2434d7b1887d03a1a3fca92c315",
  "b2a3b1cc883e3c9f38f0a800fa7731adecdedf96196f1774200c8e33a3ed74da"}){
  assert(box_shader216::Modern402(hash)&&box_shader216::SupportsProxy(hash));
  assert(box_shader216::ModernInstructionSlots418(hash)==(hash[0]=='4'?560u:hash[0]=='0'?561u:hash[0]=='e'?564u:597u));
  assert(box_shader216::CompleteModernReceiver(hash)==(hash[0]!='4'));
  for(size_t i=0;i<hash.size();++i){auto changed=hash;changed[i]=changed[i]=='a'?'b':'a';
   assert(!box_shader216::Modern402(changed)&&!box_shader216::ModernInstructionSlots418(changed));
   assert(!box_shader216::CompleteModernReceiver(changed));}
  assert(!box_shader216::Modern402(hash.substr(1))&&!box_shader216::Modern402(hash+"0"));
 }
 std::cout<<"Paired fallback identities and exact device budgets checked; mutations and unknown shaders refused.\n";
}
