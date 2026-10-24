#define NOMINMAX
#include <cassert>
#include <iostream>
#include "ProxyFixture278.hpp"
static fixture278::Memory memory;
int main(){
 using namespace proxy278;
 memory.Reset();for(unsigned n=0;n<20;++n)memory.Entity(true,n,n<3?float(n+2):1000.f+float(n));
 const auto read=[](uint64_t at,void* out,size_t size){return memory.Read(at,out,size);};
 PoolView pool{};assert(ReadPool(read,fixture278::Memory::Inputs.object,true,pool));
 V focus{};unsigned slowReads=0,fastReads=0;std::array<EntityCopy,3> near{};
 memory.observe=[&](uint64_t at){if(at>=0x90000&&at<0x90040)++slowReads;};
 for(unsigned n=0;n<20;++n){EntityCopy e{};assert(ReadEntity(read,fixture278::Memory::Inputs.object,fixture278::Memory::Inputs.models,true,pool,n,e));if(n<3)near[n]=e;}
 memory.observe=[&](uint64_t at){if(at>=0x90000&&at<0x90040)++fastReads;};
 for(unsigned n=0;n<20;++n){EntityCopy e{};const bool accepted=ReadEntity(read,fixture278::Memory::Inputs.object,fixture278::Memory::Inputs.models,true,pool,n,e,&focus,6400.f);
  assert(accepted==(n<3));if(accepted){assert(e.id==near[n].id&&e.pose==near[n].pose&&e.hash==near[n].hash);assert(!std::memcmp(&e.lo,&near[n].lo,sizeof(V))&&!std::memcmp(&e.hi,&near[n].hi,sizeof(V)));}}
 assert(fastReads>0&&fastReads*20==slowReads*3);
 // Equality belongs inside the unchanged radius. The next representable
 // coordinate is outside. NaN pose remains invalid before any model access.
 memory.Reset();memory.Entity(true,0,80.f);EntityCopy edge{};assert(ReadPool(read,fixture278::Memory::Inputs.object,true,pool));
 assert(ReadEntity(read,fixture278::Memory::Inputs.object,fixture278::Memory::Inputs.models,true,pool,0,edge,&focus,6400.f));
 memory.Entity(true,0,std::nextafter(80.f,100.f));assert(!ReadEntity(read,fixture278::Memory::Inputs.object,fixture278::Memory::Inputs.models,true,pool,0,edge,&focus,6400.f));
 memory.Entity(true,0,3);unsigned flags=0;memory.observe=[&](uint64_t at){if(at==0x40000&&++flags==2)memory.Put(0x40000,uint8_t(2));};
 assert(!ReadEntity(read,fixture278::Memory::Inputs.object,fixture278::Memory::Inputs.models,true,pool,0,edge,&focus,6400.f));
 memory.Reset();memory.Entity(true,0,3);memory.Put(0x50000,std::numeric_limits<float>::quiet_NaN());
 assert(!ReadEntity(read,fixture278::Memory::Inputs.object,fixture278::Memory::Inputs.models,true,pool,0,edge,&focus,6400.f));
 std::cout<<"Same accepted copied entities and exact radius; far model reads avoided; original recycling/pose rejection retained.\n";
 return 0;
}
