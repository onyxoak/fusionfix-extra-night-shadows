#include "core/ProxyShadowShapes278.hpp"
#include "ProxyShapes371.hpp"
#include "core/ShadowFloatingPointState.hpp"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <random>
#include <vector>
#include <intrin.h>
#include <xmmintrin.h>
using namespace proxy278;
static uint64_t checks372{},classifications372{},selections372{},helpers372{},internalStatusDifferences372{},guarded372{};
#define CHECK372(x) do { ++checks372; if(!(x)){std::fprintf(stderr,"372 failed line %d: %s\n",__LINE__,#x);std::exit(31);} }while(false)
template<class To,class From> To Copy372(const From& from) noexcept {
 static_assert(sizeof(To)==sizeof(From)&&std::is_trivially_copyable_v<To>&&std::is_trivially_copyable_v<From>);
 To out;std::memcpy(&out,&from,sizeof(out));return out;
}
struct FP372 {uint16_t control{},status{};uint32_t mxcsr{};bool operator==(const FP372&)const=default;};
__declspec(noinline) FP372 ReadFP372() noexcept {
 uint16_t cw{},sw{};__asm fnstcw cw
 __asm fnstsw sw
 return {cw,sw,_mm_getcsr()};
}
// A POD environment snapshot avoids FP arithmetic while observing sticky state.
struct Environment372 {
 uint32_t env[7]{};uint32_t mxcsr{};
 Environment372() noexcept {
  auto* p=env;__asm mov eax,p
  __asm fnstenv [eax]
  __asm fldenv [eax]
  mxcsr=_mm_getcsr();
 }
 ~Environment372() noexcept {auto* p=env;__asm mov eax,p
  __asm fldenv [eax]
  _mm_setcsr(mxcsr);
 }
};
struct Mode372 {uint16_t control;uint32_t mxcsr;};
__declspec(noinline) void Seed372(Mode372 mode,unsigned seed) noexcept {
 uint32_t env[7];__asm fnstenv env
 env[0]=(env[0]&0xffff0000u)|mode.control;
 env[1]=(env[1]&0xffff7f40u)|(seed&63u);
 __asm fldenv env
 _mm_setcsr((mode.mxcsr&~63u)|(seed&63u));
 _ReadWriteBarrier();
}
__declspec(noinline) bool OldFloat372(float value) noexcept {return std::isfinite(value);}
__declspec(noinline) bool NewFloat372(float value) noexcept {return Finite372(value);}
__declspec(noinline) bool OldVector372(V value) noexcept {return vehicle_box216::Finite(value);}
__declspec(noinline) bool NewVector372(V value) noexcept {return Finite372(value);}
struct HeldMirror372 {Source source{};uint32_t key{},tick{};std::array<Identity,12> identities{};std::array<Identity,4> pedIdentities{};bool live{};};
using State372=std::array<HeldMirror372,256>;
static_assert(sizeof(State372)==sizeof(Selector)&&sizeof(State372)==sizeof(baseline371::Selector));
static_assert(std::is_standard_layout_v<Selector>&&std::is_standard_layout_v<baseline371::Selector>);
void SameState372(const baseline371::Selector& old,const Selector& next) {
 const auto a=Copy372<State372>(old),b=Copy372<State372>(next);
 for(unsigned i=0;i<a.size();++i){CHECK372(a[i].source.packet==b[i].source.packet);CHECK372(a[i].source.issuer==b[i].source.issuer);
  CHECK372(a[i].key==b[i].key&&a[i].tick==b[i].tick&&a[i].live==b[i].live);
  CHECK372(a[i].identities==b[i].identities&&a[i].pedIdentities==b[i].pedIdentities);}
}
void SameSelection372(const baseline371::Selection& old,const Selection& next) {
 CHECK372(old.props==next.props&&old.peds==next.peds);
 CHECK372(old.propCount==next.propCount&&old.pedCount==next.pedCount&&old.shapeCount==next.shapeCount);
}
bool Bits372(float a,float b) noexcept {return std::bit_cast<uint32_t>(a)==std::bit_cast<uint32_t>(b);}
void SameProp372(const baseline371::Prop& old,const Prop& next) {
 CHECK372(old.id==Copy372<baseline371::Identity>(next.id));CHECK372(old.count==next.count&&old.post==next.post&&old.inMaps==next.inMaps);
 CHECK372(Bits372(old.centre.x,next.centre.x)&&Bits372(old.centre.y,next.centre.y)&&Bits372(old.centre.z,next.centre.z)&&Bits372(old.reach,next.reach));
 for(unsigned i=0;i<2;++i)for(unsigned j=0;j<4;++j){CHECK372(Bits372(old.shapes[i].a[j],next.shapes[i].a[j]));CHECK372(Bits372(old.shapes[i].b[j],next.shapes[i].b[j]));}
 for(unsigned j=0;j<16;++j)CHECK372(Bits372(old.pose[j],next.pose[j]));
}
Pose Matrix372(float x,float y,float z){Pose p{};p[0]=p[5]=p[10]=p[15]=1;p[12]=x;p[13]=y;p[14]=z;return p;}
struct Population372 {
 std::array<Prop,96> props{};std::array<Ped,48> peds{};
 std::array<baseline371::Prop,96> oldProps{};std::array<baseline371::Ped,48> oldPeds{};
 Population372(){
  for(unsigned i=0;i<props.size();++i){
   CHECK372(Build(props[i],Matrix372(float(int(i%12)-6)*2.f,float(int(i/12)-4)*2.f,0),{-.3f,-.3f,0},{.3f,.3f,3},i%3?0:0x67105BD6,
    {0x20000+i*0x400,i,1,0x10000,7,0x20000,0x50000,0x400,100},i%2!=0));
  }
  for(unsigned i=0;i<peds.size();++i)peds[i]={{float(int(i%8)-4)*1.5f,float(int(i/8)-3)*1.5f,1},
   {0x90000+i*0x400,i,1,0x11000,8,0x90000,0xa0000,0x400,100}};
  oldProps=Copy372<decltype(oldProps)>(props);oldPeds=Copy372<decltype(oldPeds)>(peds);
 }
};
void Classify372(Mode372 mode,uint32_t bits,unsigned seed) {
 const float v=std::bit_cast<float>(bits);const V vec{1.f,v,0.f};
 Seed372(mode,seed);const auto before=ReadFP372();const bool of=OldFloat372(v);const auto ofs=ReadFP372();
 Seed372(mode,seed);const bool nf=NewFloat372(v);const auto nfs=ReadFP372();
 CHECK372(of==nf&&ofs==nfs&&ofs==before);
 Seed372(mode,seed);const bool ov=OldVector372(vec);const auto ovs=ReadFP372();
 Seed372(mode,seed);const bool nv=NewVector372(vec);const auto nvs=ReadFP372();
 CHECK372(ov==nv&&ovs==nvs&&ovs==before);++classifications372;
}
void Helpers372(Mode372 mode,const std::array<float,16>& edge) {
 for(unsigned n=0;n<edge.size();++n){
  Pose pose=Matrix372(2,3,0);pose[n]=edge[n];Settings set{};if(n%2)set.scale=edge[n];
  Prop a{};baseline371::Prop b{};const Identity id{0x20000,1,1,0x10000,7,0x20000,0x50000,0x400,100};
  Seed372(mode,n%3?0:63);const bool old=baseline371::Build(b,pose,{-1,-1,0},{1,1,3},0,Copy372<baseline371::Identity>(id),false,Copy372<baseline371::Settings>(set));const auto os=ReadFP372();
  Seed372(mode,n%3?0:63);const bool next=Build(a,pose,{-1,-1,0},{1,1,3},0,id,false,set);const auto ns=ReadFP372();
  if(old!=next||!(os==ns))std::fprintf(stderr,"Build mismatch edge%u bits%08x modeCW%04x CSR%08x old%u new%u states old[%04x,%04x,%08x] new[%04x,%04x,%08x]\n",n,std::bit_cast<uint32_t>(edge[n]),mode.control,mode.mxcsr,unsigned(old),unsigned(next),os.control,os.status,os.mxcsr,ns.control,ns.status,ns.mxcsr);
  CHECK372(old==next&&os==ns);SameProp372(b,a);
  float view[4][4]{},projection[4][4]{};for(unsigned k=0;k<4;++k)view[k][k]=projection[k][k]=1;view[n%4][n/4]=edge[n];
  std::array<Plane,5> planes{};std::array<baseline371::Plane,5> oldPlanes{};
  Seed372(mode,0);const auto op=baseline371::Planes(view,projection,oldPlanes);const auto ops=ReadFP372();
  Seed372(mode,0);const auto np=Planes(view,projection,planes);const auto nps=ReadFP372();
  CHECK372(op==np&&ops==nps);CHECK372(std::memcmp(oldPlanes.data(),planes.data(),sizeof(planes))==0);++helpers372;
 }
}
void Sequences372(Mode372 mode,Population372& pop,const std::array<float,16>& edge,unsigned count) {
 auto old=std::make_unique<baseline371::Selector>();auto next=std::make_unique<Selector>();
 for(unsigned i=0;i<count;++i){
  Light light{};light.position={float(int(i%7)-3),float(int(i%5)-2),8};light.radius=25;light.key=9+i%40;light.type=i%4;
  light.direction={0,0,-1};light.outer=.7f;light.mapped=i%5==0;light.flags=i%7==0?0x100u:0;light.cached=i%11==0;
  light.source.issuer={0xb0000,i%40,1,0x10000,7,0xb0000,0xc0000,0x320,100};light.source.packet[24]=light.key;
  Settings settings{};settings.perLight=1+i%12;V focus{};
  if(i%3==0){switch(i%8){case 0:light.position.x=edge[i%16];break;case 1:light.radius=edge[i%16];break;case 2:focus.z=edge[i%16];break;
   case 3:settings.pedHeight=edge[i%16];break;case 4:settings.pedRadius=edge[i%16];break;case 5:light.outer=edge[i%16];break;
   case 6:light.direction.y=edge[i%16];break;default:settings.pedFootBelow=edge[i%16];break;}}
  const unsigned propIndex=i%unsigned(pop.props.size()),pedIndex=i%unsigned(pop.peds.size());
  const auto savedProp=pop.props[propIndex];const auto savedPed=pop.peds[pedIndex];
  if(i%2==0){switch(i%6){case 0:pop.props[propIndex].centre.x=edge[i%16];break;case 2:pop.props[propIndex].reach=edge[i%16];break;
   default:pop.props[propIndex].shapes[0].a[3]=edge[i%16];break;}}
  if(i%3==0)pop.peds[pedIndex].position.z=edge[(i/3)%16];
  pop.oldProps[propIndex]=Copy372<baseline371::Prop>(pop.props[propIndex]);pop.oldPeds[pedIndex]=Copy372<baseline371::Ped>(pop.peds[pedIndex]);
  const auto oldLight=Copy372<baseline371::Light>(light);const auto oldSet=Copy372<baseline371::Settings>(settings);
  const auto oldFocus=Copy372<baseline371::V>(focus);const uint32_t tick=UINT32_MAX-300+i*11;
  const unsigned seed=i%3?0:63;
  Seed372(mode,seed);const auto a=old->Select(oldLight,pop.oldProps,pop.oldPeds,oldFocus,{},tick,oldSet);const auto afp=ReadFP372();
  Seed372(mode,seed);const auto b=next->Select(light,pop.props,pop.peds,focus,{},tick,settings);const auto bfp=ReadFP372();
  // Classification itself must preserve every state bit. Whole arithmetic can
  // have different internal x87 sticky/condition flags after code generation;
  // production's actual full FP guard restores those at its callback boundary.
  if(!(afp==bfp))++internalStatusDifferences372;
  CHECK372(afp.control==bfp.control&&(afp.status&0x3800u)==(bfp.status&0x3800u)&&
   (afp.mxcsr&~63u)==(bfp.mxcsr&~63u));SameSelection372(a,b);SameState372(*old,*next);++selections372;
  pop.props[propIndex]=savedProp;pop.peds[pedIndex]=savedPed;
  pop.oldProps[propIndex]=Copy372<baseline371::Prop>(savedProp);pop.oldPeds[pedIndex]=Copy372<baseline371::Ped>(savedPed);
 }
}
// Invoke the unchanged production guard, not a test substitute.
template<class SelectorT,class LightT,class PropT,class PedT,class FocusT>
__declspec(noinline) auto GuardedCall372(SelectorT& selector,const LightT& light,const PropT& props,const PedT& peds,FocusT focus,unsigned tick) {
 const fusionfix::shadows::FloatingPointState guard;
 return selector.Select(light,props,peds,focus,{},tick);
}
struct ExtendedState372 {alignas(16) unsigned char fx[512]{};unsigned char env[28]{};};
__declspec(noinline) void ReadExtended372(ExtendedState372& out) noexcept {
 _fxsave(out.fx);auto* env=out.env;__asm mov eax,env
 __asm fnstenv [eax]
 __asm fldenv [eax]
}
void SameExtended372(const ExtendedState372& before,const ExtendedState372& after) {
 CHECK372(std::memcmp(before.env,after.env,28)==0);
 CHECK372(std::memcmp(before.fx,after.fx,28)==0);
 // Eight x87 register payloads, excluding reserved padding. XMM registers are
 // ordinary C++ caller-clobbered registers and also protected by the midhook.
 for(unsigned i=0;i<8;++i)CHECK372(std::memcmp(before.fx+32+i*16,after.fx+32+i*16,10)==0);
}
void GuardBoundary372(Mode372 mode,Population372& pop) {
 auto old=std::make_unique<baseline371::Selector>();auto next=std::make_unique<Selector>();
 for(unsigned i=0;i<8;++i){
  Light light{};light.position={2,2,8};light.radius=25;light.key=9;light.type=i%4;light.mapped=i%2==0;light.flags=i%3?0:0x100u;light.direction={0,0,-1};light.outer=.7f;
  const auto oldLight=Copy372<baseline371::Light>(light);const V focus{};ExtendedState372 before{},after{},beforeNew{},afterNew{};
  Seed372(mode,i%2?63u:0u);__asm fld1
  ReadExtended372(before);
  const auto a=GuardedCall372(*old,oldLight,pop.oldProps,pop.oldPeds,Copy372<baseline371::V>(focus),1000+i);
  ReadExtended372(after);SameExtended372(before,after);
  __asm fstp st(0)
  Seed372(mode,i%2?63u:0u);__asm fld1
  ReadExtended372(beforeNew);
  const auto b=GuardedCall372(*next,light,pop.props,pop.peds,focus,1000+i);
  ReadExtended372(afterNew);SameExtended372(beforeNew,afterNew);
  __asm fstp st(0)
  SameSelection372(a,b);SameState372(*old,*next);++guarded372;
 }
}
static volatile unsigned sink372{};
template<class F> double Timed372(F&& f){const auto begin=std::chrono::steady_clock::now();const auto n=f();const auto end=std::chrono::steady_clock::now();sink372=n;return std::chrono::duration<double,std::micro>(end-begin).count();}
void Benchmark372(Population372& pop){
 std::puts("{\"limits\":\"Offline actual full Select CPU timings; no gameplay FPS claim.\",\"workloads\":[");bool comma=false;
 for(unsigned type:{1u,2u})for(unsigned props:{0u,16u,96u})for(unsigned peds:{0u,8u,48u})for(unsigned family:{0u,1u,2u,3u,4u}){
  Light light{};light.position={0,0,8};light.radius=25;light.direction={0,0,-1};light.outer=.7f;light.key=99;light.type=type;light.mapped=family==1||family==2;light.flags=family==2?0x100u:0;if(family==3)light.radius=std::bit_cast<float>(0x7fc00000u);if(family==4)light.position.x=std::bit_cast<float>(0x7f800001u);
  const auto oldLight=Copy372<baseline371::Light>(light);auto old=std::make_unique<baseline371::Selector>();auto next=std::make_unique<Selector>();std::array<double,7>a{},b{};
  SameSelection372(old->Select(oldLight,{pop.oldProps.data(),props},{pop.oldPeds.data(),peds},{},{},999),next->Select(light,{pop.props.data(),props},{pop.peds.data(),peds},{},{},999));SameState372(*old,*next);
  for(unsigned pair=0;pair<a.size();++pair){
   auto baseline=[&]{unsigned sum=0;for(unsigned i=0;i<256;++i)sum+=old->Select(oldLight,{pop.oldProps.data(),props},{pop.oldPeds.data(),peds},{},{},1000+i).shapeCount;return sum;};
   auto candidate=[&]{unsigned sum=0;for(unsigned i=0;i<256;++i)sum+=next->Select(light,{pop.props.data(),props},{pop.peds.data(),peds},{},{},1000+i).shapeCount;return sum;};
   if(pair%2){b[pair]=Timed372(candidate);a[pair]=Timed372(baseline);}else{a[pair]=Timed372(baseline);b[pair]=Timed372(candidate);}
  }
  std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());
  std::printf("%s{\"type\":%u,\"props\":%u,\"peds\":%u,\"family\":%u,\"calls\":256,\"old_median_us\":%.3f,\"new_median_us\":%.3f}",comma?",\n":"",type,props,peds,family,a[3],b[3]);comma=true;
 }
 std::puts("]}");
}
int main(int argc,char** argv){
 Environment372 restore;Population372 pop;
 const std::array<float,16> edge{0.f,-0.f,std::bit_cast<float>(1u),std::bit_cast<float>(0x80000001u),std::numeric_limits<float>::min(),std::numeric_limits<float>::max(),
  std::numeric_limits<float>::infinity(),-std::numeric_limits<float>::infinity(),std::bit_cast<float>(0x7f800001u),std::bit_cast<float>(0xff800001u),
  std::bit_cast<float>(0x7fc00000u),std::bit_cast<float>(0xffc12345u),.5f,1.f,-1.f,25.f};
 unsigned modes=0;
 for(unsigned precision:{0u,2u,3u})for(unsigned xround=0;xround<4;++xround)for(unsigned sround=0;sround<4;++sround)for(unsigned flush=0;flush<4;++flush){
  const Mode372 mode{uint16_t(0x007fu|(precision<<8)|(xround<<10)),0x1f80u|(sround<<13)|((flush&1u)<<15)|((flush&2u)<<5)};
  for(unsigned sign=0;sign<2;++sign)for(unsigned exp=0;exp<256;++exp)for(uint32_t mantissa:{0u,1u,0x3fffffu,0x400000u,0x7fffffu})
   for(unsigned seed:{0u,1u,63u})Classify372(mode,(sign<<31)|(exp<<23)|mantissa,seed);
  Helpers372(mode,edge);Sequences372(mode,pop,edge,64);GuardBoundary372(mode,pop);++modes;
 }
 const Mode372 normal{0x027fu,0x1f80u};std::mt19937 rng(0x372371u);
 for(unsigned i=0;i<65536;++i)Classify372(normal,rng(),i%64);
 Sequences372(normal,pop,edge,4096);Seed372(normal,0);
 std::fprintf(stderr,"372 passed: %llu checks, %llu classification/state probes, %llu sequence selections, %llu helpers, %llu exact external guard cases, %llu internal arithmetic status differences, %u FP modes\n",checks372,classifications372,selections372,helpers372,guarded372,internalStatusDifferences372,modes);
 if(argc==2&&std::strcmp(argv[1],"--benchmark")==0)Benchmark372(pop);
 return 0;
}
