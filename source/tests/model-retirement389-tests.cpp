#include "ModelLightRegistry20.hpp"
#include <atomic>
#include <cassert>
#include <memory>
#include <thread>
#include <vector>

int main() {
 using Registry=model_light20::Registry<4096>;
 auto registry=std::make_unique<Registry>();
 assert(registry->Configure(0x100000));
 const traffic_signal::Identity owned{1,2,3,4,5,6,7};
 auto other=owned;other.owner=9;
 std::array<uint8_t,0x6c> bytes{};
 auto* first=registry->Observe(owned,0,10,11,bytes,1);
 auto* unaffected=registry->Observe(other,0,12,11,bytes,1);
 assert(first&&unaffected&&registry->Publish(first->key)&&registry->Publish(unaffected->key));
 const auto stale=first->key,stable=unaffected->key;
 auto before=registry->BeginLifetime389();assert(before.valid);
 registry->Free(owned.pool,owned.owner);
 assert(!registry->Current389(before));
 assert(!first->active&&!registry->Validate(stale,owned,bytes,1));
 assert(registry->Contains(stale)); // Stale owned packets still require validation.
 assert(unaffected->active&&registry->Validate(stable,other,bytes,1));
 auto* replacement=registry->Observe(owned,0,10,11,bytes,2);
 assert(replacement&&replacement->key!=stale&&registry->Publish(replacement->key));

 // One producer still serializes mutable emitter records; native destruction
 // runs concurrently and must complete without that producer's external lock.
 std::atomic<bool> start{},stop{};
 std::thread free([&] {
  while(!start.load(std::memory_order_acquire))std::this_thread::yield();
  while(!stop.load(std::memory_order_acquire)) {
   registry->Free(owned.pool,owned.owner);
   std::this_thread::yield();
  }
  registry->Free(owned.pool,owned.owner);
 });
 start.store(true,std::memory_order_release);
 std::vector<uint32_t> keys;
 for(unsigned frame=3;frame<2000;++frame) {
  const auto life=registry->BeginLifetime389();
  if(!life.valid)continue;
  if(auto* entry=registry->Observe(owned,0,10,11,bytes,frame)) {
   keys.push_back(entry->key);
   if(registry->Current389(life))registry->Publish(entry->key);
  }
 }
 stop.store(true,std::memory_order_release);free.join();
 for(auto key:keys)assert(!registry->Lookup(key)->active&&!registry->Validate(key,owned,bytes,2000));
 assert(registry->Lookup(stable)->active); // Unrelated light survives every retirement.
 auto* fresh=registry->Observe(owned,0,10,11,bytes,2000);
 assert(fresh&&registry->Publish(fresh->key)&&registry->Validate(fresh->key,owned,bytes,2000));
 assert(!registry->Validate(stale,owned,bytes,2000));
}
