#include "core/NativeCachedIndoor368.hpp"
#include <cstdio>
#include <cstdlib>
using namespace native_cached368;
static unsigned checks;
#define CHECK(value) do {++checks;if(!(value)){std::fprintf(stderr,"line %d: %s\n",__LINE__,#value);std::abort();}}while(false)
// Golden refactoring oracle: frozen368 header bbb805a9, unchanged predicate.
// This establishes diagnostics-only equivalence, not native machine ABI proof.
static bool Frozen368(const Pending& p,const model_effect_observer::Invocation& current,
 const native_projection66::ConstructorContext& c,uint32_t game,uint32_t frame,uint32_t thread){
 const auto abi=model_light_submission20::Layout(p.site);
 if(!p.armed||p.consumed||!abi||!p.invocation.nonce||!SameInvocation(p.invocation,current)||
    p.invocation.frame!=frame||p.thread!=thread||!thread||
    p.invocation.owner>UINT32_MAX-p.invocation.ordinal||
    p.invocation.owner+p.invocation.ordinal!=p.invocation.proposedKey)return false;
 const auto slot=model_native_association77::ReturnSlot(p.arguments,abi.words==16);
 return slot&&slot<=UINTPTR_MAX-0xa8&&uint64_t(game)+0x6bd194<=UINT32_MAX&&
  c.caller==uintptr_t(game)+0x6bd194&&c.returnSlot==slot&&c.destination==slot+0xa8&&
  c.position==p.words[5]&&c.color==p.words[6]&&c.type==abi.type&&c.type==p.words[1]&&
  (p.words[2]&6u)==6u&&model_native_association77::SameFlags(p.words[2],c.flags,abi.words==16)&&
  c.key&&c.key!=UINT32_MAX&&c.key==p.words[abi.words-1]&&c.key==p.invocation.proposedKey&&
  c.interior==p.words[abi.words-3]&&c.interior&&int32_t(c.interior)>0&&
  c.room==p.words[abi.words-2]&&int32_t(c.room)>0&&int32_t(c.room)<=127;
}
static Pending Make(uint32_t site){
 Pending p{};p.armed=true;p.site=site;p.thread=77;p.arguments=0x800540;
 p.invocation={10,93,0x800600,0x25000000,0x220000,0x220100,0x220200,9,0x210000,0x25000009,true,true,true,false};
 const auto abi=model_light_submission20::Layout(site);p.words[1]=abi.type;p.words[2]=0xf;
 p.words[5]=0x800700;p.words[6]=0x800720;p.words[abi.words-3]=12550;
 p.words[abi.words-2]=4;p.words[abi.words-1]=p.invocation.proposedKey;return p;
}
static native_projection66::ConstructorContext Constructor(const Pending& p){
 const auto abi=model_light_submission20::Layout(p.site);native_projection66::ConstructorContext c{};
 c.caller=0x400000+0x6bd194;c.returnSlot=model_native_association77::ReturnSlot(p.arguments,abi.words==16);
 c.destination=c.returnSlot+0xa8;c.position=p.words[5];c.color=p.words[6];c.type=abi.type;
 c.flags=(p.words[2]&(abi.words==16?~8u:UINT32_MAX))|0x60;
 c.key=p.words[abi.words-1];c.interior=12550;c.room=4;return c;
}
static void OneAbi(uint32_t site){
 const auto p=Make(site);const auto c=Constructor(p);CHECK(BindingMatches(p,p.invocation,c,0x400000,10,77));
 auto refusal=[&](Pending pending,native_projection66::ConstructorContext context){
  CHECK(!BindingMatches(pending,p.invocation,context,0x400000,10,77));};
 auto q=p;q.armed=false;refusal(q,c);q=p;q.consumed=true;refusal(q,c);
 q=p;q.invocation.nonce++;refusal(q,c);q=p;q.invocation.preStack-=0x100;refusal(q,c);
 q=p;q.invocation.ordinal++;refusal(q,c);q=p;q.invocation.owner+=0x100;refusal(q,c);
 q=p;q.invocation.descriptor++;refusal(q,c);q=p;q.invocation.matrix++;refusal(q,c);
 q=p;q.invocation.invalid=true;refusal(q,c);q=p;q.invocation.sampled=false;refusal(q,c);
 q=p;q.invocation.resolved=false;refusal(q,c);q=p;q.invocation.submitted=false;refusal(q,c);
 q=p;q.invocation.nonce=0;refusal(q,c);q=p;q.thread++;refusal(q,c);
 q=p;q.arguments-=16;refusal(q,c);q=p;q.site=0;refusal(q,c);
 q=p;q.words[2]&=~4u;refusal(q,c);q=p;q.words[5]+=4;refusal(q,c);q=p;q.words[6]+=4;refusal(q,c);
 auto changed=c;changed.caller=0x400000+0x6bd23b;refusal(p,changed);
 changed=c;changed.returnSlot-=16;refusal(p,changed);changed=c;changed.destination+=4;refusal(p,changed);
 changed=c;changed.position+=4;refusal(p,changed);changed=c;changed.color+=4;refusal(p,changed);
 changed=c;changed.key++;refusal(p,changed);changed=c;changed.key=0;refusal(p,changed);
 changed=c;changed.interior++;refusal(p,changed);changed=c;changed.room=0;refusal(p,changed);
 changed=c;changed.room=128;refusal(p,changed);changed=c;changed.type^=2;refusal(p,changed);
 changed=c;changed.flags^=4;refusal(p,changed);changed=c;changed.flags^=0x100;refusal(p,changed);
 changed=c;changed.flags^=0x60;CHECK(BindingMatches(p,p.invocation,changed,0x400000,10,77));
 CHECK(!BindingMatches(p,p.invocation,c,0x400000,11,77));
 CHECK(!BindingMatches(p,p.invocation,c,0x400000,10,78));
 CHECK(!BindingMatches(p,p.invocation,c,0xffffff00,10,77));
 // A completed pending association cannot be consumed again, and an inner
 // same-frame invocation cannot complete an outer constructor.
 q=p;q.consumed=true;CHECK(!BindingMatches(q,p.invocation,c,0x400000,10,77));
 auto inner=p.invocation;inner.nonce++;inner.preStack-=0x80;
 CHECK(!BindingMatches(p,inner,c,0x400000,10,77));
 const auto abi=model_light_submission20::Layout(site);
 for(uint32_t room:{0u,128u,0xffffffffu}){q=p;q.words[abi.words-2]=room;changed=c;changed.room=room;
  CHECK(!BindingMatches(q,q.invocation,changed,0x400000,10,77));}
 // Native wrapper alone clears bit8. Direct ABI must retain it exactly;
 // classification bits 0x60 are the only other binding delta.
 changed=c;changed.flags^=8;refusal(p,changed);
 using R=BindingReason369;
 CHECK(Binding369(p,p.invocation,c,0x400000,10,77)==R::Accepted);
 const auto reason=[&](Pending value,native_projection66::ConstructorContext context,R expected){
  CHECK(Binding369(value,p.invocation,context,0x400000,10,77)==expected);
  CHECK(BindingMatches(value,p.invocation,context,0x400000,10,77)==Frozen368(value,p.invocation,context,0x400000,10,77));};
 q=p;q.armed=false;reason(q,c,R::Pending);q=p;q.site=0;reason(q,c,R::Site);
 q=p;q.invocation.nonce++;reason(q,c,R::Invocation);q=p;q.thread++;reason(q,c,R::Thread);
 CHECK(Binding369(p,p.invocation,c,0x400000,11,77)==R::Frame);
 changed=c;changed.caller++;reason(p,changed,R::Caller);
 changed=c;changed.returnSlot++;reason(p,changed,R::ReturnSlot);
 changed=c;changed.destination++;reason(p,changed,R::Destination);
 changed=c;changed.position++;reason(p,changed,R::Position);
 changed=c;changed.color++;reason(p,changed,R::Color);
 changed=c;changed.type^=2;reason(p,changed,R::Type);
 changed=c;changed.flags^=4;reason(p,changed,R::Flags);
 changed=c;changed.key++;reason(p,changed,R::Key);
 changed=c;changed.interior++;reason(p,changed,R::Interior);
 changed=c;changed.room++;reason(p,changed,R::Room);
 // Every context bit and Point argument bit must keep exactly368's bool
 // semantics. All these fields are unsigned, so arbitrary bit patterns are
 // valid C++ values; no bool representation is forged.
 for(size_t byte=0;byte<sizeof(c);++byte)for(unsigned bit=0;bit<8;++bit){
  changed=c;reinterpret_cast<unsigned char*>(&changed)[byte]^=static_cast<unsigned char>(1u<<bit);
  CHECK(BindingMatches(p,p.invocation,changed,0x400000,10,77)==Frozen368(p,p.invocation,changed,0x400000,10,77));}
 for(unsigned word=0;word<p.words.size();++word)for(unsigned bit=0;bit<32;++bit){q=p;q.words[word]^=1u<<bit;
  CHECK(BindingMatches(q,p.invocation,c,0x400000,10,77)==Frozen368(q,p.invocation,c,0x400000,10,77));}
 // Native machine backwrite fixture, independently derived from6BCFB3:
 // MOV [EBP+10],EAX writes direct caller word2. A wrapper's18-word inner
 // store frame is distinct from the original16 words recorded at Point.
 auto machineOutgoing=p.words;
 if(abi.words==18)machineOutgoing[2]=c.flags;
 CHECK(CompletedStack369(p,machineOutgoing,c));
 if(abi.words==18)CHECK(machineOutgoing[2]!=p.words[2]);
 else CHECK(machineOutgoing==p.words);
 for(unsigned word=0;word<machineOutgoing.size();++word)for(unsigned bit=0;bit<32;++bit){
  auto mutated=machineOutgoing;mutated[word]^=1u<<bit;CHECK(!CompletedStack369(p,mutated,c));}
 // Classification60 can vary coherently; no other native flag bit is permitted
 // to change, including activation, dynamic/static, volume8 and vehicle bits.
 for(unsigned bit=0;bit<32;++bit){changed=c;changed.flags^=1u<<bit;auto mutated=p.words;
  if(abi.words==18)mutated[2]=changed.flags;
  const bool allowed=(bit==5||bit==6);
  CHECK(CompletedStack369(p,mutated,changed)==allowed);
 }
 if(abi.words==16){auto wrong=p.words;wrong[2]=c.flags;CHECK(!CompletedStack369(p,wrong,c));}
 else CHECK(!CompletedStack369(p,p.words,c));
}
int main(){
 OneAbi(model_effect_observer::WrapperPoint);OneAbi(model_effect_observer::DirectPoint);
 OneAbi(model_light_submission20::WrapperSpot);OneAbi(model_light_submission20::DirectSpot);
 std::printf("native-cached-binding368: %u checks passed\n",checks);
}
