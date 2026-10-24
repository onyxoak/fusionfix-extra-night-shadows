#include "core/VehicleMapProjection317.hpp"
#include <cassert>
#include <fstream>
#include <iostream>
#include <iterator>
#include <vector>
using namespace vehicle_map317;
void Put(std::span<uint8_t> out,size_t at,uint32_t value){std::memcpy(out.data()+at,&value,4);}
void Decode(){
 std::array<uint8_t,0x80> source{};std::array<uint8_t,MapStride> row{};
 for(unsigned i=0;i<4;++i){Put(source,0x20+i*4,std::bit_cast<uint32_t>(float(i+1)));Put(source,i*4,std::bit_cast<uint32_t>(float(i)));}
 Put(source,0x54,std::bit_cast<uint32_t>(20.f));Put(source,0x60,1234);Put(source,0x64,UINT32_MAX);Put(source,0x68,42);Put(source,0x6C,3);
 for(unsigned i=0;i<4;++i){Put(row,0xC0+i*4,Word(source,0x20+i*4));Put(row,0xD0+i*4,Word(source,i*4));}
 Put(row,0xE0,Word(source,0x54));Put(row,0xF0,Word(source,0x64));Put(row,0xF8,1234);Put(row,0xFC,4);row[0xEC]=row[0xED]=1;
 Projection a{},b{};assert(DecodeSource(source,a)&&DecodeMap(row,b)&&Matches(a,b));
 // FirstPositionRva points to Z. Native render slot1 is the first selected row.
 assert(NativeRowsRva+MapStride+0xC8==fusionfix::shadows::ce::allocation::DynamicPassFirstPositionRva);
 assert(NativeRowsRva+MapStride+0xF8==0xD9F1F8+MapStride);
 assert(WriteBankRva!=ReadBankRva);
 for(size_t offset:{size_t(0xC0),size_t(0xC4),size_t(0xC8),size_t(0xCC),size_t(0xD0),size_t(0xD4),size_t(0xD8),size_t(0xDC),size_t(0xE0),size_t(0xF0),size_t(0xF8),size_t(0xEC)}){
  auto changed=row;changed[offset]^=1;Projection c{};assert(!DecodeMap(changed,c)||!Matches(a,c));
 }
 auto inactive=row;inactive[0xED]=0;assert(!DecodeMap(inactive,b));
 auto kind=row;Put(kind,0xFC,3);assert(!DecodeMap(kind,b));
 assert(!DecodeMap(std::span(row).first(MapStride-1),b)&&!DecodeSource(std::span(source).first(0x7F),b));
 for(uint32_t invalid:{0u,UINT32_MAX}){auto changed=source;Put(changed,0x60,invalid);assert(!DecodeSource(changed,b));}
 auto infinite=source;Put(infinite,0x54,0x7F800000);assert(!DecodeSource(infinite,b));
 auto negative=source;Put(negative,0x54,std::bit_cast<uint32_t>(-1.f));assert(!DecodeSource(negative,b));
 // Native stores only this boolean, never exact room/interior identifiers.
 auto anotherRoom=source;Put(anotherRoom,0x6C,9);assert(DecodeSource(anotherRoom,b)&&Matches(a,b));
 Put(anotherRoom,0x68,UINT32_MAX);assert(DecodeSource(anotherRoom,b)&&b.roomBoolean==0&&!Matches(a,b));
}
void CommitArguments(){
 std::array<uint8_t,20> args{};Put(args,0,0x200000);Put(args,4,0x300000);Put(args,8,9);Put(args,12,4);
 AtlasCommit a{};uint32_t slot{};assert(DecodeAtlasCommit(args,a)&&a.tile==9&&SlotFromAtlasTile(a.tile,slot)&&slot==1);
 for(uint32_t tile=9;tile<=15;++tile){Put(args,8,tile);assert(DecodeAtlasCommit(args,a)&&SlotFromAtlasTile(tile,slot)&&slot==tile-8);}
 for(uint32_t tile:{0u,1u,8u,16u,UINT32_MAX}){Put(args,8,tile);assert(!DecodeAtlasCommit(args,a)&&!SlotFromAtlasTile(tile,slot));}
 Put(args,8,9);Put(args,12,3);assert(!DecodeAtlasCommit(args,a));Put(args,12,4);Put(args,16,1);assert(!DecodeAtlasCommit(args,a));Put(args,16,0);
 Put(args,4,0x200000);assert(!DecodeAtlasCommit(args,a));Put(args,4,0);assert(!DecodeAtlasCommit(args,a));Put(args,4,0x300000);
 assert(!DecodeAtlasCommit(std::span(args).first(19),a));
}
void Guards(){
 namespace allocation=fusionfix::shadows::ce::allocation;
 std::vector<uint8_t> image(0xA90000);
 for(uintptr_t base:{uintptr_t(0x400000),uintptr_t(0x270000)})for(const auto& range:vehicle_map317::detail::Ranges){
  std::memcpy(image.data()+range.rva,range.bytes,range.size);
  for(size_t i=0;i<range.relocationCount;++i){const auto at=range.relocationOffsets[i];uint32_t expected{};std::memcpy(&expected,range.bytes+at,4);Put(image,range.rva+at,expected-0x400000+uint32_t(base));}
  assert(allocation::detail::MatchRelocatedRange(image.data(),image.size(),base,range));
  for(size_t i=0;i<range.size;++i){image[range.rva+i]^=1;assert(!allocation::detail::MatchRelocatedRange(image.data(),image.size(),base,range));image[range.rva+i]^=1;}
  assert(!allocation::detail::MatchRelocatedRange(image.data(),range.rva+range.size-1,base,range));
 }
 for(uintptr_t base:{uintptr_t(0x400000),uintptr_t(0x270000)}){
  std::memcpy(image.data()+0x2C3A0,gpu39::ResetBytes,sizeof(gpu39::ResetBytes));
  for(auto at:gpu39::ResetRelocs){uint32_t expected{};std::memcpy(&expected,gpu39::ResetBytes+at,4);Put(image,0x2C3A0+at,expected-0x400000+uint32_t(base));}
  assert(ValidateResetLayout(image.data(),image.size(),base));
  for(size_t i=0;i<sizeof(gpu39::ResetBytes);++i){image[0x2C3A0+i]^=1;assert(!ValidateResetLayout(image.data(),image.size(),base));image[0x2C3A0+i]^=1;}
 }
 assert(!ValidateMappedImage(nullptr,0,0x400000));
}
void Disk(const char* path){
 std::ifstream file(path,std::ios::binary);assert(file);const std::vector<uint8_t> disk{std::istreambuf_iterator<char>(file),{}};
 assert(disk.size()>0x100);const auto pe=Word(disk,0x3C);assert(pe+0x80<disk.size());
 const auto imageBytes=Word(disk,pe+24+56),base=Word(disk,pe+24+28);std::vector<uint8_t> image(imageBytes);
 const auto headerBytes=Word(disk,pe+24+60);assert(headerBytes<=disk.size()&&headerBytes<=image.size());std::memcpy(image.data(),disk.data(),headerBytes);
 uint16_t count{},optional{};std::memcpy(&count,disk.data()+pe+6,2);std::memcpy(&optional,disk.data()+pe+20,2);
 for(unsigned i=0;i<count;++i){const size_t at=pe+24+optional+i*40;assert(at+40<=disk.size());const auto dest=Word(disk,at+12),size=Word(disk,at+16),source=Word(disk,at+20);assert(uint64_t(source)+size<=disk.size()&&dest<image.size());const auto copied=(std::min)(size,uint32_t(image.size()-dest));std::memcpy(image.data()+dest,disk.data()+source,copied);}
 assert(ValidateMappedImage(image.data(),image.size(),base));
 for(const auto& range:vehicle_map317::detail::Ranges){image[range.rva]^=1;assert(!ValidateMappedImage(image.data(),image.size(),base));image[range.rva]^=1;}
}
int main(int argc,char** argv){Decode();CommitArguments();Guards();if(argc==2)Disk(argv[1]);std::cout<<"PASS317 projection source/map bit identity, native/deferred bank separation, room boolean limits, short/refused records, relocated guard mutations"<<(argc==2?", actual disk mapped-image validation":"")<<"; no live pass or rendering proof\n";}
