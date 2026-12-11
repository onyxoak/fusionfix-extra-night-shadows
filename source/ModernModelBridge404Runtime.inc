// Included in ModelEffectObserver after Pre. FusionFix's authenticated wrapper
// forwards thirteen words unchanged, but its own frame and saved ESI differ
// from the original native caller. Keep all owner/descriptor lifetime checks.
namespace ModernBridge404 {
struct Certificate {uint32_t frame{},nonce{},outer{},inner{},savedOwner{};std::array<uint32_t,13> arguments{};bool valid{};};
thread_local std::array<Certificate,MaxDepth> certificates;
SafetyHookMid hook;
std::atomic<uint32_t> bound{},rejected{};
std::atomic<uint32_t> context404{},arguments404{},resolve404{},point404{};
void Before(SafetyHookContext& regs) noexcept {
 const LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 if(!enabled.load(std::memory_order_acquire))return;
 const auto* current=local.state.Current();const auto depth=local.state.Depth();
 if(!current||!current->sampled||current->invalid||!depth||depth>MaxDepth)return;
 auto& certificate=certificates[depth-1];certificate={};
 std::array<uint32_t,13> outer{},inner{};uint32_t caller{};
 if(current->frame!=Frame()||regs.esp<8||regs.ebp>UINT32_MAX-8||regs.ebp+8!=current->preStack||
    !Copy(regs.ebp+4,&caller,4)||caller!=game+DispatchReturn||
    !Copy(current->preStack,outer.data(),sizeof(outer))||!Copy(regs.esp-8,inner.data(),sizeof(inner))){++rejected;return;}
 // The guarded MOVSS [ESP],XMM0 and two final PUSHes have not executed yet.
 // Predict only those three words from the actual register/argument values.
 inner[0]=regs.edi;inner[1]=outer[1];std::memcpy(&inner[2],&regs.xmm0,4);
 if(inner!=outer||outer[0]!=current->effect||outer[1]!=current->matrix||outer[6]!=current->proposedKey||regs.esp-8>=current->preStack){++rejected;return;}
 certificate={current->frame,current->nonce,current->preStack,regs.esp-8,regs.esi,outer,true};++bound;
}
const Certificate* Current(uint32_t inner,uint32_t returnRva,bool submission=false,uint32_t nativeSource=0) noexcept {
 const auto* current=local.state.Current();const auto depth=local.state.Depth();
 if(!current||!depth||depth>MaxDepth)return nullptr;
 const auto& value=certificates[depth-1];std::array<uint32_t,13> outer{},fresh{};
 const auto mismatch=(!value.valid?1u:0u)|(value.frame!=Frame()?2u:0u)|(value.frame!=current->frame?4u:0u)|
  (value.nonce!=current->nonce?8u:0u)|(value.outer!=current->preStack?16u:0u)|(value.inner!=inner?32u:0u)|
  (returnRva!=uint32_t(ff+ModernBackend402::effect403+0x18e-game)?64u:0u);
 if(mismatch){context404.fetch_or(mismatch,std::memory_order_relaxed);return nullptr;}
 if(!Copy(value.outer,outer.data(),sizeof(outer))||!Copy(value.inner,fresh.data(),sizeof(fresh))){arguments404.fetch_or(1u<<31,std::memory_order_relaxed);return nullptr;}
 auto expected=value.arguments;
 // Authenticated CE81E615..81E628 tests the final shadow flags and stores
 // either the original source or zero into its own source argument. The outer
 // wrapper arguments remain immutable. Submission supplies the actual packet
 // key after independently checking this exact native classification below.
 if(submission)expected[6]=nativeSource;
 if(outer!=value.arguments||fresh!=expected){
  uint32_t changed{};for(unsigned i=0;i<13;++i)changed|=(outer[i]!=value.arguments[i]?1u<<i:0u)|(fresh[i]!=expected[i]?1u<<(i+13):0u);
  arguments404.fetch_or(changed,std::memory_order_relaxed);return nullptr;
 }
 return &value;
}
bool Normalize(ResolveEvidence& evidence) noexcept {
 const auto* value=Current(evidence.preStack,evidence.returnRva);
 const auto* current=local.state.Current();
 if(!value||!current||evidence.savedOwner!=value->savedOwner){++resolve404;return false;}
 evidence.preStack=value->outer;evidence.returnRva=DispatchReturn;evidence.savedOwner=current->owner;return true;
}
bool Normalize(PointEvidence& evidence) noexcept {
 const auto* current=local.state.Current();
 if(!current||evidence.key!=((evidence.flags&6u)?current->proposedKey:0u)){++point404;return false;}
 const auto* value=Current(evidence.preStack,evidence.returnRva,true,evidence.key);if(!value){++point404;return false;}
 evidence.preStack=value->outer;evidence.returnRva=DispatchReturn;return true;
}
void Connect() noexcept {
 model_light_submission20::NormalizeResolveBridge404=static_cast<bool(*)(ResolveEvidence&)noexcept>(Normalize);
 model_light_submission20::NormalizePointBridge404=static_cast<bool(*)(PointEvidence&)noexcept>(Normalize);
}
void Prepare(){
 Require(modernBackend402&&ModernBackend402::effect403,"modern404_model_bridge_backend_missing");
 const auto site=ff+ModernBackend402::effect403+0x17f;
 constexpr uint8_t instruction[]{0xf3,0x0f,0x11,0x04,0x24,0xff,0x75,0x0c,0x57,0xff,0x15};
 const auto bytes=ReadMemory(site,sizeof(instruction));
 Require(!std::memcmp(bytes.data(),instruction,sizeof(instruction)),"modern404_model_bridge_call_contract_changed");
 standalone::Prepare(hook,site,Before);Require(hook.original_bytes().size()==5,"modern404_model_bridge_stolen_call");
 Event(1,"MODEL_BRIDGE404_PREPARED","forwarded_words=13 exact_argument_comparison=1 original_call_not_relocated=1 owner_descriptor_lifetime_checks_preserved=1");
}
}
