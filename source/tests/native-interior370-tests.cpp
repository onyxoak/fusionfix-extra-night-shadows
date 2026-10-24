#include "core/NativeInteriorPriority370.hpp"
#include "core/NativeShadowContinuity42.hpp"
#include "core/PlayerInterior345.hpp"
#include "core/ShadowViewPriority.hpp"
#include "core/ShadowVolumeVisibility43.hpp"
#include "core/ShadowReach.hpp"
#include <cstring>
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <numeric>
#include <random>
using Continuity=fusionfix::shadows::NativeShadowContinuity42;
struct {fusionfix::shadows::ShadowView view{};fusionfix::shadows::ShadowVolumeFrustum20 volumeFrustum{};fusionfix::shadows::Vec3 player{};native_interior370::Scope interior370;std::array<Continuity::Candidate,15> nativeCandidates{};} state;
bool reject370=false;
bool (*originalInterior370)(native_interior370::Scope&,unsigned,bool) noexcept=nullptr;
bool Check370(native_interior370::Scope& s,int32_t,int32_t) noexcept {if(reject370)s.valid=false;return s.valid;}
bool (*currentInterior370)(native_interior370::Scope&,int32_t,int32_t) noexcept=Check370;
#include "helpers370.inc"
namespace Memory370 {
std::array<uint8_t,0x20000> memory{};
bool Copy(uintptr_t address,void* out,size_t n) noexcept {if(address<0x10000||address+n>0x30000)return false;std::memcpy(out,memory.data()+address-0x10000,n);return true;}
template<class T> void Put(uintptr_t at,const T& value){assert(at>=0x10000&&at+sizeof(value)<=0x30000);std::memcpy(memory.data()+at-0x10000,&value,sizeof(value));}
#include "identity370.inc"
#include "cache370.inc"
}
namespace PlayerShadowAllocation {}
namespace ModelEffectObserver {struct LastErrorScope{~LastErrorScope()noexcept{}};}
namespace Original370 {
unsigned reads{},protectedCandidates{},revoked{};uint32_t currentBank=0x40000,currentCount=15;
struct Settings {int Get(const char*)const noexcept{return 40;}} FusionFixSettings;
bool Context(native_interior370::Scope& s)noexcept{return native_interior370::Context(s,40,70,currentBank,currentCount);}
bool Copy(uintptr_t at,void* out,size_t n)noexcept{++reads;return Memory370::Copy(at,out,n);}
bool Key(uint32_t)noexcept{return true;}
bool Revoke(native_interior370::Scope& s)noexcept{s.valid=false;++revoked;return false;}
using Memory370::CurrentKey;
bool Cache(native_interior370::Cache&) noexcept{return false;}
#include "original370.inc"
}
unsigned checks{};
void Check(bool b){++checks;assert(b);}
native_interior370::Scope Scope(){native_interior370::Scope s{};s.frame=40;s.thread=70;s.ped=0x20000;s.interior=12550;s.room=1;s.bank=0x40000;s.count=15;s.valid=true;for(unsigned i=0;i<8;++i)s.cache[i]={100+i,642854329+i};return s;}
native_interior370::Packet Packet(unsigned i){native_interior370::Packet p{};p[8]=std::bit_cast<uint32_t>(80.f+float(i));p[9]=std::bit_cast<uint32_t>(-337.f);p[10]=std::bit_cast<uint32_t>(11.f);p[12]=p[13]=p[14]=p[16]=std::bit_cast<uint32_t>(1.f);p[17]=i&1?2u:0u;p[18]=0x67;p[21]=std::bit_cast<uint32_t>(3.8f);p[24]=642854329+i;p[25]=i;p[26]=12550;p[27]=1;return p;}
int main(){
 using namespace Memory370;
 player_interior345::Identity id{};id.root=0x11000;id.slot=2;id.generation=7;id.header={0x20000,0x18000,5,0x100,0,1};
 Put(0x10000,id.root);Put(id.root,id.header);Put(0x18002,uint8_t(7));
 Check(IdentityCurrent(0x10000,0x20200,id));
 for(unsigned field=0;field<4;++field){auto h=id.header;switch(field){case 0:h.storage+=0x100;break;case 1:h.flags++;break;case 2:h.size++;break;case 3:h.stride++;break;}Put(id.root,h);Check(!IdentityCurrent(0x10000,0x20200,id));}
 auto h=id.header;h.first=4;h.used=5;Put(id.root,h);Check(IdentityCurrent(0x10000,0x20200,id));
 Put(0x18002,uint8_t(8));Check(!IdentityCurrent(0x10000,0x20200,id));Put(0x18002,uint8_t(7));
 Put(0x10000,uint32_t(0x12000));Check(!IdentityCurrent(0x10000,0x20200,id));Put(0x10000,id.root);
 auto s=Scope();auto p=Packet(0);
 Check(!OriginalIndex370(0,false)); // Missing callback keeps the original path.
 Check(CurrentKey(p,s.cache));auto ages=s.cache;for(auto& row:ages)++row[0];Check(CurrentKey(p,ages));
 ages[7][1]=p[24];Check(!CurrentKey(p,ages));ages=s.cache;ages[0][1]++;Check(!CurrentKey(p,ages));
 Check(native_interior370::Context(s,40,70,0x40000,15));
 Original370::currentBank=0x50000;Check(!Original370::Original(s,0,false)&&Original370::reads==0);
 Original370::currentBank=0x40000;Original370::currentCount=1;Check(!Original370::Original(s,1,false)&&Original370::reads==0);
 Original370::currentCount=15;Check(!Original370::Original(s,0,false)&&Original370::reads==1); // inaccessible captured bank refuses without raw access.
 for(unsigned field=0;field<5;++field){auto q=s;switch(field){case 0:++q.frame;break;case 1:++q.thread;break;case 2:++q.bank;break;case 3:++q.count;break;case 4:q.valid=false;break;}Check(!native_interior370::Context(q,40,70,0x40000,15));}
 Check(native_interior370::Remember(s,p,0,false,false));Check(native_interior370::SameProof(s,p,0));
 for(unsigned i=0;i<30;++i){auto q=p;q[i]^=1;Check(!native_interior370::SameProof(s,q,0));}
 auto conflict=p;conflict[8]^=1;Check(!native_interior370::Remember(s,conflict,0,false,false)&&!s.valid);
 s=Scope();Check(!native_interior370::Qualifies(s,p,0,true,false));Check(!native_interior370::Qualifies(s,p,0,false,true));
 for(auto flags:{0x63u,0x65u,0x167u,0x467u}){auto q=p;q[18]=flags;Check(!native_interior370::Qualifies(s,q,0,false,false));}
 for(auto room:{0u,128u,255u,UINT32_MAX}){auto q=p;q[27]=room;Check(!native_interior370::Qualifies(s,q,0,false,false));}
 auto q=p;q[26]++;Check(!native_interior370::Qualifies(s,q,0,false,false));q=p;q[25]=8;Check(!native_interior370::Qualifies(s,q,0,false,false));
 s.cache[1][1]=p[24];Check(!native_interior370::Qualifies(s,p,0,false,false));s=Scope();s.cache[0][0]++;Check(native_interior370::Qualifies(s,p,0,false,false));
 // Same interior, different actual source room is intentional: no Niko room bubble.
 p[27]=4;Check(native_interior370::Qualifies(s,p,0,false,false));
 state.interior370=s;Check(InteriorPreview370());state.interior370.valid=false;Check(InteriorPreview370()); // Revocation cannot reactivate zero-write skipping.
 state.interior370={};Check(!InteriorPreview370());state.interior370=s;
 // Actual comparator helper: four original requests vs eleven added requests.
 for(unsigned i=0;i<15;++i){auto& c=state.nativeCandidates[i];c.flags=0x67;c.observed=true;c.identity=i+1;c.nativeInterior370=i<4;c.focusDistance=i<4?99999.f:0.001f;c.visualImportance=i<4?1.f:5.f;}
 std::mt19937 random(370);
 for(unsigned trial=0;trial<100;++trial){std::array<unsigned,15> order{};std::iota(order.begin(),order.end(),0);std::shuffle(order.begin(),order.end(),random);
  // Native distance tie comparator provided only when Compare returns1.
  std::stable_sort(order.begin(),order.end(),[](unsigned a,unsigned b){const int result=CompareInterior370(1,int32_t(a),int32_t(b));return result==0||(result==1&&a<b);});
  for(unsigned i=0;i<4;++i)Check(order[i]==i);
  for(auto native:{0,1,2})for(unsigned i=0;i<4;++i)for(unsigned j=0;j<4;++j)Check(CompareInterior370(native,int32_t(i),int32_t(j))==native);
  for(auto& c:state.nativeCandidates)c.focusDistance=float(random()%10000);
 }
 // Original vehicle peers remain below the intentional original-interior group.
 for(int native:{0,1,2}){state.nativeCandidates[4].flags=0x106;Check(CompareInterior370(native,0,4)==0);Check(CompareInterior370(native,4,0)==2);
  state.nativeCandidates[4].flags=0x406;Check(CompareInterior370(native,0,4)==native);Check(CompareInterior370(native,4,0)==native);}
 state.nativeCandidates[4].flags=0x106;state.nativeCandidates[4].ownBeam=true;state.nativeCandidates[4].stableOrder=1;
 for(int native:{0,1,2}){Check(CompareInterior370(native,0,4)==2);Check(CompareInterior370(native,4,0)==0);}
 state.nativeCandidates[4].ownBeam=false;state.nativeCandidates[4].stableOrder=0;state.nativeCandidates[4].flags=0x67;
 reject370=true;state.nativeCandidates[0].focusDistance=100;state.nativeCandidates[4].focusDistance=1;
 auto a=state.nativeCandidates[0],b=state.nativeCandidates[4];a.nativeInterior370=false;
 Check(CompareInterior370(1,0,4)==Continuity::Compare(1,a,b));Check(!state.interior370.valid);Check(InteriorPreview370());
 std::printf("native-interior370: %u checks passed\n",checks);
}
