// Prepared callbacks for the modern native-manager adapter. They are not
// installed by the legacy hook plan. Full manager/layout validation must
// succeed before a future modern plan may select these functions.
namespace ModernSubmission394 {
void (__cdecl* nativeOriginal403)(SUBMIT_ARGS)=nullptr;
void __cdecl Player(SUBMIT_ARGS) {
 modern_submit394::Upstream(modern_submit394::Role::Player,[&]{playerSubmit.ccall<void>(SUBMIT_PASS);});
}
void __cdecl NPC(SUBMIT_ARGS) {
 modern_submit394::Upstream(modern_submit394::Role::Traffic,[&]{npcSubmit.ccall<void>(SUBMIT_PASS);});
}
void __cdecl Store(SUBMIT_ARGS) {
 const std::array<int,16> packet{a1,a2,int(flags),a4,a5,a6,a7,a8,a9,a10,a11,a12,a13,a14,a15,key};
 modern_submit394::Dispatch(packet,addonActive.load(std::memory_order_acquire),
  [](const std::array<int,16>& words){return Liberty20::SplitAfterUpstream394(words);},
  [&](const std::array<int,16>&){if(nativeOriginal403)nativeOriginal403(SUBMIT_PASS);else nativeSubmit.ccall<void>(SUBMIT_PASS);});
}
}
