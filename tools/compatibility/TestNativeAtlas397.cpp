// GPL-3.0 fixture: execute official SetUpAtlasLayout only in owned memory.
// No graphics device, game process, module loading or initialization calls.
#define NOMINMAX
#include "../../source/standalone-pe.hpp"
#include "../../source/FusionNativeAtlas397.hpp"
#include <cassert>
#include <iostream>
using namespace onyxoak;using namespace fusion_atlas397;
namespace {
void Put(std::vector<uint8_t>& bytes,size_t at,uint32_t value){assert(at+4<=bytes.size());std::memcpy(bytes.data()+at,&value,4);}
uint32_t U(const void* p){uint32_t x{};std::memcpy(&x,p,4);return x;}
float F(const void* p){float x{};std::memcpy(&x,p,4);return x;}
template<class Fn> void Refuses(Fn fn,const char* code){bool ok=false;try{fn();}catch(const std::exception& e){ok=std::string(e.what())==code;if(!ok)std::cerr<<e.what()<<"\n";}assert(ok);}
void Execute(const std::vector<uint8_t>& raw){
 pe::Image size(raw);auto* memory=static_cast<uint8_t*>(VirtualAlloc(nullptr,size.bytes.size(),MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));assert(memory);
 pe::Image image(raw,reinterpret_cast<uintptr_t>(memory));const auto b=Discover(image);const auto base=uint32_t(reinterpret_cast<uintptr_t>(memory));
 uint32_t tile{};std::array<uint8_t,Slots*SlotStride+64> sizes{};std::array<uint8_t,Slots*16+64> regions{};std::array<uint8_t,CacheEntries*CacheStride+64> cache{};
 Put(image.bytes,b.tile,uint32_t(reinterpret_cast<uintptr_t>(&tile)));Put(image.bytes,b.sizes,uint32_t(reinterpret_cast<uintptr_t>(sizes.data())));Put(image.bytes,b.regions,uint32_t(reinterpret_cast<uintptr_t>(regions.data())));Put(image.bytes,b.cache,uint32_t(reinterpret_cast<uintptr_t>(cache.data())));
 std::memcpy(memory,image.bytes.data(),image.bytes.size());
 for(const auto& s:image.sections)if(s.Characteristics&IMAGE_SCN_MEM_EXECUTE){DWORD old{};assert(VirtualProtect(memory+s.VirtualAddress,s.Misc.VirtualSize,PAGE_EXECUTE_READ,&old));}
 assert(FlushInstructionCache(GetCurrentProcess(),memory,image.bytes.size()));
 auto layout=reinterpret_cast<void(__cdecl*)()>(memory+b.layout);unsigned cases{};
 const auto in=[](uint32_t at,size_t n,const void* start,size_t size){const auto begin=uint32_t(reinterpret_cast<uintptr_t>(start));return at>=begin&&uint64_t(at)-begin+n<=size;};
 const auto read=[&](uint32_t at,size_t n){
  if(!(in(at,n,memory,image.bytes.size())||in(at,n,&tile,4)||in(at,n,sizes.data(),sizes.size())||in(at,n,regions.data(),regions.size())||in(at,n,cache.data(),cache.size())))return std::vector<uint8_t>{};
  const auto* first=reinterpret_cast<const uint8_t*>(uintptr_t(at));return std::vector<uint8_t>(first,first+n);
 };
 const auto range=[&](uint32_t at,size_t n){return in(at,n,&tile,4)||in(at,n,sizes.data(),Slots*SlotStride)||in(at,n,regions.data(),Slots*16)||in(at,n,cache.data(),CacheEntries*CacheStride);};
 for(uint32_t sizeValue:{64u,128u,512u,1024u,2048u,8192u})for(uint8_t ultra:{uint8_t(0),uint8_t(1)}){
  tile=sizeValue;memory[b.ultra]=ultra;sizes.fill(0x5a);regions.fill(0x5a);cache.fill(0x5a);
  for(uint32_t i=0;i<Slots;++i){const std::array<float,3> xyz{float(i%4)/4.f,.5f+float(i/4)/4.f,0.f};std::memcpy(regions.data()+i*16,xyz.data(),12);}
  const auto regionsBefore=regions;layout();
  const auto expected=ultra?tile*3/2:tile;
  for(uint32_t i=0;i<Slots;++i){assert(U(sizes.data()+i*SlotStride)==expected);assert(!std::memcmp(regions.data()+i*16,regionsBefore.data()+i*16,12));assert(Near(F(regions.data()+i*16+12),float(expected)/float(tile*Columns)));}
  for(size_t i=0;i<sizes.size();++i)if(i>=Slots*SlotStride||i%SlotStride>=4)assert(sizes[i]==0x5a);
  for(size_t i=Slots*16;i<regions.size();++i)assert(regions[i]==0x5a);
  for(size_t i=0;i<cache.size();++i)if(i>=CacheEntries*CacheStride||!((i%CacheStride>=4&&i%CacheStride<8)||(i%CacheStride>=0xc0&&i%CacheStride<0xd0)))assert(cache[i]==0x5a);
  Snapshot snapshot{};assert(ReadSnapshot(base,b,read,range,snapshot));assert(snapshot.tileSize==tile&&snapshot.slotSize==expected&&snapshot.atlasSize==tile*Columns);
  // The six-column check includes entry15; an old eight-entry reader would
  // miss this deliberately corrupted final native cache entry.
  const auto last=cache[(CacheEntries-1)*CacheStride+4];cache[(CacheEntries-1)*CacheStride+4]^=1;Snapshot refused{};refused.tileSize=777;
  assert(!ReadSnapshot(base,b,read,range,refused)&&refused.tileSize==777);cache[(CacheEntries-1)*CacheStride+4]=last;
  const auto first=sizes[7*SlotStride];sizes[7*SlotStride]^=1;assert(!ReadSnapshot(base,b,read,range,refused));sizes[7*SlotStride]=first;
  unsigned calls{};const auto race=[&](uint32_t at,size_t n){auto bytes=read(at,n);if(at==base+b.cache&&++calls==2)bytes[0]^=4;return bytes;};
  assert(!ReadSnapshot(base,b,race,range,refused));++cases;
 }
 assert(VirtualFree(memory,0,MEM_RELEASE));std::cout<<"official_layout_cases="<<cases<<" slot_records=8 live_slots=7 cache_entries=16 columns=6 guarded_canaries=passed\n";
}
}
int main(int argc,char** argv){
 static_assert(sizeof(void*)==4);if(argc!=2)return 2;
 try{
  const auto raw=pe::Read(argv[1]);std::cout<<"fixture_sha256="<<pe::Hash(raw)<<"\n";
  for(uint32_t base:{0x10000000u,0x73000000u}){
   pe::Image image(raw,base);const auto b=Discover(image);auto changed=image;
   Put(changed.bytes,b.layout+tileOperands[1],base+b.cache);
   Refuses([&]{(void)Discover(changed);},"modern_atlas397_repeated_bindings_disagree");
   changed=image;Put(changed.bytes,b.six,0x40800000u);Refuses([&]{(void)Discover(changed);},"modern_atlas397_column_constant_changed");
   changed=image;const auto read=[&](uint32_t at,size_t n){if(at<base||uint64_t(at-base)+n>changed.bytes.size())return std::vector<uint8_t>{};return std::vector<uint8_t>(changed.bytes.begin()+at-base,changed.bytes.begin()+at-base+n);};
   ValidateLive(image,b,read);changed.bytes[b.layout]^=1;Refuses([&]{ValidateLive(image,b,read);},"modern_atlas397_live_layout_changed");
   std::cout<<std::hex<<"base="<<base<<" layout="<<b.layout<<" tile="<<b.tile<<" cache="<<b.cache<<std::dec<<"\n";
  }
  Execute(raw);std::cout<<"atlas_discovery_and_refusals=passed game_access=0 graphics_api_calls=0\n";
 }catch(const std::exception& e){std::cerr<<e.what()<<"\n";return 1;}
}
