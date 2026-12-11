// Public ASI Settings 1.0 ABI prefix, documented by FusionFixUtils/asi_settings.
// Read only; never inspect CSettings' private layout or force upstream values.
namespace ModernBackend402 {
struct ApiPrefix {uint32_t size,version;const char* plugin;int32_t(__cdecl* Get)(const char*,char*,uint32_t);};
static_assert(sizeof(ApiPrefix)==16);
std::unique_ptr<pe::Image> image;
fusion_native394::Submission submission;
fusion_discovery218::Result frameOverlay;
ApiPrefix api{};HMODULE pinned{};
uint32_t submittedTarget403{};
uint32_t traffic403{},flags403{},entity403{},effect403{};
uint32_t ordered403{},orderedBinding403{},setupCallback403{},poolBody403{},poolCallback403{};
bool managerContract403{};
void ValidateEffect403(){
 const auto call=ReadMemory(game+0x81e1a4,5);
 Require(call[0]==0xe8&&uint32_t(game+0x81e1a9+U32(call.data()+1))==uint32_t(ff+effect403),"modern403_effect_call_changed");
}
bool extra{},head{},vehicle{};uint32_t lastRead{};
bool Code(uintptr_t at,size_t n){
 if(!image||at<ff||!fusion_discovery218::Section(*image,uint32_t(at-ff),n,IMAGE_SCN_MEM_READ|IMAGE_SCN_MEM_EXECUTE))return false;
 const auto live=ReadMemory(at,n);return !std::memcmp(live.data(),image->bytes.data()+at-ff,n);
}
bool ReadSettings(){
 bool values[3]{};unsigned i{};
 for(const auto* key:{"SHADOWS.StreetlightShadows","SHADOWS.HeadlightShadows","SHADOWS.VehicleNightShadows"}){
  char text[16]{};const auto length=api.Get(key,text,sizeof(text));
  if(length!=1||text[0]<'0'||text[0]>'3'||text[1])return false;
  values[i++]=text[0]!='0';
 }
 extra=values[0];head=values[1];vehicle=values[2];lastRead=GetTickCount();return true;
}
void Settings(){
 Require(image!=nullptr,"modern402_image_missing");
 const auto get=GetProcAddress(reinterpret_cast<HMODULE>(ff),"AsiSettings_GetApi");
 Require(get&&Code(uintptr_t(get),16),"modern402_public_settings_export_changed");
 using Getter=const ApiPrefix*(__cdecl*)(uint32_t);const auto* table=reinterpret_cast<Getter>(get)(1000);
 Require(table&&uintptr_t(table)>=ff&&fusion_discovery218::Section(*image,uint32_t(uintptr_t(table)-ff),sizeof(api),IMAGE_SCN_MEM_READ),"modern402_public_settings_table_invalid");
 const auto bytes=ReadMemory(uintptr_t(table),sizeof(api));std::memcpy(&api,bytes.data(),sizeof(api));
 Require(api.size>=sizeof(api)&&(api.version<1000||api.version/1000==1)&&api.Get&&Code(uintptr_t(api.Get),16),"modern402_public_settings_abi_invalid");
 Require(ReadSettings(),"modern402_public_settings_unavailable");
 Require(GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_PIN|GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,reinterpret_cast<LPCWSTR>(ff),&pinned)&&uintptr_t(pinned)==ff,"modern402_module_pin_failed");
}
bool Discover(const std::vector<uint8_t>& raw,uint32_t process){
 auto candidate=std::make_unique<pe::Image>(raw,ff);
 // This is a distinct instruction contract, not an old release label applied
 // to modern native allocation or to a guessed private settings structure.
 try{submission=fusion_native394::DiscoverSubmission(*candidate);}catch(const std::exception&){return false;}
 Require(process>=ff&&fusion_discovery218::Section(*candidate,uint32_t(process-ff),16,IMAGE_SCN_MEM_EXECUTE),"modern402_process_owner_invalid");
 const auto installed=fusion_submit275::ReadInstalled(*candidate,uint32_t(game),original->bytes,uint32_t(game+fusionfix::shadows::ce::SubmitRva),{0x63dfeau,0x63e1cau,0x63dfffu,0x63e1dfu},[](uint32_t at,size_t n){return ReadMemory(at,n);});
 submission=fusion_native394::DiscoverSubmission(*candidate,&installed);
 fusion_native394::ValidateSubmissionLive(*candidate,submission,uint32_t(game+fusionfix::shadows::ce::SubmitRva),[](uint32_t at,size_t n){return ReadMemory(at,n);});
 fusion_discovery218::BindFrame(*candidate,frameOverlay,uint32_t(game),fusionfix::shadows::ce::FrameCounterRva,std::span<const uint8_t>(original->bytes.data()+0x4d0f82,6),MidStubTemplate,[](uint32_t at,size_t n){return ReadMemory(at,n);});
 fusion_discovery218::ValidateLive(*candidate,frameOverlay,[](uint32_t at,size_t n){return ReadMemory(at,n);});
 const auto copy=fusion_discovery218::Match(*candidate,fusion_copy403::copyPattern);
 const auto allocation=U32(candidate->bytes.data()+copy+0x56);
 Require(allocation>=ff&&fusion_discovery218::Section(*candidate,allocation-uint32_t(ff),8,IMAGE_SCN_MEM_READ|IMAGE_SCN_MEM_WRITE),"modern403_copy_binding_invalid");
 Require(U32(candidate->bytes.data()+copy+0x67)==allocation+4,"modern403_copy_size_binding_disagrees");
 const auto liveCopy=ReadMemory(ff+copy,sizeof(fusion_copy403::copy_bytes));
 Require(!std::memcmp(liveCopy.data(),candidate->bytes.data()+copy,liveCopy.size()),"modern403_copy_callback_changed");
 modernCopy403={"instruction-discovered",copy,allocation-uint32_t(ff),sizeof(fusion_copy403::copy_bytes),0x55,0x6e};
 traffic403=fusion_discovery218::Match(*candidate,fusion_copy403::trafficPattern);
 flags403=fusion_discovery218::Match(*candidate,fusion_copy403::flagsPattern);
 entity403=fusion_discovery218::Match(*candidate,fusion_copy403::entityPattern);
 effect403=fusion_discovery218::Match(*candidate,fusion_copy403::effectPattern);
 ordered403=fusion_discovery218::Match(*candidate,fusion_copy403::orderedPattern);
 orderedBinding403=U32(candidate->bytes.data()+ordered403+0x67);
 Require(orderedBinding403>=ff&&fusion_discovery218::Section(*candidate,orderedBinding403-uint32_t(ff),8,IMAGE_SCN_MEM_READ|IMAGE_SCN_MEM_WRITE)&&U32(candidate->bytes.data()+ordered403+0x78)==orderedBinding403+4,"modern403_ordered_binding_invalid");
 setupCallback403=fusion_discovery218::Match(*candidate,fusion_owner396::setupCallbackPattern);
 poolBody403=fusion_discovery218::Match(*candidate,fusion_copy403::poolPattern);poolCallback403=fusion_discovery218::Thunk(*candidate,poolBody403,"modern_pool403");
 for(const auto range:{fusion_discovery218::Range{traffic403,sizeof(fusion_copy403::traffic_bytes)},fusion_discovery218::Range{flags403,sizeof(fusion_copy403::flags_bytes)},fusion_discovery218::Range{entity403,sizeof(fusion_copy403::entity_bytes)},fusion_discovery218::Range{effect403,sizeof(fusion_copy403::effect_bytes)},fusion_discovery218::Range{ordered403,sizeof(fusion_copy403::ordered_bytes)},fusion_discovery218::Range{setupCallback403,sizeof(fusion_owner396::setupCallback_bytes)},fusion_discovery218::Range{poolBody403,sizeof(fusion_copy403::pool_bytes)},fusion_discovery218::Range{poolCallback403,5}}){
  const auto actual=ReadMemory(ff+range.rva,range.size);
  Require(!std::memcmp(actual.data(),candidate->bytes.data()+range.rva,range.size),"modern403_light_callback_changed");
 }
 const auto effectBinding=U32(candidate->bytes.data()+effect403+0x18a);
 Require(effectBinding>=ff&&fusion_discovery218::Section(*candidate,effectBinding-uint32_t(ff),4,IMAGE_SCN_MEM_READ|IMAGE_SCN_MEM_WRITE),"modern403_effect_binding_invalid");
 const auto effectTarget=ReadMemory(effectBinding,4);
 Require(U32(effectTarget.data())==game+0x81e200,"modern403_effect_delegate_changed");
 ValidateEffect403();
 image=std::move(candidate);Settings();modernBackend402=true;layout=nullptr;fusionModule213Authenticated=true;
 Event(1,"MODERN_BACKEND402","submission=validated public_settings=read_only native_allocator=upstream legacy_cache_policy=not_installed");return true;
}
template<class VerifyFrame> std::vector<uint8_t> Normalize(std::vector<uint8_t> live,VerifyFrame verifyFrame){
 Require(image&&modernBackend402,"modern402_normalization_without_discovery");
 (void)fusion_submit275::ReadInstalled(*image,uint32_t(game),original->bytes,uint32_t(game+fusionfix::shadows::ce::SubmitRva),{0x63dfeau,0x63e1cau,0x63dfffu,0x63e1dfu},[](uint32_t at,size_t n){return ReadMemory(at,n);});
 for(const auto rva:{0x63dfeau,0x63e1cau,0x63dfffu,0x63e1dfu})std::copy_n(original->bytes.begin()+rva,5,live.begin()+rva);
 if(frameOverlay.frame){verifyFrame(0x4d0f82,frameOverlay.frame,6);std::copy_n(original->bytes.begin()+0x4d0f82,6,live.begin()+0x4d0f82);}
 verifyFrame(0x63e059,traffic403,5);std::copy_n(original->bytes.begin()+0x63e059,5,live.begin()+0x63e059);
 verifyFrame(0x81db60,entity403,6);std::copy_n(original->bytes.begin()+0x81db60,6,live.begin()+0x81db60);
 verifyFrame(0x81e615,flags403,6);std::copy_n(original->bytes.begin()+0x81e615,6,live.begin()+0x81e615);
 ValidateEffect403();std::copy_n(original->bytes.begin()+0x81e1a4,5,live.begin()+0x81e1a4);
 return live;
}
void Poll() noexcept;
bool BindSubmission403(uint32_t callback) noexcept {
 if(!image||!modernBackend402||!callback||submittedTarget403)return false;
 const auto address=ff+submission.nativeBinding;MEMORY_BASIC_INFORMATION memory{};
 if(!VirtualQuery(reinterpret_cast<void*>(address),&memory,sizeof(memory))||memory.State!=MEM_COMMIT||memory.Type!=MEM_IMAGE||uintptr_t(memory.AllocationBase)!=ff||(memory.Protect&(PAGE_GUARD|PAGE_NOACCESS)))return false;
 const auto protection=memory.Protect&0xff;if(protection!=PAGE_READWRITE&&protection!=PAGE_WRITECOPY)return false;
 if(address<uintptr_t(memory.BaseAddress)||address+4>uintptr_t(memory.BaseAddress)+memory.RegionSize)return false;
 const auto originalTarget=uint32_t(game+fusionfix::shadows::ce::SubmitRva);
 if(uint32_t(InterlockedCompareExchange(reinterpret_cast<volatile LONG*>(address),LONG(callback),LONG(originalTarget)))!=originalTarget)return false;
 submittedTarget403=callback;return true;
}
void ReleaseSubmission403() noexcept {
 if(!submittedTarget403)return;
 const auto address=ff+submission.nativeBinding;MEMORY_BASIC_INFORMATION memory{};
 if(VirtualQuery(reinterpret_cast<void*>(address),&memory,sizeof(memory))&&memory.State==MEM_COMMIT&&memory.Type==MEM_IMAGE&&uintptr_t(memory.AllocationBase)==ff&&!(memory.Protect&(PAGE_GUARD|PAGE_NOACCESS))&&((memory.Protect&0xff)==PAGE_READWRITE||(memory.Protect&0xff)==PAGE_WRITECOPY)){
  (void)InterlockedCompareExchange(reinterpret_cast<volatile LONG*>(address),LONG(uint32_t(game+fusionfix::shadows::ce::SubmitRva)),LONG(submittedTarget403));submittedTarget403=0;
 }
}
}
