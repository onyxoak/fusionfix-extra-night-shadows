#include "ModernSubmissionFlow394.hpp"
#include <cassert>
#include <stdexcept>
using namespace modern_submit394;
int main() {
 std::array<int,16> packet{};for(unsigned i=0;i<packet.size();++i)packet[i]=int(0x12340000u+i);
 packet[2]=0x100;packet[15]=-1;
 unsigned splits=0,natives=0;
 const auto split=[&](const auto& p){assert(p==packet);++splits;return true;};
 const auto native=[&](const auto& p){assert(p==packet);++natives;};
 assert(role==Role::None);Dispatch(packet,true,split,native);assert(splits==0&&natives==1);
 Upstream(Role::Player,[&]{
  assert(role==Role::Player);Dispatch(packet,true,split,native);assert(splits==1&&natives==1);
  Upstream(Role::Traffic,[&]{assert(role==Role::Traffic);Dispatch(packet,false,split,native);});
  assert(role==Role::Player&&splits==1&&natives==2);
  Dispatch(packet,true,[&](const auto& p){assert(p==packet);++splits;return false;},native);
  assert(splits==2&&natives==3);
 });
 assert(role==Role::None);
 bool caught=false;try{Upstream(Role::Traffic,[]{throw std::runtime_error("fixture");});}catch(...){caught=true;}
 assert(caught&&role==Role::None);
 // Private children use the supplied native trampoline, not Dispatch again.
 Upstream(Role::Player,[&]{Dispatch(packet,true,[&](const auto& p){native(p);native(p);return true;},native);});
 assert(natives==5&&role==Role::None);
}
