// Only the private validation copy is normalized. Every live hook, callback,
// native continuation and argument contract must remain authenticated.
std::vector<uint8_t> ReadGuardedRange403(uintptr_t address,size_t size){
 auto bytes=ReadMemory(address,size);if(!modernBackend402)return bytes;
 const auto contains=[&](uint32_t site,size_t length){return address<=game+site&&address+size>=game+site+length;};
 if(contains(0x6bd2c0,7)){
  const auto slot=ReadMemory(ModernBackend402::orderedBinding403,8);
  const auto trampoline=U32(slot.data());Require(U32(slot.data()+4)==17,"modern403_ordered_allocation_changed");
  VerifyBranch(0x6bd2c0,ModernBackend402::ordered403,false,7);
  const auto body=ReadMemory(trampoline,17);
  Require(!std::memcmp(body.data(),original->bytes.data()+0x6bd2c0,7)&&body[7]==0xe9&&uint32_t(trampoline+12+U32(body.data()+8))==game+0x6bd2c7,"modern403_ordered_continuation_changed");
  const auto native=ReadMemory(game+0x6bd2c0,7);
  Require(uint32_t(game+0x6bd2c5+U32(native.data()+1))==trampoline+12&&body[12]==0xe9&&uint32_t(trampoline+17+U32(body.data()+13))==ff+ModernBackend402::ordered403,"modern403_ordered_relay_changed");
  std::copy_n(original->bytes.data()+0x6bd2c0,7,bytes.data()+(game+0x6bd2c0-address));
 }
 if(contains(0x97837d,5)){
  VerifyBranch(0x97837d,ModernBackend402::setupCallback403,true,5);
  std::copy_n(original->bytes.data()+0x97837d,5,bytes.data()+(game+0x97837d-address));
 }
 return bytes;
}
