#include "core/ProxyShadowShapes278.hpp"
#include "core/ProxyShapeBank278.hpp"
#include <cassert>
#include <cstdio>
#include <bit>
#include <cstring>
#include <fcntl.h>
#include <io.h>
using namespace proxy278;
Pose Matrix(float x=0,float y=0,float z=0){Pose m{};m[0]=m[5]=m[10]=m[15]=1;m[12]=x;m[13]=y;m[14]=z;return m;}
// Distinct native slots have distinct entity addresses in the same pool. Moving
// copied centres below deliberately leaves those lifetime witnesses unchanged.
Prop Box(float x,uint32_t slot=0,uint32_t generation=1){Prop p;assert(Build(p,Matrix(x),{-1,-1,0},{1,1,2},0,{0x20000+slot*0x400,slot,generation,0x10000,7},false));return p;}
int main(int argc,char** argv){
 if(argc==2&&std::strcmp(argv[1],"--pack-aux278")==0){
  _setmode(_fileno(stdin),_O_BINARY);_setmode(_fileno(stdout),_O_BINARY);
  float encoded{};
  while(std::fread(&encoded,sizeof(encoded),1,stdin)==1){
   alignas(16) unsigned char before[512],after[512];
   _fxsave(before);
   std::array<float,2> result{};
   DecodeCarAuxiliary(encoded,result);
   _fxsave(after);
   if(std::memcmp(before,after,24)!=0)return 6;
   if(std::fwrite(result.data(),sizeof(result),1,stdout)!=1)return 4;
  }
  return std::ferror(stdin)?5:0;
 }
 // Binary adapter lets the shader differential harness exercise this actual
 // production packer, not a Python reimplementation of the upload layout.
 if(argc==2&&std::strcmp(argv[1],"--pack-bank278")==0){
  _setmode(_fileno(stdin),_O_BINARY);_setmode(_fileno(stdout),_O_BINARY);
  uint32_t count{};
  while(std::fread(&count,sizeof(count),1,stdin)==1){
   if(count>13)return 2;
   std::array<Shape,13> input{};ShapeBank bank;
   if(std::fread(input.data(),sizeof(Shape),count,stdin)!=count)return 3;
   const uint32_t accepted=PackShapeBank(std::span(input.data(),count),bank);
   if(std::fwrite(&accepted,sizeof(accepted),1,stdout)!=1||
      std::fwrite(bank.data(),sizeof(bank),1,stdout)!=1)return 4;
  }
  return std::ferror(stdin)?5:0;
 }
 {
  std::array<Shape,13> input{};ShapeBank bank;
  for(unsigned record=0;record<12;++record)for(unsigned lane=0;lane<4;++lane){
   input[record].a[lane]=float(record*8+lane+1);
   input[record].b[lane]=-float(record*8+lane+5);
  }
  input[11].b[3]=-0.f;
  assert(PackShapeBank(std::span(input.data(),12),bank));
  for(unsigned record=0;record<12;++record)for(unsigned lane=0;lane<4;++lane){
   assert(std::bit_cast<uint32_t>(bank[(record%3)*8+lane][record/3])==std::bit_cast<uint32_t>(input[record].a[lane]));
   assert(std::bit_cast<uint32_t>(bank[(record%3)*8+4+lane][record/3])==std::bit_cast<uint32_t>(input[record].b[lane]));
  }
  assert(!PackShapeBank(input,bank)&&bank==ShapeBank{});
  input[11].a[1]=std::numeric_limits<float>::infinity();
  assert(!PackShapeBank(std::span(input.data(),12),bank)&&bank==ShapeBank{});
  input[11].a[1]=std::numeric_limits<float>::quiet_NaN();
  assert(!PackShapeBank(std::span(input.data(),12),bank)&&bank==ShapeBank{});
  assert(PackShapeBank({},bank)&&bank==ShapeBank{});
 }
 Prop p;const Identity id{0x20000,0,1,0x10000,7};
 assert(Build(p,Matrix(),{-.1f,-.1f,0},{.1f,.1f,4},0,id,false)&&p.count==1&&p.shapes[0].b[3]<0);
 assert(!Build(p,Matrix(),{0,0,0},{0,0,0},0,id,false));
 auto bad=Matrix();bad[0]=2;assert(!Build(p,bad,{-1,-1,0},{1,1,2},0,id,false));
 bad=Matrix();bad[5]=std::numeric_limits<float>::quiet_NaN();assert(!Build(p,bad,{-1,-1,0},{1,1,2},0,id,false));
 auto recycled=id;recycled.generation=0x81;assert(!Build(p,Matrix(),{-1,-1,0},{1,1,2},0,recycled,false));
 Settings invalid;invalid.scale=std::numeric_limits<float>::infinity();assert(!Build(p,Matrix(),{-1,-1,0},{1,1,2},0,id,false,invalid));
 assert(Build(p,Matrix(),{-4,-.1f,0},{-.1f,.1f,6},0x67105bd6,id,false)&&p.count==2);
 for(auto q:p.shapes)for(V end:{V{q.a[0],q.a[1],q.a[2]},V{q.b[0],q.b[1],q.b[2]}})assert(Length(Sub(end,p.centre))+q.a[3]<=p.reach+.001f);
 Shape sphere{{0,0,0,.25f},{0,0,0,-1}};assert(std::isfinite(Distance(sphere,{0,0,0}))&&Distance(sphere,{0,0,0})<0);
 std::array<Plane,1> planes{{{{1,0,0},0}}};
 // Caster offscreen, its projected shadow can still enter the view.
 assert(ShadowMayShow(planes,{-10,0,2},30,{-1,0,2},.2f));
 assert(!ShadowMayShow(planes,{10,0,2},30,{-5,0,2},.2f));
 planes[0].normal.x=std::numeric_limits<float>::quiet_NaN();assert(ShadowMayShow(planes,{10,0,2},30,{-5,0,2},.2f));
 Light l;l.position={0,0,8};l.radius=30;l.key=9;l.source.packet[24]=9;
 std::array<Prop,2> props{Box(2,0),Box(3,1)};assert(props[0].id!=props[1].id);Settings s;s.perLight=1;Selector selector;
 auto selected=selector.Select(l,props,{}, {},{},100,s);assert(selected.propCount==1&&selected.props[0]==0);
 // Retention survives small ranking changes for the same complete source.
 std::swap(props[0].centre,props[1].centre);
 selected=selector.Select(l,props,{}, {},{},116,s);assert(selected.props[0]==0);
 // Same key but changed room/source packet cannot inherit a previous choice.
 l.source.packet[27]=4;selected=selector.Select(l,props,{}, {},{},132,s);assert(selected.props[0]==1);
 props[1].id.generation++;std::swap(props[0].centre,props[1].centre);
 selected=selector.Select(l,props,{}, {},{},148,s);assert(selected.props[0]==0);
 l.mapped=true;selected=selector.Select(l,props,{}, {},{},164,s);assert(selected.propCount==0);
 std::array<Ped,1> people{{{{1,0,1},id}}};assert(selector.Select(l,{},people,{}, {},180,s).pedCount==0);
 l.mapped=false;assert(selector.Select(l,{},people,{}, {},196,s).pedCount==1);
 people[0].id.generation=0x80;assert(selector.Select(l,{},people,{}, {},212,s).pedCount==0);
 // An enclosing first primitive cannot be admitted by a separate clear arm.
 p=Box(0);p.count=2;p.shapes[0]={{0,0,8,1},{0,0,9,-1}};p.shapes[1]={{5,0,8,.1f},{6,0,8,-1}};
 assert(selector.Select(l,std::span(&p,1),{}, {},{},228,s).propCount==0);
 // Twelve constant-bank entries must never become twenty-four shapes when
 // all ranked posts have arms. Both primitives of each selected prop survive.
 std::array<Prop,7> posts{};
 for(unsigned n=0;n<posts.size();++n){Identity witness{0x30000+n*0x400,n,1,0x18000,7};
  assert(Build(posts[n],Matrix(3.f+n*2.f),{-2,-.1f,0},{0,.1f,4},0x67105bd6,witness,false)&&posts[n].count==2);}
 Settings fullBudget;auto arms=selector.Select(l,posts,{}, {},{},244,fullBudget);
 assert(arms.propCount==6&&arms.shapeCount==12);
 unsigned emitted=0;for(unsigned n=0;n<arms.propCount;++n)emitted+=posts[arms.props[n]].count;
 assert(emitted==12);
 fullBudget.perLight=11;arms=selector.Select(l,posts,{}, {},{},260,fullBudget);
 assert(arms.propCount==5&&arms.shapeCount==10);
 std::puts("Production proxy bounds, finite shapes, full source retention, generation, overlap and shadow-volume checks passed.");
}
