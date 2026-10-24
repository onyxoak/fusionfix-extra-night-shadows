bool VisitOld375(uintptr_t entity,uint32_t type) noexcept {
 if(type!=1||!binding.valid||binding.thread!=GetCurrentThreadId()||!CShadows::pFrameCounter||*CShadows::pFrameCounter!=binding.frame)return false;
 const Preserve preserve;++binding.seen;
 // The pointer is the currently visited native entity, not an asynchronously
 // retained owner. SEH-contained copies retain the native draw on a read fault.
 std::array<uint8_t,0x34> body{};std::array<float,16> matrix{};
 auto read=[](uintptr_t at,void* out,size_t n)noexcept{return at>=0x10000&&at<=UINT32_MAX-n&&Liberty20::CopyLocal(at,out,n);};
 if(!read(entity,body.data(),body.size())){++binding.unknown;return false;}
 uint32_t vt{},pose{},nativeType{};int16_t model{};
 memcpy(&vt,body.data(),4);memcpy(&pose,body.data()+0x20,4);memcpy(&nativeType,body.data()+0x28,4);memcpy(&model,body.data()+0x2e,2);
 const auto entityType=(nativeType>>6)&15;
 if(entityType<1||entityType>4||model<0||model>=31000){++binding.unknown;return false;}
 ++binding.types[entityType-1];
 uint32_t sphere{},info{};std::array<float,8> bounds{};
 if(!read(uintptr_t(vt)+0x5c,&sphere,4)){++binding.unknown;return false;}
 if(nativeBounds229&&sphere==game+0x711140){
  receiver_bounds229::Snapshot value{},again{};
  if(!receiver_bounds229::Capture(read,game,entity,value)){++binding.unknown;return false;}
  if(!receiver_bounds229::Outside(binding.volume,receiver_bounds229::Enclose(value)))return false;
  if(!receiver_bounds229::Capture(read,game,entity,again)||!(value==again)||*CShadows::pFrameCounter!=binding.frame){++binding.unknown;return false;}
  ++binding.culled;++binding.typeCulled[entityType-1];return true;
 }
 if(entityType!=1||sphere!=game+0x6314e0||
    !read(game+0xe95cd8+uint32_t(model)*4,&info,4)||!read(uintptr_t(info)+0x20,bounds.data(),sizeof(bounds))){++binding.unknown;return false;}
 const receiver_cull226::V lo{bounds[0],bounds[1],bounds[2]},hi{bounds[4],bounds[5],bounds[6]};bool reject=false;
 if(pose){
  if(!read(pose,matrix.data(),sizeof(matrix))){++binding.unknown;return false;}
  // Native CEntity transforms use four XYZ vectors at16-byte strides; their
  // padding words are not projective coefficients.6314E0 and the native model
  // transform use precisely these twelve XYZ values. Keep raw padding for the
  // fresh-state comparison, and canonicalize only this numeric local copy.
  auto affine=matrix;affine[3]=affine[7]=affine[11]=0.f;affine[15]=1.f;
  reject=receiver_cull226::OutsideBox(binding.volume,lo,hi,affine);
 }else{
  float p[3]{};memcpy(p,body.data()+0x10,sizeof(p));reject=receiver_cull226::OutsideRotatedOrigin(binding.volume,lo,hi,{p[0],p[1],p[2]});
 }
 if(!reject)return false;
 // Re-read state before omitting a native draw. No persistent entity or model
 // pointer cache; streaming/replacements/poses cannot authorize later frames.
 std::array<uint8_t,0x34> again{};std::array<float,8> againBounds{};uint32_t againInfo{};
 if(!read(entity,again.data(),again.size())||again!=body||!read(game+0xe95cd8+uint32_t(model)*4,&againInfo,4)||againInfo!=info||
    !read(uintptr_t(info)+0x20,againBounds.data(),sizeof(againBounds))||againBounds!=bounds){++binding.unknown;return false;}
 if(pose){std::array<float,16> againMatrix{};if(!read(pose,againMatrix.data(),sizeof(againMatrix))||againMatrix!=matrix){++binding.unknown;return false;}}
 if(*CShadows::pFrameCounter!=binding.frame){++binding.unknown;return false;}
 ++binding.culled;++binding.typeCulled[entityType-1];return true;
}
