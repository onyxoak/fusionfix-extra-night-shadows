#include "ModelLightSubmission20.hpp"
#include <algorithm>
#include <array>
#include <atomic>
#include <cassert>
#include <cstring>
#include <span>
#include <stdexcept>
#include <string_view>
#include <vector>
struct SafetyHookContext {uint32_t esp{},ebp{},esi{},edi{};std::array<uint8_t,16>xmm0{};};
struct SafetyHookMid {std::array<uint8_t,5>bytes{};auto original_bytes()const{return std::span(bytes);}};
namespace standalone {template<class F>void Prepare(SafetyHookMid&,uintptr_t,F){assert(false);}}
namespace fusionfix::shadows {struct FloatingPointState{~FloatingPointState(){}};}
namespace ModernBackend402 {constexpr uint32_t effect403=0x153590;}
uintptr_t game=0x400000,ff=0x10000000;bool modernBackend402=true;
void Require(bool value,const char* why){if(!value)throw std::runtime_error(why);}
void Event(unsigned,const char*,std::string_view){}
std::vector<uint8_t> ReadMemory(uintptr_t,size_t){assert(false);return {};}
namespace ModelEffectObserver {
using namespace model_effect_observer;
struct LastErrorScope{~LastErrorScope(){}};std::atomic<bool>enabled{true};
struct Local {model_light_submission20::State state;}local;
std::array<uint32_t,128>storage{};
uint32_t Frame(){return 7;}
bool Copy(uintptr_t at,void* out,size_t size){const auto begin=uintptr_t(storage.data());if(at<begin||at+size>begin+sizeof(storage))return false;std::memcpy(out,reinterpret_cast<void*>(at),size);return true;}
#include "ModernModelBridge404Runtime.inc"
}
int main(){
 static_assert(sizeof(void*)==4);using namespace ModelEffectObserver;using namespace model_effect_observer;
 for(unsigned mutation=0;mutation<20;++mutation){
  local.state={};storage.fill(0);auto* outer=storage.data()+64;auto* inner=storage.data()+16;
  std::array<uint32_t,13>arguments{0x2222,0x3333,0x3f800000,0x3f800000,0x3f800000,2,0x123450+6,0,0,0,0,1,1};
  std::copy(arguments.begin(),arguments.end(),outer);std::copy(arguments.begin(),arguments.end(),inner);outer[-1]=uint32_t(game)+DispatchReturn;
  Invocation invocation{};invocation.frame=7;invocation.nonce=mutation+1;invocation.preStack=uint32_t(uintptr_t(outer));invocation.owner=0x123450;invocation.effect=arguments[0];invocation.matrix=arguments[1];invocation.ordinal=6;invocation.proposedKey=arguments[6];invocation.sampled=true;
  assert(local.state.Enter(invocation)&&!local.state.Current()->invalid);
  SafetyHookContext regs{};regs.esp=uint32_t(uintptr_t(inner))+8;regs.ebp=uint32_t(uintptr_t(outer))-8;regs.esi=0x9999;regs.edi=arguments[0];std::memcpy(regs.xmm0.data(),&arguments[2],4);
  inner[0]=inner[1]=inner[2]=0xcccccccc;ModernBridge404::Before(regs);
  std::copy(arguments.begin(),arguments.end(),inner);
  ResolveEvidence evidence{7,uint32_t(uintptr_t(inner)),uint32_t(ff+ModernBackend402::effect403+0x18e-game),arguments[0],arguments[1],regs.esi,arguments[0],0x4444,arguments[6]};
  if(mutation>=1&&mutation<=13)inner[mutation-1]^=1;
  if(mutation==14)++evidence.preStack;
  if(mutation==15)++evidence.returnRva;
  if(mutation==16)++evidence.savedOwner;
  if(mutation==17)++local.state.Current()->nonce;
  if(mutation==18)++local.state.Current()->frame;
  if(mutation==19)outer[3]^=1;
  const bool accepted=ModernBridge404::Normalize(evidence);
  assert(accepted==(mutation==0));
  if(!accepted)continue;
  assert(local.state.Resolve(evidence));
  PointEvidence point{7,uint32_t(uintptr_t(inner)),uint32_t(ff+ModernBackend402::effect403+0x18e-game),arguments[0],0x4444,WrapperPoint,0,0,0};
  // The real native classifier clears its own source argument for unshadowed
  // packets. Reject a changed source that is not exactly the emitted key.
  inner[6]=arguments[6];assert(!ModernBridge404::Normalize(point));
  inner[6]=1;assert(!ModernBridge404::Normalize(point));
  inner[6]=0;point.key=1;assert(!ModernBridge404::Normalize(point));point.key=0;
  assert(ModernBridge404::Normalize(point)&&local.state.Submission(point));
  Invocation finished{};assert(local.state.Leave(invocation.preStack,7,finished)==LeaveResult::Valid);
  assert(local.state.Enter(invocation));
  std::copy(arguments.begin(),arguments.end(),inner);ModernBridge404::Before(regs);
  evidence={7,uint32_t(uintptr_t(inner)),uint32_t(ff+ModernBackend402::effect403+0x18e-game),arguments[0],arguments[1],regs.esi,arguments[0],0x4444,arguments[6]};
  assert(ModernBridge404::Normalize(evidence)&&local.state.Resolve(evidence));
  point.preStack=uint32_t(uintptr_t(inner));point.returnRva=uint32_t(ff+ModernBackend402::effect403+0x18e-game);point.flags=4;point.key=arguments[6];
  inner[6]=0;assert(!ModernBridge404::Normalize(point));inner[6]=arguments[6];
  assert(ModernBridge404::Normalize(point)&&local.state.Submission(point));
  assert(local.state.Leave(invocation.preStack,7,finished)==LeaveResult::Valid);
 }
}
