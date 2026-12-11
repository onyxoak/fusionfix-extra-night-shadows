// Test the actual production map handoff, command/content witness, and consumer.
// Native/GPU memory is owned fixture memory; this is not rendered gameplay.
#define main LegacyHandoffMain398
#include "vehicle-handoff317-runtime-tests.cpp"
#undef main

constexpr uintptr_t Native398=vehicle_map317::NativeRowsRva+vehicle_map317::MapStride;
constexpr uintptr_t Bank398=vehicle_map317::DeferredRowsRva+vehicle_map317::MapStride;
void Seed398(uint32_t type=2,int32_t cache=-1){
 reset();packet317.mRadius=112.5f;packet317.mShadowCacheIndex=cache;packet();select();
 put(Native398,type);put(Native398+0xc,type==2?1.30323f:1.f);put(Native398+0x14,type==2?35.f:112.5f);
 for(unsigned i=0;i<16;++i){const float value=i%5==0?1.f:0.f;put(Native398+0x40+i*4,value);put(Native398+0x80+i*4,value);}
 auto& source=nativeBoard317.slots[0];assert(source.valid);
 // Fixture input to the prepared observer contract. No fabricated legacy
 // commit will be used for actual modern manager activation.
 source.modern=true;std::array<uint8_t,vehicle_map317::MapStride> row{};assert(Copy(Native398,row));
 assert(modern_map398::Decode(row,source.geometry));assert(FreshSource317(nativeBoard317,source,1));
 copybank(0);mapped();assert(bankBoards317[0].slots[0].valid);
}
uint64_t Publish398(){const auto token=prepare();assert(token);assert(Exclude(9,100,2));raster(token);draw();assert(device317.outputCars==1);return token;}
uint32_t mutationOffset398{};
void Mutate398(uintptr_t base,uint32_t offset){uint32_t bits{};assert(Copy(base+offset,bits));put(base+offset,bits^1u);}
void Race398(){Mutate398(Bank398,mutationOffset398);}
int main(){
 _set_abort_behavior(0,_WRITE_ABORT_MSG|_CALL_REPORTFAULT);SetErrorMode(SEM_NOGPFAULTERRORBOX);
 unsigned cases{};
 std::array<uint32_t,35> offsets{};offsets[0]=0;offsets[1]=0xc;offsets[2]=0x14;
 for(unsigned i=0;i<16;++i){offsets[i+3]=0x40+i*4;offsets[i+19]=0x80+i*4;}
 for(uint32_t offset:offsets){
  Seed398();Publish398();Mutate398(Bank398,offset);
  vehicle_map317::Projection old{};assert(BankProjection317(0,1,old)&&old==nativeBoard317.slots[0].projection);
  draw();assert(!device317.outputCars);++cases;
  Seed398();const auto token=prepare();assert(token);Mutate398(Native398,offset);
  assert(!Exclude(9,100,2));FinishPass317(token);assert(!prepare());++cases;
  Seed398();Mutate398(Bank398,offset);
  // The bank copy observer must refuse a changed native projection even if
  // every historical packet-equality field remains identical.
  put(Stack317Address,uint32_t(vehicle_map317::DeferredRowsRva));
  put(Stack317Address+4,uint32_t(vehicle_map317::NativeRowsRva));put(Stack317Address+8,uint32_t(0x880));
  SafetyHookContext copied{0,Stack317Address,0};Copied317(copied);assert(!bankBoards317[0].slots[0].valid);++cases;
  Seed398();Publish398();mutationOffset398=offset;validationInterleave317=Race398;draw();assert(!device317.outputCars);++cases;
 }
 // Cached/uncached warped slots keep their native mode. Perspective with a
 // cache entry and unknown layouts cannot be authorized by this adapter.
 for(int32_t cache:{-1,0,15}){Seed398(0,cache);Publish398();++cases;}
 Seed398();std::array<uint8_t,vehicle_map317::MapStride> row{};assert(Copy(Native398,row));
 const auto store=[&](size_t at,uint32_t value){std::memcpy(row.data()+at,&value,4);};
 const auto original=row;
 const auto refuses=[&]{modern_map398::Geometry result{};result.type=1234;assert(!modern_map398::Decode(row,result)&&result.type==1234);++cases;row=original;};
 store(0,1);refuses();store(0xf0,0);refuses();store(0xf0,16);refuses();store(0xc,0);refuses();store(0x14,0x7fc00000);refuses();
 for(size_t at:{size_t(0x40),size_t(0x80)}){store(at,0x7f800000);refuses();std::fill_n(row.begin()+at,64,uint8_t{});refuses();}
 modern_map398::Geometry untouched{};untouched.type=1234;assert(!modern_map398::Decode(std::span(row).first(0x10f),untouched)&&untouched.type==1234);++cases;
 // A native texture reset still invalidates a fully matching geometry record.
 Seed398();Publish398();SafetyHookContext reset{};ResourceChanged317(reset);draw();assert(!device317.outputCars);++cases;
 // Intentional brightness animation does not change native map geometry or
 // the omitted-body mask. Continue to honor the genuine content certificate.
 Seed398();Publish398();packet317.mIntensity=4;packet();draw();assert(device317.outputCars==1);++cases;
 std::printf("modern-map398 production source/exclusion/copy/content/consumer cases=%u: PASS (no game or GPU execution)\n",cases);
 return 0;
}
