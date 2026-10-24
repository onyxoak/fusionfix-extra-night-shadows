#include "MenuStartupReadiness300.hpp"
#include <array>
#include <cassert>
#include <iostream>

int main(){
 using namespace menu_startup300;
 std::array<Entry,4> entries{Entry::Native,Entry::Native,Entry::Native,Entry::Native};
 // No world frame/backend owner is needed. Native entry sites remain read-only
 // during the asynchronous owner grace window, then receive full ABI validation.
 for(unsigned attempt=1;attempt<40;++attempt)assert(Evaluate(entries,attempt)==Decision::Wait);
 assert(Evaluate(entries,40)==Decision::Prepare);
 for(auto& entry:entries)entry=Entry::Chained;
 assert(Evaluate(entries,1)==Decision::Prepare);
 for(unsigned i=0;i<entries.size();++i){
  const auto prior=entries[i];
  for(auto bad:{Entry::Changed,Entry::Unreadable}){
   entries[i]=bad;assert(Evaluate(entries,39)==Decision::Wait);assert(Evaluate(entries,40)==Decision::Refuse);
  }
  entries[i]=Entry::Native;assert(Evaluate(entries,39)==Decision::Wait);assert(Evaluate(entries,40)==Decision::Prepare);
  entries[i]=prior;
 }
 assert(Evaluate({},1)==Decision::Wait&&Evaluate({},40)==Decision::Refuse);
 std::cout<<"PASS frontend startup readiness: pre-world, chained/native grace, unreadable/changed refusal\n";
}
