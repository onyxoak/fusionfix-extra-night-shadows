#include "ModernCacheContinuity413.hpp"
#include <cassert>
#include <limits>
int main(){
 using namespace modern_cache413;Policy policy;
 // Recorded failure: the cache is not contested (6.24 < 11.40), but a live-slot
 // handover has removed all retention. Keep the existing cache, not the slot.
 for(uint32_t frame=1;frame<=100;++frame){
  policy.Begin(frame);assert(policy.Admit(2,123,6.243218f,11.40185f,.02f));
  assert(policy.Retain(123,2,6.243218f,6.243218f)<.625f);
  assert(policy.Retain(123,2,6.243218f,.006243218f)==.006243218f);
  if(frame>=21)assert(policy.Find(123,2)->fade==0);
 }
 // An actual more-important cache candidate remains allowed to take the map.
 policy.Begin(101);assert(!policy.Admit(2,123,6.243218f,5.f,.02f));
 assert(!policy.Find(123,2));assert(policy.Retain(123,2,6.243218f,6.243218f)==6.243218f);
 policy.Begin(102);assert(policy.Admit(2,123,6.243218f,12,.02f));assert(policy.Find(123,2)->fade==0);
 // The arrival envelope survives an index move with continuous residency.
 policy.Begin(103);assert(policy.Admit(7,123,6,12,.02f));assert(policy.Find(123,7)->fade==0);
 assert(!policy.Find(123,2));assert(policy.Retain(999,7,6,6)==6);
 // Distance is the original native 60..80 band, continuous both ways. Looking
 // at a light while leaving does not freeze its distance-dependent fade.
 float previous=0;
 for(uint32_t frame=104;frame<=184;++frame){
  const float value=60.f+float(frame-104)*.25f;
  policy.Begin(frame);assert(policy.Admit(7,123,value,100,.02f));
  const float fade=policy.Find(123,7)->fade;assert(fade>=previous);previous=fade;
 }assert(previous==1);
 // A real residency gap and a new identity start a fresh arrival, not a stale
 // inherited shadow. Invalid metadata cannot authorize a cache-fade write.
 policy.Begin(190);assert(policy.Admit(7,123,6,12,.02f));assert(policy.Find(123,7)->fade>.9f);
 policy.Begin(191);assert(policy.Admit(7,999,6,12,.02f));assert(policy.Find(999,7)->fade>.9f);
 const auto nan=std::numeric_limits<float>::quiet_NaN();
 assert(!policy.Admit(16,123,6,12,.02f));assert(!policy.Admit(1,0,6,12,.02f));
 assert(!policy.Admit(1,123,nan,12,.02f));assert(!policy.Admit(1,123,6,nan,.02f));
 policy.Clear();assert(policy.Retain(999,7,6,6)==6);
 // Reproduce 413's failed experiment: a queued-source gap restarted an
 // existing map's arrival. Native residency alone may preserve numeric phase,
 // but the gap itself must not authorize a shadow or priority change.
 for(uint32_t frame=1;frame<=22;++frame){policy.Begin(frame);assert(policy.Admit(2,123,6,12,.02f));}
 policy.Begin(23);policy.KeepResident(123);assert(!policy.Find(123,2));assert(policy.Retain(123,2,6,6)==6);
 policy.Begin(24);policy.KeepResident(123);assert(policy.Admit(2,123,6,12,.02f));assert(policy.Find(123,2)->fade==0);
 policy.Begin(25); // actual cache absence, so do not KeepResident
 policy.Begin(26);policy.KeepResident(123);assert(policy.Admit(2,123,6,12,.02f));assert(policy.Find(123,2)->fade>.9f);
}
