#include <windows.h>
#include <intrin.h>
#include <array>
#include <atomic>
#include <mutex>
#include <cassert>
#include <cstring>
#include <cstdio>
#include <thread>
#include "GpuQueryRing39.hpp"
#include "GpuResetGate39.hpp"
#include "GpuTargets270.hpp"
using IDirect3DDevice9=int;
struct D3DSURFACE_DESC {unsigned Width{},Height{},Format{},Usage{},Pool{},MultiSampleType{};};
struct IDirect3DSurface9 {
 bool fail=false;
 HRESULT GetDesc(D3DSURFACE_DESC* out){if(fail)return E_FAIL;*out={1024,512,114,1,0,0};return S_OK;}
};
namespace Fixture270 {
struct Backend {
 using Device=IDirect3DDevice9*;using Query=int*;
 static inline unsigned issues{},allocations{},releases{};static inline bool fail=false;
 bool Supports(Device,int){return true;}
 bool Create(Device,int type,Query& q){q=new int(type);++allocations;return true;}
 void Release(Query& q){if(q){delete q;q=nullptr;++releases;}}
 bool Issue(Query,unsigned){++issues;return !fail;}
 int Get(Query q,void* out,unsigned n,unsigned flags){assert(!flags);memset(out,0,n);if(*q==12)*static_cast<uint64_t*>(out)=1000;return 0;}
};
bool targetStages270=false;std::atomic<bool> enabled{false},stopRequested{false},unavailable{false};
std::atomic<uint32_t> ownerThread{},reason{};std::atomic<uint64_t>contention{};
std::mutex measurementMutex;gpu39::ResetGate resetGate;gpu39::Ring<Backend>ring;
uint64_t interval=16;uint32_t generation=1;bool insideScene=false;
IDirect3DDevice9*boundFacade=reinterpret_cast<IDirect3DDevice9*>(0x1000);
namespace CShadows {inline void*pFrameCounter=reinterpret_cast<void*>(0x3000);}
namespace Liberty20 {
bool Copy(uintptr_t address,void*out,size_t n){assert(n==4);uint32_t v=0;
 if(address==0x1000+0x11ac)v=0x2000;else if(address==0x3000)v=777;else return false;memcpy(out,&v,4);return true;}
}
bool Current(IDirect3DDevice9*d){return d==boundFacade;}
void Stats(){}
std::atomic<unsigned> metadataEvents272{},countEvents272{};
void Event(unsigned,const char* code,const char* fields){
 assert(fields&&*fields);
 if(!strcmp(code,"GPU_TARGET_META270"))++metadataEvents272;
 if(!strcmp(code,"GPU_TARGET_COUNTS270"))++countEvents272;
}
struct StateScope {DWORD error=GetLastError();~StateScope(){SetLastError(error);}};
unsigned originals{};HRESULT originalResult=S_OK;bool resetInOriginal=false;
void ResetTargets270()noexcept;
void StopOnOwner()noexcept;
HRESULT STDMETHODCALLTYPE Original(IDirect3DDevice9*,DWORD,IDirect3DSurface9*){
 ++originals;if(resetInOriginal){ring.Stop();ResetTargets270();++generation;insideScene=false;}
 SetLastError(707);return originalResult;
}
struct Hook {template<class T>T original(){return reinterpret_cast<T>(Original);}}targetHook270;
#include "gpu-target270-extracted.inc"
void StopOnOwner()noexcept{ring.Stop();ResetTargets270();insideScene=false;if(!enabled.load())stopRequested=false;}
void Start(uint64_t i=16){ring.Stop();ResetTargets270();assert(!resetGate.Blocked());targetStages270=true;enabled=true;stopRequested=false;unavailable=false;ownerThread=GetCurrentThreadId();interval=i;generation=1;insideScene=true;originalResult=S_OK;resetInOriginal=false;assert(ring.Bind(reinterpret_cast<IDirect3DDevice9*>(0x2000)));BeginTargets270();}
}
int main(){using namespace Fixture270;IDirect3DSurface9 surface;auto*d=boundFacade;
 // The actual wrapper must forward every original call, even when diagnostics
 // are disabled, refused, failed, out of scene or interrupted by a reset.
 assert(SetTarget270(d,0,&surface)==S_OK&&originals==1&&Backend::issues==0&&GetLastError()==707);
 Start();auto issues=Backend::issues;assert(SetTarget270(d,0,&surface)==S_OK&&targetQuery270>=0&&GetLastError()==707);assert(Backend::issues==issues+3);
 auto closed=targetClosed270.load();assert(SetTarget270(d,0,&surface)==S_OK&&targetQuery270==-1);assert(targetClosed270==closed+1&&Backend::issues==issues+5);
 const auto first=targetCpu270[0];assert(first.interval==16&&first.ordinal==1&&first.bucket>0&&first.nativeFrame==777&&first.end>=first.begin&&first.thread==GetCurrentThreadId());
 int completed=0;ring.Poll(19,[&](auto result){++completed;assert(result.tag.stageKind==270&&result.tag.callbackOrdinal==1&&result.tag.mapSlot==first.bucket);});assert(completed==1);
 Start(17);issues=Backend::issues;for(unsigned n=0;n<40;++n)SetTarget270(d,0,&surface);assert(Backend::issues==issues);
 Start();issues=Backend::issues;ownerThread=GetCurrentThreadId()+1;SetTarget270(d,0,&surface);assert(Backend::issues==issues&&targetForeign270>0);ownerThread=GetCurrentThreadId();
 insideScene=false;SetTarget270(d,0,&surface);assert(Backend::issues==issues&&targetOutside270>0);insideScene=true;
 resetGate.Begin();SetTarget270(d,0,&surface);assert(Backend::issues==issues);resetGate.End();
 originalResult=E_FAIL;assert(SetTarget270(d,0,&surface)==E_FAIL&&Backend::issues==issues&&targetFailed270>0&&GetLastError()==707);originalResult=S_OK;
 Start();issues=Backend::issues;SetTarget270(d,1,&surface);assert(Backend::issues==issues);
 Start();surface.fail=true;SetTarget270(d,0,&surface);assert(targetUnknown270>0);surface.fail=false;
 Start();D3DSURFACE_DESC desc{};assert(!TargetDesc270(reinterpret_cast<IDirect3DSurface9*>(4),desc));
 Start();resetInOriginal=true;issues=Backend::issues;SetTarget270(d,0,&surface);assert(Backend::issues==issues&&targetQuery270<0&&!insideScene);
 Start();Backend::fail=true;SetTarget270(d,0,&surface);assert(targetQuery270<0&&!ring.Bound());Backend::fail=false;
 Start();targetSwitching270=true;SetTarget270(d,0,&surface);assert(stopRequested&&reason==15);
 Start();SetTarget270(d,0,&surface);enabled=false;stopRequested=true;ownerThread=GetCurrentThreadId()+1;DrainStopped270(d);assert(ring.Bound());ownerThread=GetCurrentThreadId();DrainStopped270(d);assert(!ring.Bound()&&!stopRequested&&targetQuery270<0);
 Start();for(unsigned n=0;n<16;++n){int slot=ring.Begin({16,1,777,0});assert(slot>=0&&ring.End(slot));}issues=Backend::issues;SetTarget270(d,0,&surface);assert(ring.stats.full>0&&Backend::issues==issues); // Bounded, no spin/flush.
 gpu_target270::Schedule schedule;unsigned sampled[8]{};
 for(unsigned phase=1;phase<=8;++phase){schedule.Begin(phase*16,1);unsigned count=0;for(unsigned n=0;n<256;++n)if(schedule.Next()){++count;++sampled[schedule.ordinal%8];}assert(count==16);}
 for(auto count:sampled)assert(count==16);schedule.Reset();for(unsigned n=0;n<200;++n)assert(!schedule.Next());

 // Reproduce the old failure boundary: the logger must publish existing
 // metadata while the graphics query mutex is held, without blocking it.
 Start();SetTarget270(d,0,&surface);
 const auto contentionBefore=contention.load();
 {
  const std::lock_guard graphicsOwnsQueries(measurementMutex);
  std::thread publisher([]{PublishTargets270();});publisher.join();
  assert(metadataEvents272>0&&!stopRequested&&contention==contentionBefore);
 }
 const auto reports=countEvents272.load();PublishTargets270();
 assert(countEvents272==reports); // Counts are throttled, CPU/result drains aren't.
 // Exercise publication of wide records across cores: readers may observe an
 // older count, but never a partial record or a recycled catalog slot.
 struct WideRecord {std::array<uint32_t,64> words{};bool operator==(const WideRecord&)const noexcept=default;};
 for(unsigned round=0;round<16;++round){
  gpu_target270::Metadata272<WideRecord,128> catalog;
  std::atomic<bool> ready{},done{};
  std::thread reader([&]{ready.store(true,std::memory_order_release);
   do{const auto count=catalog.Count();assert(count<=128);
    for(unsigned n=0;n<count;++n){WideRecord observed{};assert(catalog.Read(n,observed));
     for(auto word:observed.words)assert(word==n+1);
    }
   }while(!done.load(std::memory_order_acquire));
  });
  while(!ready.load(std::memory_order_acquire))std::this_thread::yield();
  for(unsigned n=1;n<=128;++n){WideRecord record{};record.words.fill(n);assert(catalog.Intern(record)==n);}
  WideRecord extra{};extra.words.fill(129);assert(!catalog.Intern(extra));
  WideRecord duplicate{};duplicate.words.fill(63);assert(catalog.Intern(duplicate)==63);
  WideRecord untouched{};untouched.words.fill(999);assert(!catalog.Read(128,untouched));assert(untouched.words[0]==999);
  done.store(true,std::memory_order_release);reader.join();
 }
 ring.Stop();assert(Backend::allocations==Backend::releases);
 std::puts("gpu-target270 actual production: original/LastError, reset/thread/scene/failure refusals, paired CPU/GPU tags, borrowed surface faults, rotating budget, nonblocking ring, mutex-independent immutable metadata, concurrent wide records and throttled counts passed");
}
