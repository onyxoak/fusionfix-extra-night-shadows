#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "MenuStartupReadiness300.hpp"
#include <array>
#include <atomic>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <mutex>
#include <stdexcept>
#include <string>
#include <vector>

unsigned prepareCalls{},refuseCalls{},reads{},sleeps{};bool prepareThrows{};
menu_startup300::Entry observed=menu_startup300::Entry::Chained;
uint64_t clock300{};
DWORD WINAPI Config300(LPCWSTR,LPCWSTR,INT,LPCWSTR){return 1;}
ULONGLONG WINAPI Clock300(){clock300+=500;return clock300;}
void WINAPI Sleep300(DWORD){++sleeps;}
namespace native_ui117 {
struct Preserve {~Preserve(){}};
std::atomic<bool> active{false};std::once_flag once;
struct Memory {
 bool Read(uint32_t,void* target,size_t bytes){
  ++reads;if(observed==menu_startup300::Entry::Unreadable)return false;
  std::memset(target,0,bytes);
  if(observed==menu_startup300::Entry::Chained)static_cast<uint8_t*>(target)[0]=0xe9;
  if(observed==menu_startup300::Entry::Changed)static_cast<uint8_t*>(target)[0]=0xcc;
  return true;
 }
} memory;
namespace image117::onyxoak::pe {
std::filesystem::path ModulePath(HMODULE){return L"fixture300.asi";}
std::vector<uint8_t> Read(const std::filesystem::path&){return std::vector<uint8_t>(0x4d0000);}
struct Image {std::vector<uint8_t> bytes;Image(const std::vector<uint8_t>& raw,uintptr_t):bytes(raw){}};
}
void Prepare(uintptr_t,const uint8_t*,size_t,HMODULE){++prepareCalls;if(prepareThrows)throw std::runtime_error("fixture refusal");active=true;}
void Refuse(){++refuseCalls;active=false;}
}
namespace preset117 {
HMODULE module{};
struct Startup {bool ownBackend=true;} startup;
void MenuEvent233(const char*,const char*){}
#define GetPrivateProfileIntW Config300
#define GetTickCount64 Clock300
#define Sleep Sleep300
#define NATIVE117_EXTRACT_STARTUP300
#include <native-graphics-runtime117-extracted.inc>
#undef NATIVE117_EXTRACT_STARTUP300
#undef Sleep
#undef GetTickCount64
#undef GetPrivateProfileIntW
}
int main(int argc,char** argv){
 assert(argc==2);const std::string mode=argv[1];
 if(mode=="native")observed=menu_startup300::Entry::Native;
 if(mode=="changed")observed=menu_startup300::Entry::Changed;
 if(mode=="throw")prepareThrows=true;
 const auto result=preset117::FrontendOnly117(nullptr);
 if(mode=="changed")assert(result==1&&prepareCalls==0&&reads==1600&&sleeps==400);
 else if(mode=="throw")assert(result==1&&prepareCalls==1&&refuseCalls==1&&!native_ui117::active);
 else {
  assert(result==0&&prepareCalls==1&&!refuseCalls&&native_ui117::active);
  if(mode=="native")assert(preset117::menuAttempts117==40&&sleeps==38);
  else assert(preset117::menuAttempts117==1&&!sleeps);
  preset117::EngineActivated117(0,nullptr,0);assert(prepareCalls==1);
 }
 std::cout<<"PASS actual frontend bootstrap without gameplay: "<<mode<<'\n';
}
