#pragma once
// Test-only bridge from CE technique enums to the actual FXC pass pixel IDs.
// Enum4 is not pixel fragment4. FXC has an explicit NULL pixel slot0.
// NativeRanges.at are RVAs in the mapped PE at preferred base0x00400000.
// Encoded native VAs: string0x00EA67C8 (RVA0x00AA67C8), technique
// field0x0154E1A0 (RVA0x0114E1A0). No loaded process/base is assumed.
#include <optional>
#include <stdexcept>
namespace technique_pixel372 {
struct Blob{size_t offset{},size{};};
struct Pass{uint8_t vs{},ps{};size_t pixelOffset{};};
struct Technique{std::string name;std::vector<Pass> passes;};
struct Fxc{size_t nullOffset{};std::vector<Blob> pixels;std::vector<Technique> techniques;};
struct Cursor{
 std::span<const uint8_t> bytes;size_t pos{};
 void Need(size_t n)const{if(n>bytes.size()||pos>bytes.size()-n)throw std::runtime_error("FXC bounds");}
 uint8_t Byte(){Need(1);return bytes[pos++];}
 uint16_t Word(){Need(2);uint16_t n;std::memcpy(&n,bytes.data()+pos,2);pos+=2;return n;}
 uint32_t Dword(){Need(4);uint32_t n;std::memcpy(&n,bytes.data()+pos,4);pos+=4;return n;}
 void Skip(size_t n){Need(n);pos+=n;}
 std::string Name(){const auto n=Byte();if(!n)throw std::runtime_error("FXC name");Need(n);if(bytes[pos+n-1])throw std::runtime_error("FXC terminator");std::string s(reinterpret_cast<const char*>(bytes.data()+pos),n-1);pos+=n;return s;}
 Blob Fragment(){const auto binds=Byte();for(unsigned i=0;i<binds;++i){Skip(4);Name();}const auto n=Word();Word();const Blob b{pos,n};Skip(n);return b;}
 void Variables(){const auto n=Byte();for(unsigned i=0;i<n;++i){Skip(2);Name();Name();const auto a=Byte();for(unsigned j=0;j<a;++j){Name();const auto mode=Byte();if(mode==2)Name();else if(mode<=1)Skip(4);else throw std::runtime_error("FXC annotation");}Skip(size_t(Byte())*4);}}
};
inline std::optional<Fxc> Parse(std::span<const uint8_t> b){
 try{Cursor c{b};if(c.Dword()!=0x61786772u)return {};const auto vertices=c.Byte();for(unsigned i=0;i<vertices;++i)c.Fragment();
  const auto count=c.Byte();if(!count)return {};Fxc f{};f.nullOffset=c.pos;
  // The count includes NULL PS0: zero bindings, zero bytecode, zero secondary.
  if(c.Byte()!=0||c.Word()!=0||c.Word()!=0)return {};f.pixels.push_back({});
  for(unsigned i=1;i<count;++i)f.pixels.push_back(c.Fragment());c.Variables();c.Variables();
  const auto techniques=c.Byte();for(unsigned i=0;i<techniques;++i){Technique t{c.Name(),{}};const auto n=c.Byte();for(unsigned j=0;j<n;++j){Pass p{};p.vs=c.Byte();p.pixelOffset=c.pos;p.ps=c.Byte();const auto states=c.Byte();c.Skip(size_t(states)*8);if(p.ps>=f.pixels.size())return {};t.passes.push_back(p);}f.techniques.push_back(t);}
  if(c.pos!=b.size())return {};return f;
 }catch(const std::runtime_error&){return {};}
}
inline bool VolumePointMapping(const Fxc& f){
 const auto at=std::find_if(f.techniques.begin(),f.techniques.end(),[](const auto& t){return t.name=="lightVolumePoint";});
 if(at==f.techniques.end()||at->passes.size()!=4)return false;
 for(unsigned p=0;p<4;++p)if(at->passes[p].ps!=6+p||at->passes[p].vs!=3)return false;
 return f.pixels.size()>9&&f.pixels[0].size==0;
}
inline bool MovConstant(std::span<const uint8_t> bytes,Blob blob,uint32_t reg){
 if(blob.offset>bytes.size()||blob.size>bytes.size()-blob.offset||blob.size<8||(blob.size&3))return false;
 const auto u32=[&](size_t word){uint32_t n{};std::memcpy(&n,bytes.data()+blob.offset+word*4,4);return n;};
 if(u32(0)!=0xffff0300u)return false;
 for(size_t i=1;i<blob.size/4;){const auto op=u32(i);const auto id=op&0xffffu;if(id==0xffffu)return false;
  const size_t n=id==0xfffeu?size_t((op>>16)&0x7fffu):size_t((op>>24)&15u);if(n>blob.size/4-i-1)return false;
  if(id==1&&n==2){const auto source=u32(i+2);const auto type=((source>>28)&7u)|((source>>8)&24u);if(type==2&&(source&0x7ffu)==reg)return true;}
  i+=n+1;
 }return false;
}
struct Range{uint32_t at,size;const char* hash;};
inline constexpr std::array<Range,4> NativeRanges{{
 {0x6d1eb5,44,"91e0be400bbfb538673ea5d18b153bfd4467b565f4e4d973a194ecf86b89efbf"},
 {0xaa67c8,17,"8a72ac94e5a637d33853f6308acfe91ea0985a961fadd22d547b8cd95f6cb080"},
 {0x6d3560,0x130,"fe58eae0a49e9fc910b508b78f2c10a0d782c091503d61577f624012786d9359"},
 {0x6d3690,24*4,"249fcf1ba0a48aebc124bb926febc5b0790170101798dacb400c3f2647e04daf"}
}};
inline bool NativeMapping(std::span<const uint8_t> image){
 for(const auto& r:NativeRanges){if(r.at>image.size()||r.size>image.size()-r.at)return false;
  if(onyxoak::pe::Hash({image.begin()+r.at,image.begin()+r.at+r.size})!=r.hash)return false;}
 return true;
}
inline void Check(std::vector<uint8_t>& image,const char* basePath,const char* pairedPath){
 CHECK(NativeMapping(image));
 // Exact native initialization loads "lightVolumePoint", resolves it and
 // stores into VA0x0154E1A0. Enum4..7 load that SAME field and select passes0..3.
 for(const auto& r:NativeRanges){auto bad=image;bad[r.at]^=1;CHECK(!NativeMapping(bad));bad=image;bad[r.at+r.size-1]^=1;CHECK(!NativeMapping(bad));}
 const auto base=onyxoak::pe::Read(basePath),paired=onyxoak::pe::Read(pairedPath);
 CHECK(onyxoak::pe::Hash(base)=="86db809154f3b1249bb4bb6ea3adaa388ff40ae5c91bb232cedc215eb09e1ba4");
 CHECK(onyxoak::pe::Hash(paired)=="9fa6332834162f8655d6dbb647b54e0f1146db3a25ebb2fc8a872d3bc4816a59");
 const auto a=Parse(base),b=Parse(paired);CHECK(a&&b&&VolumePointMapping(*a)&&VolumePointMapping(*b));
 for(unsigned pass=0;pass<4;++pass){const unsigned id=6+pass;CHECK(a->pixels[id].size&&b->pixels[id].size);
  CHECK(MovConstant(base,a->pixels[id],150));CHECK(MovConstant(paired,b->pixels[id],150));CHECK(MovConstant(paired,b->pixels[id],180));
 }
 auto broken=paired;broken[b->nullOffset]=1;CHECK(!Parse(broken));
 const auto t=std::find_if(b->techniques.begin(),b->techniques.end(),[](const auto& x){return x.name=="lightVolumePoint";});CHECK(t!=b->techniques.end());
 broken=paired;broken[t->passes[0].pixelOffset]=7;const auto wrong=Parse(broken);CHECK(wrong&&!VolumePointMapping(*wrong));
 // Execute only actual native field/pass selection on isolated test storage.
 // No grcEffect/native/game code is called. A private input field replaces the
 // absolute VA0x0154E1A0 read; every internal relative branch remains native.
 constexpr uint32_t begin=0x6d35b6,end=0x6d366d;
 std::vector<uint8_t> machine{0x8b,0x44,0x24,0x04,0x56};
 machine.insert(machine.end(),image.begin()+begin,image.begin()+end);
 machine.insert(machine.end(),{0x8b,0x44,0x24,0x0c,0x8b,0xd6,0x5e,0xc3});
 uint32_t technique=0x12345678;const auto slot=uint32_t(reinterpret_cast<uintptr_t>(&technique));std::memcpy(machine.data()+5+2,&slot,4);
 auto* exec=static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_EXECUTE_READWRITE));CHECK(exec);
 std::memcpy(exec,machine.data(),machine.size());FlushInstructionCache(GetCurrentProcess(),exec,machine.size());
 using Select=uint64_t(__cdecl*)(uint32_t,uint32_t);
 for(uint32_t kind=4;kind<=7;++kind){const auto selected=reinterpret_cast<Select>(exec)(kind,0);CHECK(uint32_t(selected)==kind-4&&uint32_t(selected>>32)==technique);}
 CHECK(VirtualFree(exec,0,MEM_RELEASE));
}
}
