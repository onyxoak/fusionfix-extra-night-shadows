#define NOMINMAX
#include <cassert>
#include <iostream>
#include "core/ProxyCapture278.hpp"

int main() {
 using namespace proxy278;
 unsigned baselineReads=0,candidateReads=0,pairs=0;
 std::array<vehicle_box216::Car,160> cars{};
 for(unsigned i=0;i<cars.size();++i) {
  auto& c=cars[i];c.centre={float(i%16)*12.f,float(i/16)*12.f,0};
  c.length=2.5f;c.width=1.1f;c.height=1.f;c.fx=1;c.owner=0x20000+i*0x100;c.generation=i%7;
 }
 // Model a mixed traffic snapshot with walking peds and seated positions.
 // Counts describe validation calls in this fixture, never gameplay FPS.
 for(unsigned i=0;i<96;++i) {
  V position{float(i%16)*12.f,float(i/16)*12.f+(i%3?4.f:0.f),0};
  for(const auto& car:cars) {
   const auto valid=[&](const auto& c){return c.generation!=3;};
   ++baselineReads;const bool old=valid(car)&&InsideCar(car,position);
   const bool next=InsideFreshCar305(car,position,[&](const auto& c){++candidateReads;return valid(c);});
   assert(old==next);++pairs;
  }
 }
 assert(pairs==15360&&baselineReads==pairs&&candidateReads==32);
 auto car=cars[0];
 for(float x:{-2.5f,std::nextafter(-2.5f,0.f),0.f,std::nextafter(2.5f,0.f),2.5f}) {
  unsigned calls=0;const V p{x,0,0};
  assert(InsideFreshCar305(car,p,[&](const auto&){++calls;return true;})==InsideCar(car,p));
  assert(calls==unsigned(InsideCar(car,p)));
 }
 unsigned calls=0;
 assert(!InsideFreshCar305(car,{0,0,0},[&](const auto&){++calls;return false;}));
 assert(calls==1); // A recycled or otherwise invalid overlapping car still refuses.
 car.centre.x=std::numeric_limits<float>::quiet_NaN();calls=0;
 assert(!InsideFreshCar305(car,{0,0,0},[&](const auto&){++calls;return true;}));assert(!calls);
 car=cars[0];car.width=-1;calls=0;
 assert(!InsideFreshCar305(car,{0,0,0},[&](const auto&){++calls;return true;}));assert(!calls);
 // Dense overlap retains every live validation; no blanket cache is introduced.
 car=cars[0];calls=0;
 for(unsigned i=0;i<160;++i)assert(InsideFreshCar305(car,{0,0,0},[&](const auto&){++calls;return true;}));
 assert(calls==160);
 std::cout<<"pair_outcomes_identical="<<pairs<<" baseline_validation_calls="<<baselineReads
          <<" candidate_validation_calls="<<candidateReads<<" dense_overlap_validations="<<calls<<"\n";
}
