// Actual production Visit and Preserve; only external memory/view adapters
// come from the existing226 runtime fixture. No native game process is used.
#include "building-environment375.inc"
#include "native-building375-reference.hpp"
#include <cstdlib>
#include <limits>
namespace standalone::ReceiverCull226 {
#include "receiver374-reference375.inc"
}
template<class T>void Put375(uintptr_t at,const T& value){memcpy(reinterpret_cast<void*>(at),&value,sizeof(value));}
unsigned checks375{};
void Check375(bool value){++checks375;if(!value){std::cerr<<"FAIL375 "<<checks375<<'\n';std::exit(31);}}
bool Current375(uintptr_t entity){
#ifdef BUILDING375_OLD_ROUTE_MUTANT
 return standalone::ReceiverCull226::VisitOld375(entity,1);
#else
 return standalone::ReceiverCull226::Visit(entity,1);
#endif
}
int main(){
 using namespace standalone;using namespace ReceiverCull226;
 game=uintptr_t(VirtualAlloc(nullptr,0x1400000,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));Check375(game!=0);
 auto alloc=[](){auto p=uintptr_t(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));Check375(p!=0);return p;};
 const auto entity=alloc(),matrix=alloc(),info=alloc();
 Put375(entity,uint32_t(game+0xaaf554));Put375(entity+0x20,uint32_t(matrix));Put375(entity+0x28,uint32_t(1u<<6));Put375(entity+0x2e,int16_t(0));
 Put375(game+0xaaf554+0x5c,uint32_t(game+0x6314e0));Put375(game+0xe95cd8,uint32_t(info));
 const std::array<float,8> box{-1,-1,-1,0,1,1,1,0};memcpy(reinterpret_cast<void*>(info+0x20),box.data(),32);
 std::array<float,16> pose{};pose[0]=pose[5]=pose[10]=pose[15]=1;pose[12]=-10;
 memcpy(reinterpret_cast<void*>(matrix),pose.data(),64);
 std::array<float,4> sphere{0,0,0,1};Put375(info+0x10,sphere);
 binding={};binding.valid=true;binding.thread=GetCurrentThreadId();binding.frame=CShadows::frame;binding.volume.count=1;binding.volume.planes[0]={1,0,0,0};
 Check375(Current375(entity)); // both envelopes outside: original omission retained
 sphere[3]=20;Put375(info+0x10,sphere);
 Check375(VisitOld375(entity,1));Check375(!Current375(entity)); // actual old route wrongly omits the native sphere envelope
 sphere={11,0,0,1};Put375(info+0x10,sphere);Check375(!Current375(entity));
 sphere={0,0,0,1};Put375(info+0x10,sphere);Check375(Current375(entity));
 // No additional sphere read occurs on the AABB-intersects path. An unreadable
 // sphere behind that gate must not change admission or even be attempted.
 pose[12]=0;Put375(matrix,pose);Liberty20::mutateAddress=info+0x10;Liberty20::mutateOn=1;Liberty20::mutateReads=0;
 Check375(!Current375(entity));Check375(Liberty20::mutateReads==0);Liberty20::mutateAddress=0;
 pose[12]=-10;Put375(matrix,pose);
 Liberty20::mutateAddress=info+0x10;Liberty20::mutateOn=2;Liberty20::mutateReads=0;
 Check375(!Current375(entity));Check375(Liberty20::mutateReads==2);Liberty20::mutateAddress=0;Put375(info+0x10,sphere);
 // Negative/nonfinite radius/centre retain; a valid zero-radius sphere may cull.
 for(float bad:{-1.f,NAN,INFINITY}){sphere[3]=bad;Put375(info+0x10,sphere);Check375(!Current375(entity));}
 sphere={NAN,0,0,1};Put375(info+0x10,sphere);Check375(!Current375(entity));sphere={0,0,0,0};Put375(info+0x10,sphere);Check375(Current375(entity));
 // Raw W lanes are padding, not affine coefficients. Preserve the existing
 // conservative float-freshness rule: NaN padding still retains the draw.
 const uint32_t padding=0x7fc00123;for(unsigned i:{3u,7u,11u,15u})memcpy(&pose[i],&padding,4);
 Put375(matrix,pose);Check375(!Current375(entity));
 for(unsigned kind:{2u,3u,4u}){Put375(entity+0x28,uint32_t(kind<<6));Check375(!Current375(entity));}Put375(entity+0x28,uint32_t(1u<<6));
 Put375(game+0xaaf554+0x5c,uint32_t(game+0x6314e1));Check375(!Current375(entity));Put375(game+0xaaf554+0x5c,uint32_t(game+0x6314e0));
 // Actual original native getter instruction bytes, with ONLY its two absolute
 // model-table operands relocated to this private synthetic process table.
 auto code=alloc();memcpy(reinterpret_cast<void*>(code),native375.data(),native375.size());
 uint32_t table[1]{uint32_t(info)};unsigned operands=0;
 for(unsigned i=0;i+7<=native375.size();++i)if(native375[i]==0x8b&&native375[i+1]==4&&native375[i+2]==0x85){uint32_t old{};memcpy(&old,native375.data()+i+3,4);Check375(old==0x1295cd8);Put375(code+i+3,uint32_t(uintptr_t(table)));++operands;}
 Check375(operands==2);DWORD previous{};Check375(VirtualProtect(reinterpret_cast<void*>(code),4096,PAGE_EXECUTE_READ,&previous)!=FALSE);Check375(FlushInstructionCache(GetCurrentProcess(),reinterpret_cast<void*>(code),native375.size())!=FALSE);
 using Getter=float(__thiscall*)(void*,float*);const auto native=reinterpret_cast<Getter>(code);
 // Authenticated machine code evaluates float centre and returns unchanged
 // model radius. Compare our enclosure against it for affine/cancellation cases.
 uint32_t seed=375;auto number=[&](){seed=seed*1664525u+1013904223u;return float(int(seed%20001)-10000)/97.f;};
 for(unsigned n=0;n<4096;++n){
  for(unsigned i=0;i<4;++i)for(unsigned j=0;j<3;++j)pose[i*4+j]=number();
  sphere={number(),number(),number(),float(n%23)};
  if(n%4==0){pose[0]=1e20f;pose[4]=-1e20f;sphere[0]=sphere[1]=1;pose[12]=-.5f;}
  Put375(matrix,pose);Put375(info+0x10,sphere);std::array<float,4> result{};
  const auto returned=native(reinterpret_cast<void*>(entity),result.data());Check375(returned==sphere[3]);
  std::array<uint8_t,16> bytes{};memcpy(bytes.data(),sphere.data(),16);const auto enclosed=building_bounds375::Enclose(bytes,pose,true,{});
  Check375(enclosed.valid);double distance2=0;for(unsigned j=0;j<3;++j){const double delta=double(result[j])-(j==0?enclosed.centre.x:j==1?enclosed.centre.y:enclosed.centre.z);distance2+=delta*delta;}
  Check375(std::sqrt(distance2)+sphere[3]<=enclosed.radius+1e-6);
 }
 // No-matrix origin+heading is enclosed for every tested rotation; bad heading
 // and stale body/matrix/model bytes remain draw-preserving.
 Put375(entity+0x20,uint32_t(0));Put375(entity+0x10,std::array<float,4>{-10,0,0,0});sphere={0,0,0,1};Put375(info+0x10,sphere);Check375(Current375(entity));
 sphere={20,0,0,1};Put375(info+0x10,sphere);Check375(!Current375(entity));Put375(entity+0x1c,NAN);Check375(!Current375(entity));
 std::array<uint8_t,16> bytes{};sphere={3,4,5,2};memcpy(bytes.data(),sphere.data(),16);const auto root=building_bounds375::Enclose(bytes,{},false,{100,200,300});Check375(root.valid);
 for(unsigned n=0;n<360;++n){const double angle=n*.017453292519943295;const double x=3*std::cos(angle)-4*std::sin(angle),y=3*std::sin(angle)+4*std::cos(angle);Check375(std::sqrt(x*x+y*y+25)+2<=root.radius);}
 // Actual read-fault and FP/LastError wrapper boundary, including NaN sphere.
 Put375(entity+0x20,uint32_t(matrix));pose={};pose[0]=pose[5]=pose[10]=1;pose[12]=-10;Put375(matrix,pose);sphere={0,0,0,NAN};Put375(info+0x10,sphere);
 const auto control=_mm_getcsr();SetLastError(375);Check375(!Current375(entity));Check375(GetLastError()==375&&_mm_getcsr()==control);
 DWORD old{};Check375(VirtualProtect(reinterpret_cast<void*>(info),4096,PAGE_NOACCESS,&old)!=FALSE);Check375(!Current375(entity));Check375(VirtualProtect(reinterpret_cast<void*>(info),4096,old,&previous)!=FALSE);
 // Isolate failure of the NEW sphere read, with the old AABB fully readable.
 const auto pages=uintptr_t(VirtualAlloc(nullptr,8192,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));Check375(pages!=0);const auto edgeInfo=pages+4096-0x20;
 memcpy(reinterpret_cast<void*>(edgeInfo+0x20),box.data(),32);sphere={0,0,0,1};Put375(edgeInfo+0x10,sphere);Put375(game+0xe95cd8,uint32_t(edgeInfo));
 Check375(VirtualProtect(reinterpret_cast<void*>(pages),4096,PAGE_NOACCESS,&old)!=FALSE);Check375(VisitOld375(entity,1));Check375(!Current375(entity));
 Check375(VirtualProtect(reinterpret_cast<void*>(pages),4096,old,&previous)!=FALSE);Put375(game+0xe95cd8,uint32_t(info));Check375(VirtualFree(reinterpret_cast<void*>(pages),0,MEM_RELEASE)!=FALSE);
 // Discriminating full callback preservation: the synthetic external reader
 // deliberately clobbers LastError/MXCSR on every read, including read failures.
 sphere={0,0,0,1};Put375(info+0x10,sphere);Liberty20::perturb375=true;
 alignas(16) unsigned char before[512]{},after[512]{};
 _fxsave(before);SetLastError(0x375);const bool result375=Current375(entity);const auto error375=GetLastError();_fxsave(after);
 Check375(result375&&error375==0x375&&memcmp(before,after,160)==0);
 Check375(VirtualProtect(reinterpret_cast<void*>(info),4096,PAGE_NOACCESS,&old)!=FALSE);
 _fxsave(before);SetLastError(0x376);const bool fault375=Current375(entity);const auto faultError375=GetLastError();_fxsave(after);
 Check375(!fault375&&faultError375==0x376&&memcmp(before,after,160)==0);
 Check375(VirtualProtect(reinterpret_cast<void*>(info),4096,old,&previous)!=FALSE);
 Liberty20::perturb375=false;
 for(auto at:{code,entity,matrix,info,game})Check375(VirtualFree(reinterpret_cast<void*>(at),0,MEM_RELEASE)!=FALSE);
 std::cout<<"PASS375 "<<checks375<<" actual Visit, unchanged AABB gate, native machine envelope, freshness and unknown admission checks; no visual/FPS claim\n";
}
