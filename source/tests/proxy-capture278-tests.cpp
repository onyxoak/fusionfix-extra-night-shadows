#define NOMINMAX
#include <cassert>
#include "ProxyFixture278.hpp"
#include <iostream>
static fixture278::Memory memory;
static proxy278::Snapshot snapshot;
int main(){
 using namespace proxy278;memory.Reset();const auto read=[](uint64_t at,void* out,size_t size){return memory.Read(at,out,size);};
 assert(Range(0xffffffffull,1)&&!Range(0xffffffffull,2)&&!Range(UINT64_MAX-3,8)&&!Range(0x100000000ull,1));
 for(unsigned i=0;i<13;++i)memory.Entity(true,i,3.f+float(i)*2);
 for(unsigned i=0;i<5;++i)memory.Entity(false,i,4.f+float(i)*2);
 snapshot={};snapshot.list=0x123456;snapshot.sequence=1;snapshot.tick=100;snapshot.frame=10;
 Settings settings;assert(CaptureEntities(read,fixture278::Memory::Inputs,snapshot,settings));
 assert(snapshot.propCount==13&&snapshot.pedCount==5);
 const auto original=snapshot.props[0].id;
 assert(original.storage==0x20000&&original.flags==0x40000&&original.stride==0x320&&original.size==20);
 assert(ValidateIdentity(read,fixture278::Memory::Inputs.object,true,original));
 for(unsigned failure=0;failure<7;++failure){memory.Reset();memory.Entity(true,0,3);
  if(failure==0)memory.Put(0x40000,uint8_t(2));
  if(failure==1)memory.Put(0x11000,Pool32{0x20000,0x42000,20,0x320,0,0});
  if(failure==2)memory.Put(0x11000,Pool32{0x20000,0x40000,20,0x321,0,0});
  if(failure==3)memory.Put(fixture278::Memory::Inputs.object,uint32_t(0x11040));
  if(failure==4)memory.Put(0x2002e,uint16_t(8));
  if(failure==5)memory.Put(0x20028,uint32_t(3<<6));
  if(failure==6)memory.Put(0x40000,uint8_t(0x81));
  assert(!ValidateIdentity(read,fixture278::Memory::Inputs.object,true,original));
 }
 memory.Reset();memory.Entity(true,0,3);PoolView pool{};assert(ReadPool(read,fixture278::Memory::Inputs.object,true,pool));
 EntityCopy copied{};
 // Padding is metadata, not a basis lane, exactly as in the accepted fixture
 // exclusion. A real affine lane must remain finite and stable.
 memory.Put(0x50000+3*4,std::numeric_limits<float>::quiet_NaN());
 assert(ReadEntity(read,fixture278::Memory::Inputs.object,fixture278::Memory::Inputs.models,true,pool,0,copied)&&copied.pose[3]==0);
 memory.Put(0x50000,std::numeric_limits<float>::quiet_NaN());
 assert(!ReadEntity(read,fixture278::Memory::Inputs.object,fixture278::Memory::Inputs.models,true,pool,0,copied));
 memory.Reset();memory.Entity(true,0,3);unsigned flags=0;
 memory.observe=[&](uint64_t at){if(at==0x40000&&++flags==2)memory.Put(0x40000,uint8_t(2));};
 assert(!ReadEntity(read,fixture278::Memory::Inputs.object,fixture278::Memory::Inputs.models,true,pool,0,copied));memory.observe={};
 memory.Reset();memory.Entity(false,0,4);memory.Put(0x30020,uint32_t(0));memory.Put(0x30010,V{4,2,1});
 assert(ReadPool(read,fixture278::Memory::Inputs.ped,false,pool));
 assert(ReadEntity(read,fixture278::Memory::Inputs.ped,fixture278::Memory::Inputs.models,false,pool,0,copied)&&copied.pose[12]==4&&copied.pose[13]==2);
 for(unsigned failure=0;failure<5;++failure){memory.Reset();memory.Entity(true,0,3);
  if(failure==0)memory.Put(0x11000,Pool32{0x20000,0x40000,4097,0x320,0,0});
  if(failure==1)memory.Put(0x11000,Pool32{0xfffffff0,0x40000,20,0x320,0,0});
  if(failure==2)memory.Put(0x11000,Pool32{0x20000,0xfffffff0,20,0x320,0,0});
  if(failure==3)memory.Put(0x11000,Pool32{0x20000,0x40000,20,0x213,0,0});
  if(failure==4)memory.Put(fixture278::Memory::Inputs.object,uint32_t(0));
  assert(!ReadPool(read,fixture278::Memory::Inputs.object,true,pool));
 }
 assert(Usable(snapshot,0x123456,10,100)&&Usable(snapshot,0x123456,13,249));
 assert(!Usable(snapshot,0x123456,14,100)&&!Usable(snapshot,0x123456,9,100)&&!Usable(snapshot,0x123456,10,250));
 assert(!Usable(snapshot,0x123457,10,100)&&!Usable(snapshot,0x123456,10,99));
 Light light{};light.position={0,0,8};light.radius=60;light.key=9;
 Selector selector;const auto selection=selector.Select(light,std::span(snapshot.props.data(),snapshot.propCount),std::span(snapshot.peds.data(),snapshot.pedCount),{}, {},100,settings);
 assert(selection.pedCount==4&&selection.shapeCount==12&&selection.propCount==12);
 Upload upload{};std::array<float,2> auxiliary{};DecodeCarAuxiliary(.2f+2.f*8.f,auxiliary);
 assert(MakeUpload(snapshot,selection,settings,auxiliary,upload));
 assert((upload.marker==std::array<float,4>{278,-278,4,12}));
 assert(upload.rows[4][2]==auxiliary[0]&&upload.rows[4][3]==auxiliary[1]);
 for(unsigned i=0;i<selection.pedCount;++i)assert(upload.rows[i][3]==settings.pedHeight);
 auto bad=selection;bad.shapeCount=11;assert((!MakeUpload(snapshot,bad,settings,auxiliary,upload)&&upload.marker==std::array<float,4>{}));
 auto shape=snapshot.props[selection.props[0]].shapes[0];snapshot.props[selection.props[0]].shapes[0].a[0]=std::numeric_limits<float>::infinity();
 assert((!MakeUpload(snapshot,selection,settings,auxiliary,upload)&&upload.marker==std::array<float,4>{}));
 snapshot.props[selection.props[0]].shapes[0]=shape;
 // Exact same model and normalized transform excludes the emitting fixture's
 // aliases. Other instances of that model remain eligible.
 light.fixtureKnown=true;light.fixturePose=snapshot.props[0].pose;light.fixtureModel=snapshot.props[0].id.model;
 assert(SameFixture(light,snapshot.props[0])&&!SameFixture(light,snapshot.props[1]));
 auto other=snapshot.props[0];other.id.model++;assert(!SameFixture(light,other));
 auto alias=snapshot.props[0];alias.id.owner+=0x1000;assert(SameFixture(light,alias));
 auto selected=selector.Select(light,std::span(snapshot.props.data(),snapshot.propCount),{}, {},{},116,settings);
 for(unsigned i=0;i<selected.propCount;++i)assert(selected.props[i]!=0);
 light.fixtureKnown=false;light.mapped=true;
 selected=selector.Select(light,std::span(snapshot.props.data(),snapshot.propCount),std::span(snapshot.peds.data(),snapshot.pedCount),{}, {},132,settings);
 assert(!selected.propCount&&!selected.pedCount);
 light.mapped=false;auto person=snapshot.peds[0];person.position={0,0,8};
 assert(!selector.Select(light,{},std::span(&person,1),{}, {},148,settings).pedCount);
 std::cout<<"Production capture/header/slot/model/pose witnesses, exact fixture aliases, all four/twelve upload records, native duplicate and ped self gates passed.\n";
 return 0;
}
