// Read-only offline discovery audit. Never loads the ASI or writes game memory.
#define NOMINMAX
#include "../../source/standalone-pe.hpp"
#include "../../source/FusionDiscovery218.hpp"
#include <iostream>
int main(int argc,char** argv) {
 if(argc!=2)return 2;
 try {
  auto raw=onyxoak::pe::Read(argv[1]);
  std::cout<<"sha256="<<onyxoak::pe::Hash(raw)<<"\n";
  for(uint32_t base:{0x10000000u,0x73000000u}) {
   onyxoak::pe::Image image(raw,base);
   std::cout<<"base="<<std::hex<<base<<std::dec<<"\n";
   for(const auto& p:fusion_discovery218::Patterns) {
    try {std::cout<<p.name<<"="<<std::hex<<fusion_discovery218::Match(image,p,true)<<std::dec<<"\n";}
    catch(const std::exception& e){std::cout<<p.name<<"_error="<<e.what()<<"\n";}
   }
   try {(void)fusion_discovery218::Discover(image);std::cout<<"legacy_discovery=accepted\n";}
   catch(const std::exception& e){std::cout<<"legacy_discovery_refused="<<e.what()<<"\n";}
  }
 }catch(const std::exception& e){std::cerr<<e.what()<<"\n";return 1;}
}
