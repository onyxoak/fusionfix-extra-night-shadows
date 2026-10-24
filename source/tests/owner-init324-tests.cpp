#define CE_OWNER_INIT324
#define main LegacyHandoffMain324
#include "vehicle-handoff317-runtime-tests.cpp"
#undef main
#include <thread>

// Exercise production TLS declarations and CurrentSnapshot, not a synthetic
// always-current snapshot. The native address reader remains fixture memory.
void seedSnapshot324(){
 drawnList=reinterpret_cast<uint32_t*>(0x50000);put(0x50000,uint32_t(Source317Address));
 for(auto& cell:snapshots){cell.busy.clear();cell.value={};}
 auto& saved=snapshots[0].value;saved=current;saved.list=uint32_t(Source317Address);
 saved.frame=CShadows::frame;saved.tick=tick317;saved.sequence=1;
 current={};copiedFrame=UINT32_MAX;owner=0;useRealSnapshot324=true;
}
int main(int argc,char** argv){
 reset();seedSnapshot324();
 // Only guarded preparation enters the normal decision/fade path on a cold
 // mapped pair. Ordinary mapped lighting remains native with no box output.
 if(!(argc==2&&!strcmp(argv[1],"--owner-only"))){
 vehicle_box216::State cold;auto timed=settings;timed.decideMs=40;timed.fadeInMs=80;
 const auto car=snapshots[0].value.cars[0];const auto light=Numeric317(packet317);
 cold.Begin(1,100,0);assert(!cold.Select(light,&car,1,{}, {},true,timed,Validate).count);
 assert(!cold.Select(light,&car,1,{}, {},true,timed,Validate,true).count);
 cold.Begin(2,139,0);assert(!cold.Select(light,&car,1,{}, {},true,timed,Validate,true).count);
 cold.Begin(3,140,0);assert(cold.Select(light,&car,1,{}, {},true,timed,Validate,true).count==1);
 }
 // Invalid contexts must not establish ownership or create a plan.
 assert(!PreparePass317(9,0)&&!owner);
 packet317.mRadius=19;packet();assert(!PreparePass317(9,1)&&!owner);
 packet317.mRadius=20;packet();
 snapshots[0].value.tick=tick317-200;assert(!PreparePass317(9,1)&&!owner);
 snapshots[0].value.tick=tick317;copiedFrame=UINT32_MAX;
 // Fresh drawn-buffer B cannot authorize selection/source-buffer A.
 snapshots[0].value.list=0x60000;put(0x50000,uint32_t(0x60000));
 assert(!PreparePass317(9,1)&&!owner);
 snapshots[0].value.list=uint32_t(Source317Address);put(0x50000,uint32_t(Source317Address));copiedFrame=UINT32_MAX;
 // First authenticated raster on this thread precedes its FIRST Lookup.
 const auto first=prepare();assert(first&&owner==GetCurrentThreadId());
 assert(current.list==Source317Address&&current.count==2);
 // Cold output is only a proposal. Without an actual native body exclusion,
 // its authenticated command/atlas commit MUST NOT draw a fallback silhouette.
 assert(CommandFor317(first));auto noBody=produce(first);enter(noBody);commit();copybank(0);mapped();draw();
 assert(!device317.outputCars);
 // Preserve the old nonzero-owner mismatch refusal.
 owner=GetCurrentThreadId()+1;assert(!PreparePass317(9,1));owner=0;
 current={};copiedFrame=UINT32_MAX;
 uintptr_t object{};DWORD casterThread{};
 std::thread caster([&]{
  assert(!owner&&current.count==0);casterThread=GetCurrentThreadId();
  const auto token=prepare();assert(token&&owner==casterThread);
  assert(current.list==Source317Address&&current.count==2);
  assert(Exclude(9,100,2));object=produce(token);
 });caster.join();
 assert(casterThread!=GetCurrentThreadId()&&!owner&&current.count==0);
 // The real native command/atlas callbacks run on the separate lighting TLS
 // domain, and its first Lookup imports its own fresh shared-ring snapshot.
 enter(object);commit();copybank(0);mapped();draw();
 assert(owner==GetCurrentThreadId()&&current.count==2);
 assert(device317.outputCars==1&&commandBound317>=1&&bodyExcluded317>=1&&consumed317>=1);
 std::puts("PASS324 actual TLS + CurrentSnapshot: first raster before Lookup, refusals leave unclaimed; distinct caster/lighting threads bind, exclude, commit and consume.");
}
