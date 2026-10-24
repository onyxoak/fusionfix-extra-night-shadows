#define NOMINMAX
#include "core/ShadowFloatingPointState.hpp"
#include "FreshPageReadable.hpp"
#include "NativeProjectionRead66.hpp"
#include <cassert>
#include <cstring>
#include <cstdio>
using fusionfix::shadows::FloatingPointState;
namespace {
constexpr unsigned short CallbackControl=0x077e; // invalid unmasked, no pending exception
bool callbackFails=false;
unsigned callbackCalls=0;
void CallbackBody() noexcept {
 unsigned short control{};__asm fnstcw control
 assert(control==CallbackControl&&_mm_getcsr()==0x5f80&&GetLastError()==0x278);
 ++callbackCalls;
 // Nested transparent guards must preserve the caller's policy too.
 {native_projection66::PacketPreserve203 nested;_mm_setcsr(0x3f80);__asm fninit}
 __asm fnstcw control
 assert(control==CallbackControl&&_mm_getcsr()==0x5f80);
 __asm {fninit
        fldpi}
 _mm_setcsr(0x3f80);SetLastError(0xbad);
}
BOOL WINAPI Query278(HANDLE,PVOID data,DWORD bytes) {
 auto* info=static_cast<PSAPI_WORKING_SET_EX_INFORMATION*>(data);
 for(unsigned i=0;i<bytes/sizeof(*info);++i){info[i].VirtualAttributes.Flags=0;info[i].VirtualAttributes.Valid=1;info[i].VirtualAttributes.Win32Protection=PAGE_READWRITE;}
 CallbackBody();return !callbackFails;
}
bool Fallback278(uintptr_t,size_t) noexcept {CallbackBody();return true;}
DWORD Page278() noexcept {return 4096;}
SIZE_T WINAPI Region278(LPCVOID address,PMEMORY_BASIC_INFORMATION info,SIZE_T) {
 // A failed QWS is followed by region fallback within the same guard. Restore
 // the original policy here to exercise a second adversarial callback.
 __asm {fninit
        fldcw CallbackControl}
 _mm_setcsr(0x5f80);SetLastError(0x278);CallbackBody();
 info->BaseAddress=const_cast<void*>(address);info->RegionSize=4096;
 info->State=MEM_COMMIT;info->Protect=PAGE_READWRITE;return sizeof(*info);
}
void ActualCallbacks() {
 for(unsigned mode=0;mode<4;++mode){
  alignas(16) unsigned char before[512]{},after[512]{};double value=3.25;
  __asm {fninit
         fldcw CallbackControl
         fld1
         fld value}
  _mm_setcsr(0x5f80);SetLastError(0x278);_fxsave(before);
  callbackFails=mode==3;callbackCalls=0;
  if(mode<2){
   traffic_signal::fresh_page::Configure(mode==1);
   assert(traffic_signal::fresh_page::Readable(0x10080,120,Fallback278,Query278));
  }else assert(native_projection66::PacketPreflight203(0x10080,Query278,Region278,Page278).allowed);
  _fxsave(after);
  assert(GetLastError()==0x278&&callbackCalls==(mode==3?2u:1u));
  assert(!std::memcmp(before,after,28));
  assert(!std::memcmp(before+32,after+32,10));
  assert(!std::memcmp(before+48,after+48,10));
 }
 traffic_signal::fresh_page::Configure(false);
}
template<class Guard> void PendingException() {
 // Seed a pending invalid exception without executing a waiting arithmetic
 // instruction. Neither entry nor restoration may deliver it prematurely.
 unsigned short incoming[14]{},observed[14]{};
 __asm {fninit
        fnstenv incoming}
 incoming[0]&=~1u;incoming[2]=0x8081;
 __asm fldenv incoming
 {Guard guard;}
 __asm {fnstenv observed
        fninit}
 assert(!std::memcmp(incoming,observed,sizeof(incoming)));
}
}
__declspec(noinline) void Perturb() {
 FloatingPointState guard;
 _mm_setcsr(0x3f80);
 __asm { fldpi }
 {FloatingPointState nested;__asm { fldl2e }}
 __asm { fstp st(0) }
}
int main(){
 alignas(16) unsigned char original[512]{},before[512]{},after[512]{};
 _fxsave(original);
 // Both x87 error pointers must survive even with ES clear on AMD. Exercise
 // distinct memory/data pointers, non-default control, TOP and live payloads.
 unsigned short cw=0x077f;double value=3.25;
 __asm {
  fninit
  fldcw cw
  fld1
  fld value
 }
 _mm_setcsr(0x5f80);_fxsave(before);Perturb();_fxsave(after);
 for(unsigned n=0;n<32;++n)if(before[n]!=after[n])std::printf("FP278 byte %u: %02x -> %02x\n",n,before[n],after[n]);
 assert(!std::memcmp(before,after,28));
 assert(!std::memcmp(before+32,after+32,10));
 assert(!std::memcmp(before+48,after+48,10));
 ActualCallbacks();
 PendingException<traffic_signal::fresh_page::Preserve>();
 PendingException<native_projection66::PacketPreserve203>();
 PendingException<FloatingPointState>();
 _fxrstor(original);
 std::puts("Complete x86 x87 environment, pointers, stack, MXCSR and nested scopes preserved; actual fresh-page and packet callbacks retain incoming FP policy and LastError.");
}
