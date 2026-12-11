// Exercise the production modern packet -> later projection -> copied bank ->
// genuine command/content -> fallback consumer chain in owned native memory.
#define main LegacyHandoffMain401
#include "vehicle-handoff317-runtime-tests.cpp"
#undef main
constexpr uintptr_t Row401=vehicle_map317::NativeRowsRva+vehicle_map317::MapStride;
const std::array<uint32_t,7> Keys401{9,0,0,0,0,0,0};
void Projection401(float shift=0){
 put(Row401,uint32_t(2));put(Row401+0xc,1.30323f);put(Row401+0x14,35.f);
 for(unsigned i=0;i<16;++i){float value=i%5==0?1.f:0.f;if(i==12)value=shift;put(Row401+0x40+i*4,value);put(Row401+0x80+i*4,value);}
}
void Begin401(){reset();modernManager401=true;PlayerShadowAllocation::state.committed=false;BeginModern401();SelectedModern401(Keys401);}
int main(){
 Begin401();assert(pendingBoard401.selection&&!nativeBoard317.slots[0].valid);assert(!prepare());
 // Selection keeps no usable projection. Only the later native construction
 // phase supplies the current geometry, independent of legacy allocator state.
 Projection401(17.f);assert(SealModern401(1));assert(nativeBoard317.slots[0].modern&&nativeBoard317.slots[0].valid);
 assert(std::bit_cast<float>(nativeBoard317.slots[0].geometry.worldToShadow[12])==17.f);
 copybank(0);mapped();auto token=prepare();assert(token&&Exclude(9,100,2));raster(token);draw();assert(device317.outputCars==1);
 // A new selection cannot prepare against its unfinished projection. The
 // previously bound bank still needs its matching fallback until that actual
 // native map content is replaced; selection alone cannot retire its mask.
 BeginModern401();SelectedModern401(Keys401);assert(!prepare());draw();assert(device317.outputCars==1);
 Projection401(29.f);assert(SealModern401(1));copybank(0);mapped();token=prepare();assert(token&&Exclude(9,100,2));raster(token);draw();assert(device317.outputCars==1);
 // A packet replacement after selection cannot inherit the pending matrix.
 Begin401();Projection401();packet317.mPosition.x=1;packet();assert(!SealModern401(1));
 Begin401();Projection401();++CShadows::frame;assert(!SealModern401(1));--CShadows::frame;
 // Duplicate identifiers are not resolved by choosing the first source.
 Begin401();put(Source317Address+sizeof(packet317),packet317);put(fusionfix::shadows::ce::allocation::LightCountRva,uint32_t(2));BeginModern401();SelectedModern401(Keys401);Projection401();assert(!SealModern401(1));
 Begin401();Projection401();assert(!SealModern401(0)&&!SealModern401(8));
 // A native copy can seal the already-constructed geometry for a skipped
 // stable slot; it still requires the normal content/resource certificate.
 Begin401();Projection401();copybank(0);assert(bankBoards317[0].slots[0].valid);mapped();token=prepare();assert(token&&Exclude(9,100,2));raster(token);draw();assert(device317.outputCars==1);
 modernManager401=false;
 std::puts("modern-manager401 production phase handoff and fallback content: PASS; no legacy allocation commit, game or GPU execution");return 0;
}
