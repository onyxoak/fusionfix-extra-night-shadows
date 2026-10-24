#include "GpuTargets270.hpp"
// Included inside GpuProfiling39. All live target state is serialized by the
// existing query/reset mutex. Published metadata is immutable and does not
// take that mutex. Borrowed surface pointers are labels, not owners.
gpu_target270::Schedule targetSchedule270;
struct TargetRecord270 {uintptr_t surface{},caller{};uint32_t width{},height{},format{},usage{},pool{},samples{};bool operator==(const TargetRecord270&) const noexcept=default;};
gpu_target270::Metadata272<TargetRecord270,32> targetMetadata272;
uint64_t lastTargetReport272{};
std::array<gpu_target270::CpuSpan,64> targetCpu270{};
std::atomic<uint32_t> targetCpuWrite270{},targetCpuRead270{};
std::atomic<uint64_t> targetForeign270{},targetOutside270{},targetFailed270{},targetUnknown270{},targetDrops270{},targetClosed270{},targetSwitches270{};
std::atomic<uint32_t> lastTargetThread270{},lastStageThread270{};
int targetQuery270=-1;gpu_target270::CpuSpan targetSpan270{};bool targetSwitching270=false;
void ResetTargets270() noexcept {targetSchedule270.Reset();targetQuery270=-1;targetSpan270={};targetSwitching270=false;}
void BeginTargets270() noexcept {ResetTargets270();if(targetStages270)targetSchedule270.Begin(interval,generation);}
void EndTargets270() noexcept {
 if(targetQuery270<0)return;
 const auto query=targetQuery270;targetQuery270=-1;
 LARGE_INTEGER q{};
 if(!QueryPerformanceCounter(&q)||q.QuadPart<=0||uint64_t(q.QuadPart)<targetSpan270.begin||!ring.End(query)){stopRequested=true;reason=14;return;}
 targetSpan270.end=uint64_t(q.QuadPart);++targetClosed270;
 const auto w=targetCpuWrite270.load(std::memory_order_relaxed),r=targetCpuRead270.load(std::memory_order_acquire);
 if(uint32_t(w-r)<targetCpu270.size()){targetCpu270[w%targetCpu270.size()]=targetSpan270;targetCpuWrite270.store(w+1,std::memory_order_release);}else ++targetDrops270;
}
struct TargetToken270 {uint64_t interval{};uint32_t generation{};bool valid{};};
bool TargetIdentity270(IDirect3DDevice9* d) noexcept {
 uint32_t proxy{};
 return enabled.load(std::memory_order_acquire)&&!resetGate.Blocked()&&!stopRequested.load()&&!unavailable.load()&&insideScene&&ring.Bound()&&boundFacade==d&&Current(d)&&
  Liberty20::Copy(uintptr_t(d)+0x11ac,&proxy,4)&&ring.BoundDevice()==reinterpret_cast<IDirect3DDevice9*>(uintptr_t(proxy));
}
TargetToken270 BeforeTarget270(IDirect3DDevice9* d,DWORD index) {
 if(!targetStages270||!enabled.load(std::memory_order_acquire)||index!=0)return {};
 lastTargetThread270=GetCurrentThreadId();
 if(ownerThread.load()!=GetCurrentThreadId()){++targetForeign270;return {};}
 const std::unique_lock lock(measurementMutex,std::try_to_lock);
 if(!lock.owns_lock()){++contention;++targetOutside270;return {};}
 if(!TargetIdentity270(d)){++targetOutside270;return {};}
 if(targetSwitching270){stopRequested=true;reason=15;++targetFailed270;return {};}
 EndTargets270();targetSwitching270=true;++targetSwitches270;
 return {interval,generation,true};
}
bool TargetDesc270(IDirect3DSurface9* surface,D3DSURFACE_DESC& desc) noexcept {
 if(!surface)return false;
 __try{return SUCCEEDED(surface->GetDesc(&desc));}
 __except(GetExceptionCode()==EXCEPTION_ACCESS_VIOLATION?EXCEPTION_EXECUTE_HANDLER:EXCEPTION_CONTINUE_SEARCH){return false;}
}
void AfterTarget270(TargetToken270 token,IDirect3DDevice9* d,IDirect3DSurface9* surface,HRESULT hr,uintptr_t caller) {
 if(!token.valid)return;
 const std::unique_lock lock(measurementMutex,std::try_to_lock);
 if(!lock.owns_lock()){++contention;stopRequested=true;reason=7;return;}
 if(token.generation!=generation||token.interval!=interval||!TargetIdentity270(d)){++targetOutside270;return;}
 targetSwitching270=false;
 if(FAILED(hr)){++targetFailed270;return;}
 if(!targetSchedule270.Next())return;
 TargetRecord270 record{};D3DSURFACE_DESC desc{};
 record.surface=uintptr_t(surface);record.caller=caller;
 if(TargetDesc270(surface,desc)){record.width=desc.Width;record.height=desc.Height;record.format=uint32_t(desc.Format);record.usage=desc.Usage;record.pool=uint32_t(desc.Pool);record.samples=uint32_t(desc.MultiSampleType);}else ++targetUnknown270;
 const auto bucket=targetMetadata272.Intern(record);
 uint32_t frame=0;(void)Liberty20::Copy(uintptr_t(CShadows::pFrameCounter),&frame,4);
 targetQuery270=ring.Begin({interval,generation,frame,GetTickCount(),270,bucket,targetSchedule270.ordinal});Stats();
 if(targetQuery270<0)return;
 LARGE_INTEGER q{};if(!QueryPerformanceCounter(&q)||q.QuadPart<=0){stopRequested=true;reason=14;return;}
 targetSpan270={interval,uint64_t(q.QuadPart),0,generation,targetSchedule270.ordinal,bucket,frame,GetCurrentThreadId()};
}
void DrainStopped270(IDirect3DDevice9* d) {
 if(!targetStages270||enabled.load()||!stopRequested.load()||resetGate.Blocked()||ownerThread.load()!=GetCurrentThreadId())return;
 const std::unique_lock lock(measurementMutex,std::try_to_lock);
 if(lock.owns_lock()&&!resetGate.Blocked()&&Current(d))StopOnOwner();
}
HRESULT STDMETHODCALLTYPE SetTarget270(IDirect3DDevice9* d,DWORD index,IDirect3DSurface9* surface) {
 TargetToken270 token{};
 if(targetStages270){const StateScope state;try{token=BeforeTarget270(d,index);}catch(...){stopRequested=true;reason=8;}}
 const auto hr=targetHook270.original<HRESULT(STDMETHODCALLTYPE*)(IDirect3DDevice9*,DWORD,IDirect3DSurface9*)>()(d,index,surface);
 if(targetStages270){const StateScope state;try{AfterTarget270(token,d,surface,hr,uintptr_t(_ReturnAddress()));}catch(...){stopRequested=true;reason=8;}}
 return hr;
}
void PrepareTargets270(uint32_t device,uint32_t vt) {
 if(!targetStages270)return;
 uint32_t method{};Require(Liberty20::Copy(vt+37*4,&method,4)&&method==game+0x216d0,"gpu270_target_vtable");
 Require(gpu39::Forwarder(ReadMemory(method,22),37*4),"gpu270_target_forwarder");
 Require(device!=0,"gpu270_device_missing");Prepare(targetHook270,method,SetTarget270);
}
void PublishTargets270() noexcept {
 if(!targetStages270||!enabled.load(std::memory_order_acquire))return;
 try {
 const auto count=targetMetadata272.Count();
 static unsigned published{};
 for(;published<count;++published){TargetRecord270 r{};if(!targetMetadata272.Read(published,r))break;char text[400];sprintf_s(text,"bucket=%u surface=%u caller=%u width=%u height=%u format=%u usage=%u pool=%u multisample=%u shadow_classification_unverified=1",published+1,unsigned(r.surface),unsigned(r.caller),r.width,r.height,r.format,r.usage,r.pool,r.samples);Event(1,"GPU_TARGET_META270",text);}
 auto r=targetCpuRead270.load(std::memory_order_relaxed);const auto w=targetCpuWrite270.load(std::memory_order_acquire);
 LARGE_INTEGER f{};const bool clock=QueryPerformanceFrequency(&f)&&f.QuadPart>0;
 for(unsigned n=0;r!=w&&n<64;++r,++n){const auto& v=targetCpu270[r%targetCpu270.size()];char text[400];sprintf_s(text,"interval=%llu device_generation=%u ordinal=%u bucket=%u native_frame_at_begin=%u thread=%u elapsed_cpu_ms=%.6f CPU_elapsed_including_waits=1 GPU_completion_separate=1",v.interval,v.generation,v.ordinal,v.bucket,v.nativeFrame,v.thread,clock?double(v.end-v.begin)*1000./double(f.QuadPart):0.);Event(1,"GPU_TARGET_CPU270",text);targetCpuRead270.store(r+1,std::memory_order_release);}
 const auto now=GetTickCount64();if(lastTargetReport272&&now-lastTargetReport272<1000)return;lastTargetReport272=now;
 char text[400];sprintf_s(text,"owner_thread=%u last_stage_thread=%u last_target_thread=%u switches=%llu foreign=%llu outside_scene_or_identity=%llu failed=%llu unknown_desc=%llu closed_queries=%llu cpu_drops=%llu render_target_not_shadow_identity=1",ownerThread.load(),lastStageThread270.load(),lastTargetThread270.load(),targetSwitches270.load(),targetForeign270.load(),targetOutside270.load(),targetFailed270.load(),targetUnknown270.load(),targetClosed270.load(),targetDrops270.load());Event(1,"GPU_TARGET_COUNTS270",text);
 }catch(...){}
}
