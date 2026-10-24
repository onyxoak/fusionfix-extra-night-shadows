// Review-only atlas388 candidate; no geometry/map/depth/illumination changes.
// Existing375 callbacks would forward Lookup/Gate/AfterDraw; only Selector is new.
#include "HeadlightAtlas388.hpp"
#include "HeadlightAtlasBody388.hpp"
#include <atomic>
#include <utility>
namespace HeadlightAtlas388 {
namespace contract=headlight_atlas388;
using U=std::uint32_t;
struct Config {
 U game{};contract::Read read{};U(*frame)()noexcept{};
 bool(*issued)(U)noexcept{};bool(*verifyPackage)(const char*)noexcept{};
 bool(*sharedHooksReady)()noexcept{};
};
Config config{};std::atomic<bool>active{false};bool requested{},prepared{},configured{};
SafetyHookMid selector;std::array<SafetyHookMid*,1>Hooks{&selector};
thread_local contract::Context context{};
thread_local std::uint64_t nonce{};
std::atomic<U>offered{},routed{},refused{},packageRefused{};
void Clear()noexcept{context.pending=false;context.gate=false;if(nonce!=UINT64_MAX)++nonce;}
bool Snapshot(U source,U slot,contract::Map&out)noexcept{
 contract::Map m{};m.source=source;m.slot=slot;auto read=config.read;
 if(!read||!config.frame||slot<1||slot>7||!contract::Address(source,sizeof(m.packet)))return false;
 // The native frame counter may advance while the same map remains current.
 if(!read(config.game+0xD74794,&m.bank,4)||m.bank>1||!read(source,m.packet.data(),sizeof(m.packet))||
    !contract::Candidate(m.packet)||!config.issued(m.packet[24]))return false;
 const std::uint64_t at=std::uint64_t(config.game)+0xD9FA00+std::uint64_t(m.bank)*0x880+std::uint64_t(slot)*0x110;
 if(at>UINT32_MAX||!read(U(at),m.row.data(),m.row.size())||!read(config.game+0xD9F980+slot*16,m.uv.data(),16)||
    !read(config.game+0xD9D02C,&m.inset,4)||!contract::ValidMap(m))return false;
 contract::Packet after{};U bank{},inset{};std::array<std::uint8_t,0x110>row{};std::array<U,4>uv{};
 if(!read(source,after.data(),sizeof(after))||after!=m.packet||
    !read(U(at),row.data(),row.size())||row!=m.row||
    !read(config.game+0xD9F980+slot*16,uv.data(),16)||uv!=m.uv||
    !read(config.game+0xD9D02C,&inset,4)||inset!=m.inset||
    !read(config.game+0xD74794,&bank,4)||bank!=m.bank)return false;
 out=m;return true;
}
void Lookup(SafetyHookContext&r)noexcept{
 Clear();if(nonce==UINT64_MAX||!active.load(std::memory_order_acquire)||r.eax<1||r.eax>7)return;
 if(r.edi<0x10028||r.edi>UINT32_MAX-0x3C||r.esp<0x10000||r.esp>UINT32_MAX-0x58)return;
 // Exact native525DB0 caller already read this packet's cast key. Sealed
 // CopyLocal is an integer, SEH-contained4B read; unlike Config.read it has
 // no arbitrary callback/query on success. Failed reads preserve PAGE_GUARD.
 const ModelEffectObserver::LastErrorScope error;U key{};
 if(!Liberty20::CopyLocal(std::uintptr_t(r.edi)+0x38,&key,4)||!config.issued(key))return;
 const fusionfix::shadows::FloatingPointState fp;
 contract::Context c{};
 c.source=r.edi-0x28;c.anchor=r.esp+12;c.slot=r.eax;
 if(!Snapshot(c.source,c.slot,c.map))return;c.pending=true;c.nonce=nonce;context=c;
}
void Gate(SafetyHookContext&r)noexcept{
 if(!context.pending)return;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 const auto captured=context;U source{};std::array<std::uint8_t,2>decisions{};contract::Map now{};
 if(r.esp>UINT32_MAX-0x40||!config.read(r.esp+0x1C,&source,4)||!contract::SameInvocation(captured,r.esp,source)||
    !config.read(r.esp+0xD,decisions.data(),2)||decisions[0]!=1||decisions[1]!=1||
    !Snapshot(captured.source,captured.slot,now)||now!=captured.map||nonce!=captured.nonce){Clear();return;}
 context.gate=true;
}
void AfterDraw()noexcept{Clear();}
void Select(SafetyHookContext&r)noexcept{
 const auto captured=context;const auto priorNonce=nonce;Clear();const auto consumedNonce=nonce;
 if(!active.load(std::memory_order_acquire)||!captured.pending||!captured.gate||captured.nonce!=priorNonce)return;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;++offered;
 U caller{},kind{},mode{},source{},originalHandle{};contract::Map now{},after{};contract::Program program{},again{};
 if(r.esp>UINT32_MAX-0x80||r.edi!=2||!config.sharedHooksReady()||captured.anchor!=r.esp+24||
    !config.read(r.esp+4,&caller,4)||!config.read(r.esp+8,&kind,4)||!config.read(r.esp+12,&mode,4)||kind!=20||
    !((caller==config.game+0x6C15B7&&mode==1)||(caller==config.game+0x6C15CB&&mode==0))||
    !config.read(r.esp+0x34,&source,4)||!contract::SameInvocation(captured,r.esp+24,source)||
    !Snapshot(captured.source,captured.slot,now)||now!=captured.map||
    !config.read(config.game+0x114E1B8,&originalHandle,4)||originalHandle!=10||
    !contract::ReadProgram(config.read,config.game,program)||
    !contract::ReadProgram(config.read,config.game,again)||again!=program){++refused;return;}
 // Actual36770: __thiscall(definition,name,bool), RET8, no global handle write.
 using FindTechnique=U(__thiscall*)(void*,const char*,bool);
 const auto find=reinterpret_cast<FindTechnique>(std::uintptr_t(config.game+0x36770));
 const U handle=find(reinterpret_cast<void*>(std::uintptr_t(program.definition)),contract::NewName,false);
 if(handle!=20||!contract::ReadProgram(config.read,config.game,again)||again!=program||
    !Snapshot(captured.source,captured.slot,after)||after!=now||!config.sharedHooksReady()||nonce!=consumedNonce){++refused;return;}
 r.esi=handle;r.eip=config.game+0x6D3621;++routed;
}
bool Configure(const Config&c)noexcept{
 // Startup-only immutable callbacks; no reconfiguration race after Disable.
 if(configured||active.load(std::memory_order_acquire)||!c.game||std::uint64_t(c.game)+0x1500000>UINT32_MAX||!c.read||!c.frame||
    !c.issued||!c.verifyPackage||!c.sharedHooksReady)return false;config=c;prepared=false;configured=true;return true;
}
bool PrepareHooks()noexcept{
 if(!config.read||!config.verifyPackage||!config.sharedHooksReady)return false;
 const ModelEffectObserver::LastErrorScope error;const fusionfix::shadows::FloatingPointState fp;
 if(!config.verifyPackage(contract::PairedSha)||!config.sharedHooksReady()||!headlight_atlas_body388::Bind(config.read,config.game)){++packageRefused;return false;}
 auto made=safetyhook::create_mid(reinterpret_cast<void*>(std::uintptr_t(config.game+0x6D361B)),Select,safetyhook::MidHook::Flags::StartDisabled);
 if(!made||made.original_bytes().size()!=6)return false;selector=std::move(made);prepared=true;return true;
}
bool EnableHooks()noexcept{if(!prepared||!config.sharedHooksReady()||!selector.enable())return false;active.store(true,std::memory_order_release);return true;}
void DisableHooks()noexcept{active.store(false,std::memory_order_release);Clear();if(selector)(void)selector.disable();prepared=false;}
} // namespace HeadlightAtlas388
