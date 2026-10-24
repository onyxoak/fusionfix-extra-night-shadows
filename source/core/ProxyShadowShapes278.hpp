#pragma once
// GPL-3.0. Adapted from MrBulkinAleksey's vehicleboxshadows.ixx,
// revision7416fdf99884ca617d8f56c41ad7ff1af5b38000. Standalone integration
// retains bounded snapshots, generation witnesses and the existing real shadows.
#include "VehicleBoxFallback216.hpp"
#include <span>
#include <limits>
#include <bit>
namespace proxy278 {
using V=vehicle_box216::V;
using Pose=std::array<float,16>;
inline V Add(V a,V b) noexcept{return {a.x+b.x,a.y+b.y,a.z+b.z};}
inline V Sub(V a,V b) noexcept{return {a.x-b.x,a.y-b.y,a.z-b.z};}
inline V Mul(V a,float s) noexcept{return {a.x*s,a.y*s,a.z*s};}
inline float Dot(V a,V b) noexcept{return a.x*b.x+a.y*b.y+a.z*b.z;}
inline float Length(V a) noexcept{return std::sqrt(Dot(a,a));}
using vehicle_box216::Finite;
// Keep these exact binary32 classification predicates local to the proxy core.
// No arithmetic/conversion is needed, including for signaling NaN payloads.
static_assert(sizeof(float)==sizeof(uint32_t)&&std::numeric_limits<float>::is_iec559&&
 std::numeric_limits<float>::digits==24&&std::numeric_limits<float>::max_exponent==128);
inline bool Finite372(float value) noexcept {
 return (std::bit_cast<uint32_t>(value)&0x7f800000u)!=0x7f800000u;
}
inline bool Finite372(V value) noexcept {
 return Finite372(value.x)&&Finite372(value.y)&&Finite372(value.z);
}

inline V World(const Pose& m,V p) noexcept{return {m[12]+m[0]*p.x+m[4]*p.y+m[8]*p.z,m[13]+m[1]*p.x+m[5]*p.y+m[9]*p.z,m[14]+m[2]*p.x+m[6]*p.y+m[10]*p.z};}
struct Shape {std::array<float,4> a{},b{};};
static_assert(sizeof(Shape)==32);
struct Identity {uint32_t owner{},slot{},generation{},pool{},model{};
 uint32_t storage{},flags{},stride{},size{};
 bool operator==(const Identity&)const=default;};
inline bool Valid(Identity id) noexcept {return id.owner>=0x10000&&id.slot<4096&&id.generation<0x80&&id.pool>=0x10000;}
struct Prop {
 std::array<Shape,2> shapes{};V centre{};float reach{};
 Identity id{};unsigned count{};bool post{},inMaps{};Pose pose{};
};
struct Ped {V position{};Identity id{};};
struct Settings {float distance=80.f,scale=.85f,postRadius=.12f,armRadius=.08f,pedRadius=.25f,pedHeight=1.75f,pedFootBelow=1.f;unsigned perLight=12;};
inline bool IsPost(uint32_t h) noexcept {
 switch(h){
 case 0x67105BD6:case 0x46C33C49:case 0xD7B45B49:case 0x12272A5F:case 0xBA49A074:case 0xBAA79CDA:
 case 0x3A8020FF:case 0x70AB8D51:case 0x9EED69D4:case 0x97DFDA59:case 0x4AF44083:case 0x5B38E534:
 case 0x6CB90840:case 0x0B9145F2:case 0x1CD7687E:case 0x307B9012:case 0x2D7E0A07:case 0x2E9B0C05:
 case 0x70A9D8E5:case 0xBEF47579:case 0x1485E82F:case 0xD4E8589D:case 0x9A978A05:case 0x3D4E4F74:
 case 0x0F1C59B2:case 0x517FD33A:return true;default:return false;
 }
}
inline void Capsule(Prop& p,V a,V b,float radius) noexcept {
 if(p.count>=2)return;
 p.shapes[p.count++]={{a.x,a.y,a.z,radius},{b.x,b.y,b.z,-1.f}};
}
inline bool Build(Prop& out,const Pose& m,V lo,V hi,uint32_t hash,Identity id,bool inMaps,const Settings& s={}) noexcept {
 out={};if(!Finite(lo)||!Finite(hi)||!Valid(id)||!std::isfinite(s.scale)||s.scale<=0||s.scale>1||
  !std::isfinite(s.postRadius)||s.postRadius<.02f||s.postRadius>.5f||!std::isfinite(s.armRadius)||s.armRadius<.02f||s.armRadius>.5f)return false;
 for(float f:m)if(!std::isfinite(f))return false;
 const V half=Mul(Sub(hi,lo),.5f),mid=Mul(Add(hi,lo),.5f);
 if(half.x<0||half.y<0||half.z<0||std::max({half.x,half.y,half.z})<.15f||std::max({half.x,half.y,half.z})>8)return false;
 // Authored rest bounds below assume rigid entities; reject scaled/sheared
 // transforms rather than shrinking a possible shadow through a bad bound.
 const V x{m[0],m[1],m[2]},y{m[4],m[5],m[6]},z{m[8],m[9],m[10]};
 for(V v:{x,y,z})if(std::abs(Dot(v,v)-1.f)>.05f)return false;
 if(std::abs(Dot(x,y))>.02f||std::abs(Dot(x,z))>.02f||std::abs(Dot(y,z))>.02f)return false;
 out.id=id;out.pose=m;out.inMaps=inMaps;out.post=m[10]>.95f&&IsPost(hash);
 if(out.post){
  Capsule(out,World(m,{0,0,lo.z}),World(m,{0,0,hi.z-s.postRadius}),s.postRadius);
  const float rx=std::max(std::abs(lo.x),std::abs(hi.x)),ry=std::max(std::abs(lo.y),std::abs(hi.y));
  const bool along=rx>=ry;
  if(std::max(rx,ry)>1.f){const float end=along?(std::abs(hi.x)>=std::abs(lo.x)?hi.x:lo.x):(std::abs(hi.y)>=std::abs(lo.y)?hi.y:lo.y);
   Capsule(out,World(m,{0,0,hi.z-.35f}),World(m,{along?end*.9f:0,along?0:end*.9f,hi.z-.35f}),s.armRadius);}
 }else if(m[10]>.95f&&std::max(half.x,half.y)<=.35f){
  if(half.z<.25f)return false;
  const auto radius=std::clamp(std::min(half.x,half.y)*s.scale,.05f,.35f);
  Capsule(out,World(m,{mid.x,mid.y,lo.z+std::min(radius,half.z)}),World(m,{mid.x,mid.y,hi.z-std::min(radius,half.z)}),radius);
 }else if(m[10]>.95f){
  if(half.z>1.6f||std::max(half.x,half.y)>3||half.z<.15f)return false;
  const float flat=std::sqrt(m[0]*m[0]+m[1]*m[1]);if(flat<=.5f)return false;
  const V c=World(m,mid);out.shapes[out.count++]={{c.x,c.y,c.z,std::max(half.x*s.scale,.05f)},{m[0]/flat,m[1]/flat,std::max(half.y*s.scale,.05f),std::max(half.z,.05f)}};
 }else{
  const float h[]{half.x,half.y,half.z};unsigned axis=0;for(unsigned n=1;n<3;++n)if(h[n]>h[axis])axis=n;
  const float other=std::max(h[(axis+1)%3],h[(axis+2)%3]);if(h[axis]<1.5f*other||h[axis]<.4f)return false;
  const float radius=std::clamp(other*s.scale,.05f,.5f),delta=std::max(h[axis]-radius,0.f);
  float a[]{mid.x,mid.y,mid.z},b[]{mid.x,mid.y,mid.z};a[axis]-=delta;b[axis]+=delta;
  Capsule(out,World(m,{a[0],a[1],a[2]}),World(m,{b[0],b[1],b[2]}),radius);
 }
 out.centre=World(m,mid);out.reach=Length(half)+.1f;
 // Post axes can lie outside offset model bounds. Bound the emitted shapes,
 // rather than assuming the model sphere still encloses the proxy geometry.
 for(unsigned n=0;n<out.count;++n){const auto& q=out.shapes[n];for(float f:q.a)if(!std::isfinite(f))return false;for(float f:q.b)if(!std::isfinite(f))return false;
  if(q.b[3]<0)for(V end: {V{q.a[0],q.a[1],q.a[2]},V{q.b[0],q.b[1],q.b[2]}})out.reach=std::max(out.reach,Length(Sub(end,out.centre))+q.a[3]);}
 return out.count&&Finite(out.centre)&&std::isfinite(out.reach);
}
inline float Distance(const Shape& s,V point) noexcept {
 const V a{s.a[0],s.a[1],s.a[2]},b{s.b[0],s.b[1],s.b[2]},p=Sub(point,a);
 if(s.b[3]<0){const V d=Sub(b,a);const float dd=Dot(d,d);const float t=dd>1e-6f?std::clamp(Dot(p,d)/dd,0.f,1.f):0.f;return Length(Sub(p,Mul(d,t)))-s.a[3];}
 const V q{std::abs(p.x*s.b[0]+p.y*s.b[1])-s.a[3],std::abs(p.x*s.b[1]-p.y*s.b[0])-s.b[2],std::abs(p.z)-s.b[3]};
 return Length({std::max(q.x,0.f),std::max(q.y,0.f),std::max(q.z,0.f)})+std::min(std::max({q.x,q.y,q.z}),0.f);
}
struct Plane {V normal{};float d{};};
inline unsigned Planes(const float (&view)[4][4],const float (&projection)[4][4],std::array<Plane,5>& out) noexcept {
 float m[4][4]{};for(unsigned i=0;i<4;++i)for(unsigned j=0;j<4;++j){for(unsigned k=0;k<4;++k)m[i][j]+=view[i][k]*projection[k][j];if(!std::isfinite(m[i][j]))return 0;}
 const int col[]{0,0,1,1,2};const float sign[]{1,-1,1,-1,1};
 for(unsigned n=0;n<5;++n){float p[4]{};for(unsigned i=0;i<4;++i)p[i]=sign[n]*m[i][col[n]]+(n<4?m[i][3]:0);
  const float length=Length({p[0],p[1],p[2]});if(!(length>1e-6f))return 0;
  out[n]={{p[0]/length,p[1]/length,p[2]/length},p[3]/length};}
 return 5;
}
inline bool ShadowMayShow(std::span<const Plane> planes,V light,float radius,V centre,float reach) noexcept {
 const V delta=Sub(centre,light);const float distance=Length(delta);
 if(!Finite(light)||!Finite(centre)||!std::isfinite(radius)||!std::isfinite(reach)||!(reach>=0)||!(radius>0)||!(distance>reach))return true;
 const float scale=std::max(radius/distance,1.f);const V end=Add(light,Mul(delta,scale));
 for(auto p:planes){if(!Finite(p.normal)||!std::isfinite(p.d))return true;
  if(Dot(p.normal,centre)+p.d<-reach&&Dot(p.normal,end)+p.d<-reach*scale)return false;}
 return true;
}
// Complete copied source packet and issuer lifetime witness. Hashes select a
// bucket only: equality always compares the entire identity, never just a key.
struct Source {std::array<uint32_t,32> packet{};Identity issuer{};bool operator==(const Source&)const=default;};
inline bool SameRetentionSource279(const Source& a,const Source& b) noexcept {
 if(a.issuer!=b.issuer)return false;
 // Cache assignment and RGB/intensity animation do not change an authenticated
 // emitter's geometry. This is ranking continuity only: the runtime still
 // validates the entire current source packet before uploading any shadows.
 // Unknown issuers retain the original full-packet guard. Every projection,
 // position, direction, room and remaining metadata word stays exact.
 if(!Valid(a.issuer))return a.packet==b.packet;
 for(unsigned word=0;word<a.packet.size();++word)
  if(word!=12&&word!=13&&word!=14&&word!=16&&word!=25&&a.packet[word]!=b.packet[word])return false;
 return true;
}
struct Light {V position{},direction{};float radius{},outer{};uint32_t key{},flags{},type{};bool mapped{},cached{};Source source{};
 Pose fixturePose{};uint32_t fixtureModel{};bool fixtureKnown{};};
inline bool SameFixture(const Light& l,const Prop& p) noexcept {
 if(!l.fixtureKnown||l.fixtureModel!=p.id.model)return false;
 for(unsigned i=0;i<16;++i)if(!std::isfinite(l.fixturePose[i])||std::abs(l.fixturePose[i]-p.pose[i])>.001f)return false;
 return true;
}
inline bool InLight(const Light& l,V centre,float reach) noexcept {
 const V d=Sub(centre,l.position);const float length=Length(d);if(length-reach>l.radius)return false;
 const float norm=Length(l.direction);
 if(l.type==2&&l.outer>0&&l.outer<1&&norm>.5f&&length>reach){
  const float off=std::acos(std::clamp(Dot(d,l.direction)/(norm*length),-1.f,1.f));
  if(off>std::acos(l.outer)+std::asin(std::min(reach/length,1.f))+.1f)return false;}
 return true;
}
struct Selection {std::array<unsigned,12> props{};std::array<unsigned,4> peds{};unsigned propCount{},pedCount{},shapeCount{};};
class Selector {
 struct Held {Source source{};uint32_t key{},tick{};std::array<Identity,12> identities{};std::array<Identity,4> pedIdentities{};bool live{};};std::array<Held,256> held_{};
 static constexpr unsigned HeldProbes303=16;
 static unsigned HeldStart303(uint32_t key) noexcept {
  key^=key>>16;key*=0x7feb352du;key^=key>>15;key*=0x846ca68bu;key^=key>>16;
  return key&255u;
 }
 Held* HeldFor303(uint32_t key,uint32_t now) noexcept {
  const auto start=HeldStart303(key);Held* expired=nullptr;
  for(unsigned i=0;i<HeldProbes303;++i){auto& entry=held_[(start+i)&255u];
   if(entry.live&&entry.key==key)return &entry;
   if(!expired&&(!entry.live||now-entry.tick>=500u))expired=&entry;
  }
  // Saturation may lose the new source's ranking bonus, never another live
  // source's continuity. It cannot change eligibility, budgets or authority.
  return expired;
 }
public:
 Selection Select(const Light& l,std::span<const Prop> props,std::span<const Ped> peds,V focus,std::span<const Plane> planes,uint32_t now,const Settings& s={}) noexcept {
  Selection result{};
  if(!Finite372(l.position)||!Finite372(l.radius)||l.radius<=0||!Finite372(focus))return result;
  const unsigned limit=std::clamp(s.perLight,1u,12u);std::array<std::pair<float,unsigned>,12> chosen{};unsigned count=0;
  auto* held=HeldFor303(l.key,now);const bool retaining=held&&held->live&&held->key==l.key&&SameRetentionSource279(held->source,l.source)&&now-held->tick<500u;
  // Retention changes ranking of CURRENT eligible peds only. The fixed copy
  // survives the prop-history publication below; no previous pose is replayed.
  const auto heldPeds334=retaining?held->pedIdentities:std::array<Identity,4>{};
  for(unsigned n=0;n<props.size();++n){const auto& p=props[n];
   if(!Valid(p.id)||!Finite372(p.centre)||!Finite372(p.reach)||p.reach<=0||!p.count||p.count>2)continue;
   // Exact accepted headlight geometry stays authoritative. Lamp-map fallback
   // is only for posts lacking native map participation; cached objects stay.
   if(l.mapped&&(!p.post||(l.flags&0x100u)||p.inMaps))continue;
   if(l.cached&&p.inMaps)continue;
   if(SameFixture(l,p))continue;
   // Never shadow a fixture using its own proxy, including native key aliases.
   if(l.key&&uint32_t(l.key-p.id.owner)<0x320u)continue;
   if(!InLight(l,p.centre,p.reach)||!ShadowMayShow(planes,l.position,l.radius,p.centre,p.reach))continue;
   // One enclosing primitive is enough to make this an own-emitter/overlap
   // case. Do not let a second arm outside the source admit the whole fixture.
   bool eligible=true;for(unsigned q=0;q<p.count;++q){const float gap=Distance(p.shapes[q],l.position);eligible&=Finite372(gap)&&gap>.2f;}if(!eligible)continue;
   const float gap=std::max(Length(Sub(p.centre,l.position))-p.reach,0.f);
   float score=(gap*gap+.25f)*(1.f+vehicle_box216::D2(p.centre,focus)/400.f)/std::clamp(p.reach,.3f,3.f);
   if(retaining&&std::find(held->identities.begin(),held->identities.end(),p.id)!=held->identities.end())score*=.25f;
   if(!Finite372(score)||(count==limit&&score>=chosen[count-1].first))continue;
   unsigned at=count<limit?count++:limit-1;while(at&&chosen[at-1].first>score){chosen[at]=chosen[at-1];--at;}chosen[at]={score,n};
  }
  if(held)*held={l.source,l.key,now,{},{},true};
  // The paired register bank holds twelve shapes, not twelve props. A post and
  // its arm occupy two entries. Admit the whole copied prop or leave it for a
  // later selection; an uploader must never silently truncate a chosen arm.
  for(unsigned n=0;n<count;++n){const auto index=chosen[n].second;const auto& p=props[index];
   if(p.count>limit-result.shapeCount)continue;
   if(held)held->identities[result.propCount]=p.id;result.props[result.propCount++]=index;result.shapeCount+=p.count;}
  if(l.mapped)return result;
  std::array<std::pair<float,unsigned>,4> people{};unsigned peopleCount=0;
  for(unsigned n=0;n<peds.size();++n){const auto& p=peds[n];
   const V centre{p.position.x,p.position.y,p.position.z-s.pedFootBelow+s.pedHeight*.5f};
   const float reach=s.pedHeight*.5f+s.pedRadius;
   if(!Valid(p.id)||!Finite372(p.position)||!Finite372(centre)||!Finite372(reach)||reach<=0||
      !InLight(l,centre,reach)||!ShadowMayShow(planes,l.position,l.radius,centre,reach))continue;
   const float dx=l.position.x-p.position.x,dy=l.position.y-p.position.y;
   const float above=l.position.z-(p.position.z-s.pedFootBelow);
   if(above<s.pedHeight+.3f||dx*dx+dy*dy<.25f)continue;
   float score=vehicle_box216::D2(l.position,p.position)*(1.f+vehicle_box216::D2(focus,p.position)/400.f);
   // A20% ranking bonus holds near ties at the four-ped boundary, but a
   // candidate with clearly better current contribution can still replace it.
   if(retaining&&std::find(heldPeds334.begin(),heldPeds334.end(),p.id)!=heldPeds334.end())score*=.8f;
   if(!Finite372(score)||(peopleCount==4&&score>=people[3].first))continue;
   unsigned at=peopleCount<4?peopleCount++:3;while(at&&people[at-1].first>score){people[at]=people[at-1];--at;}people[at]={score,n};}
  for(unsigned n=0;n<peopleCount;++n){const auto index=people[n].second;
   if(held)held->pedIdentities[result.pedCount]=peds[index].id;
   result.peds[result.pedCount++]=index;
  }
  return result;
 }
};
}
