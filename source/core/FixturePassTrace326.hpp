#pragma once
#include <array>
#include <atomic>
#include <cstdint>
#include <new>
#include <cstring>
namespace fixture_trace326 {
enum class Phase:uint32_t {Enter=1,Leave,Observe,Exclude,Fresh,FinalCaster374};
enum class Reason:uint32_t {Accepted=0,Disabled,Inactive,Kind,Slot,LockBusy,FindMiss,Key,Owner,Frame,Thread,Type,Entity,ModelRead,Model,Match,DescriptorCopy,Descriptor,Identity,Info,OwnerPose,HashRead,Hash,IndexRead,Index,Pose,PoseMismatch,FinalIdentity,FinalDecision374};
struct Event {uint64_t pass{};uint32_t depth{},thread{},phase{},reason{},key{},slot{},kind{},frame=UINT32_MAX,recordFrame{},recordKey{},lookupFrame=UINT32_MAX,firstFrame=UINT32_MAX,owner{},selectedKey{},selectedFrame{},selectedOwner{},selectedThread{},entity{},type{},hintFrame{},hintOwner{},rawList{},rawSlot{},rawKey{},rawKind{},rawCache{},rawActive{},metaStatus{},rawFrameBefore{},rawFrameAfter{},rawX{},rawY{},rawZ{},rawRadius{};};
struct Cell {std::atomic<uint64_t> version{};Event event{};};
inline std::array<Cell,512> ring{};inline std::atomic_flag writing=ATOMIC_FLAG_INIT;
inline std::atomic<uint64_t> published{},drops{},passes{},filtered{};
inline std::atomic<std::atomic<bool>*> lease{nullptr};
using Read327=bool(*)(uintptr_t,void*,size_t) noexcept;
inline std::atomic<Read327> reader327{nullptr};inline std::atomic<uintptr_t> game327{},frame327{},deferred327{};
inline thread_local bool ownKeyWitness327{};
inline thread_local uint64_t pass{};inline thread_local uint32_t depth{},observedKey{};
inline bool Enabled() noexcept {const auto* gate=lease.load(std::memory_order_acquire);return gate&&gate->load(std::memory_order_acquire);}
inline void Push(Event event) noexcept {
 if(!Enabled())return;
 if(writing.test_and_set(std::memory_order_acquire)){drops.fetch_add(1,std::memory_order_relaxed);return;}
 const auto n=published.load(std::memory_order_relaxed)+1;auto& cell=ring[(n-1)%ring.size()];
 cell.version.store(n*2-1,std::memory_order_release);event.pass=pass;event.depth=depth;cell.event=event;
 cell.version.store(n*2,std::memory_order_release);published.store(n,std::memory_order_release);writing.clear(std::memory_order_release);
}
// Numeric observation only. A stable snapshot never admits a caster or source.
inline void Metadata327(Event& event327,uintptr_t renderPass327) noexcept {
 const auto readerFunction327=reader327.load(std::memory_order_acquire);const auto imageBase327=game327.load(std::memory_order_acquire);
 const auto frameAddress327=frame327.load(std::memory_order_acquire);if(!readerFunction327||!imageBase327||!renderPass327||renderPass327>UINT32_MAX-0x944)return;
 event327.metaStatus=1;uint32_t list327{},slot327{},listAgain327{},slotAgain327{},before327{},after327{};
 // Frame bracketing includes the initial pass fields and row snapshot.
 const bool firstFrame327=frameAddress327&&readerFunction327(frameAddress327,&before327,4);if(firstFrame327)event327.rawFrameBefore=before327;
 const auto deferredAddress327=deferred327.load(std::memory_order_acquire);uint8_t beforeDeferred327{},afterDeferred327{};
 const bool firstDeferred327=deferredAddress327&&readerFunction327(deferredAddress327,&beforeDeferred327,1);
 if(firstDeferred327){event327.metaStatus|=64;if(beforeDeferred327)event327.metaStatus|=128;}
 if(!readerFunction327(renderPass327+0x938,&list327,4)||!readerFunction327(renderPass327+0x940,&slot327,4))return;
 event327.metaStatus|=2;event327.rawList=list327;event327.rawSlot=slot327;if(slot327>7)return;event327.metaStatus|=4;
 std::array<uint8_t,64> row327{},again327{};const auto at327=imageBase327+0xD9F100+slot327*0x110+0xC0;
 if(!readerFunction327(at327,row327.data(),row327.size()))return;event327.metaStatus|=8;
 const auto word327=[&](unsigned off327) noexcept {uint32_t value327{};std::memcpy(&value327,row327.data()+off327,4);return value327;};
 event327.rawX=word327(0);event327.rawY=word327(4);event327.rawZ=word327(8);event327.rawRadius=word327(0x20);
 event327.rawCache=word327(0x30);event327.rawKey=word327(0x38);event327.rawKind=word327(0x3c);event327.rawActive=row327[0x2d];
 const bool rowAgain327=readerFunction327(at327,again327.data(),again327.size());
 const bool passAgain327=readerFunction327(renderPass327+0x938,&listAgain327,4)&&readerFunction327(renderPass327+0x940,&slotAgain327,4);
 const bool lastDeferred327=deferredAddress327&&readerFunction327(deferredAddress327,&afterDeferred327,1);
 if(lastDeferred327){event327.metaStatus|=256;if(afterDeferred327)event327.metaStatus|=512;}
 const bool lastFrame327=frameAddress327&&readerFunction327(frameAddress327,&after327,4);if(lastFrame327)event327.rawFrameAfter=after327;
 if(firstFrame327&&lastFrame327)event327.metaStatus|=16;
 // Deferred observations have separate availability/value bits. Missing or
 // changing deferred bytes never grant a coherence claim for that gate.
 if(rowAgain327&&passAgain327&&firstFrame327&&lastFrame327&&firstDeferred327&&lastDeferred327&&beforeDeferred327==afterDeferred327&&
    row327==again327&&list327==listAgain327&&slot327==slotAgain327&&before327==after327)event327.metaStatus|=32;
}
// Plain POD: inactive scopes do not initialize/copy the saved numeric state.
struct PassMetadata374 {uint32_t list,slot,key,kind,cache,active,status,before,after,x,y,z,radius,sampled;};
inline thread_local PassMetadata374 currentPass374{};
struct Scope {PassMetadata374 previous374;bool entered{},savedWitness{},suspended374{};uint64_t saved{};uint32_t thread{},savedObserved{};
 explicit Scope(uint32_t threadId,uintptr_t renderPass=0) noexcept {
 if(!Enabled()){
  // A lease can restart during a nested Render. Do not attribute that child's
  // decisions to an outer pass that entered before the interruption.
  if(depth){previous374=currentPass374;currentPass374.status|=0x80000000u;suspended374=true;}
  return;
 }entered=true;thread=threadId;saved=pass;savedObserved=observedKey;savedWitness=ownKeyWitness327;
 previous374=currentPass374;observedKey=0;ownKeyWitness327=false;pass=passes.fetch_add(1,std::memory_order_relaxed)+1;++depth;
 Event e{};e.thread=thread;e.phase=uint32_t(Phase::Enter);Metadata327(e,renderPass);currentPass374={e.rawList,e.rawSlot,e.rawKey,e.rawKind,e.rawCache,e.rawActive,e.metaStatus,e.rawFrameBefore,e.rawFrameAfter,e.rawX,e.rawY,e.rawZ,e.rawRadius,0};Push(e);
 }~Scope(){if(!entered){if(suspended374)currentPass374=previous374;return;}Event e{};e.thread=thread;e.phase=uint32_t(Phase::Leave);Push(e);
 --depth;currentPass374=previous374;pass=saved;observedKey=savedObserved;ownKeyWitness327=savedWitness;}
 Scope(const Scope&)=delete;Scope& operator=(const Scope&)=delete;};
}
