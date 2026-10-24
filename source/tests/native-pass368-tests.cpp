#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <atomic>
#include <cassert>
#include <cstdint>
#include "NativeProjectionRegistry66.hpp"
#include "core/ShadowFloatingPointState.hpp"
namespace ModelEffectObserver {
struct LastErrorScope {DWORD saved=GetLastError();~LastErrorScope(){SetLastError(saved);}};
}
namespace NativeProjection66 {
#include "native-pass368-extracted.inc"
}
namespace {
unsigned calls{},observations{};
native_projection66::ConstructorContext expected{};
void Observe(const native_projection66::ConstructorContext& context) noexcept {
 ++observations;assert(calls==1);
 assert(context.caller==expected.caller&&context.destination==expected.destination&&context.key==expected.key);
 assert(GetLastError()==36822); // Original's post-call state, not caller's old value.
 SetLastError(36899);_mm_setcsr(0x5f80);
}
}
int main(){
 expected.caller=0x6bd194;expected.destination=0x400000;expected.key=642854336;
 const auto before=_mm_getcsr();
 const auto original=[]() noexcept {++calls;SetLastError(36822);_mm_setcsr(0x3f80);return uint32_t(0xfedc3680);};
 NativeProjection66::nativeObserved368=nullptr;SetLastError(36811);_mm_setcsr(0x1f80);
 assert(NativeProjection66::PassNative368(expected,original)==0xfedc3680);
 assert(calls==1&&observations==0&&GetLastError()==36822&&_mm_getcsr()==0x3f80);
 calls=0;NativeProjection66::nativeObserved368=Observe;SetLastError(36811);_mm_setcsr(0x1f80);
 assert(NativeProjection66::PassNative368(expected,original)==0xfedc3680);
 assert(calls==1&&observations==1&&GetLastError()==36822&&_mm_getcsr()==0x3f80);
 // A callback replacement during the original cannot change which observer
 // belongs to this call, and never repeats the original constructor.
 calls=0;observations=0;
 const auto changing=[]() noexcept {NativeProjection66::nativeObserved368=nullptr;++calls;SetLastError(36822);_mm_setcsr(0x3f80);return uint32_t(0xfedc3680);};
 assert(NativeProjection66::PassNative368(expected,changing)==0xfedc3680);
 assert(calls==1&&observations==1&&GetLastError()==36822&&_mm_getcsr()==0x3f80);
 NativeProjection66::nativeObserved368=nullptr;_mm_setcsr(before);
}
