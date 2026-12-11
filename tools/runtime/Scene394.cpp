// Temporary opt-in scene driver for controlled local tests. Uses Aru's ScriptHook SDK, not shipped.
// No render hooks, save operations, shadow controls, or native memory patches.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdio>
#include <cmath>
#include <cstring>
#include <string>
#include <type_traits>
#include <stdexcept>
#include <limits>
#include "ScriptThread.h"
#include "ScriptHookManager.h"
#include "Game.h"
#include "NativeContext.h"

static wchar_t expected[32768]{},ini[32768]{},logPath[32768]{};
static void Log(const char* stage,const char* detail="") {
 FILE* f=nullptr;if(!_wfopen_s(&f,logPath,L"a")&&f){fprintf(f,"%llu %s %s\n",GetTickCount64(),stage,detail);fclose(f);}
}
template<class R=void,class... Args> static R Call(const char* name,Args... args) {
 auto fn=reinterpret_cast<void(__cdecl*)(NativeContext*)>(Game::GetNativeAddress(name));
 if(!fn)throw std::runtime_error(name);
 NativeContext c{};(c.Push(args),...);fn(&c);
 if constexpr(std::is_void_v<R>){(void)c.GetResult<u32>();}else return c.GetResult<R>();
}
static float Number(const wchar_t* key,float fallback) {
 wchar_t value[64]{};GetPrivateProfileStringW(L"scene",key,L"",value,64,ini);
 if(!value[0])return fallback;const float v=static_cast<float>(_wtof(value));
 if(!std::isfinite(v))throw std::runtime_error("nonfinite scene coordinate");return v;
}
class Scene394 final:public ScriptThread {
 unsigned stage=0,car=0,oldCar=0,ped=0,player=0,cam=0,hour=0,minute=0,weather=0;
 ULONGLONG deadline=0,poll=0;float oldX=0,oldY=0,oldZ=0,oldHeading=0,x=0,y=0,z=0,heading=0;
 std::wstring lastAction;bool saved=false,simulationFrozen=false;
 unsigned model=0xc1e908d2u; // SDK MODEL_BANSHEE.
 void NativeCamera() {
  if(cam&&Call<bool>("DOES_CAM_EXIST",cam)){
   Call("ACTIVATE_SCRIPTED_CAMS",false,false);Call("SET_CAM_ACTIVE",cam,false);
   Call("SET_CAM_PROPAGATE",cam,false);Call("DESTROY_CAM",cam);
  }
  cam=0;
 }
 void View() {
  if(!cam)Call("CREATE_CAM",14u,&cam);
  if(!cam)throw std::runtime_error("no scene camera");
  const float angle=Number(L"CameraHeading",heading),distance=Number(L"CameraDistance",7.f);
  const float height=Number(L"CameraHeight",2.f),pitch=Number(L"CameraPitch",-7.f),fov=Number(L"CameraFov",60.f);
  if(distance<1||distance>30||height<.1f||height>20||pitch<-80||pitch>80||fov<20||fov>100)
   throw std::runtime_error("invalid scene camera controls");
  const bool fixedOrigin=GetPrivateProfileIntW(L"scene",L"FixedCameraOrigin",0,ini)!=0;
  const float originX=fixedOrigin?Number(L"CameraOriginX",x):x,originY=fixedOrigin?Number(L"CameraOriginY",y):y,originZ=fixedOrigin?Number(L"CameraOriginZ",z):z;
  constexpr float radians=3.14159265358979323846f/180.f;
  if(GetPrivateProfileIntW(L"scene",L"CameraAbsolute",0,ini))
   Call("SET_CAM_POS",cam,Number(L"CameraX",originX),Number(L"CameraY",originY),Number(L"CameraZ",originZ+height));
  else Call("SET_CAM_POS",cam,originX+std::sin(angle*radians)*distance,originY-std::cos(angle*radians)*distance,originZ+height);
  Call("SET_CAM_ROT",cam,pitch,0.f,angle);Call("SET_CAM_FOV",cam,fov);
  Call("SET_CAM_ACTIVE",cam,true);Call("SET_CAM_PROPAGATE",cam,true);Call("ACTIVATE_SCRIPTED_CAMS",true,true);
 }
 void Restore() {
  if(!saved)return;
  if(simulationFrozen){Call("SET_TIME_SCALE",1.f);simulationFrozen=false;}
  NativeCamera();
  Call("FREEZE_CHAR_POSITION",ped,false);
  if(oldCar&&Call<bool>("DOES_VEHICLE_EXIST",oldCar))Call("WARP_CHAR_INTO_CAR",ped,oldCar);
  else {Call("SET_CHAR_COORDINATES",ped,oldX,oldY,oldZ);Call("SET_CHAR_HEADING",ped,oldHeading);}
  if(car&&Call<bool>("DOES_VEHICLE_EXIST",car)){Call("FREEZE_CAR_POSITION",car,false);Call("DELETE_CAR",&car);}
  Call("RELEASE_TIME_OF_DAY");Call("SET_TIME_OF_DAY",hour,minute);
  Call("RELEASE_WEATHER");Call("FORCE_WEATHER_NOW",weather);Call("RELEASE_WEATHER");
  Call("MARK_MODEL_AS_NO_LONGER_NEEDED",model);saved=false;stage=4;Log("RESTORED");
 }
 void Setup() {
  Call("GET_CHAR_COORDINATES",ped,&oldX,&oldY,&oldZ);Call("GET_CHAR_HEADING",ped,&oldHeading);
  Call("GET_TIME_OF_DAY",&hour,&minute);Call("GET_CURRENT_WEATHER",&weather);
  if(Call<bool>("IS_CHAR_IN_ANY_CAR",ped))Call("GET_CAR_CHAR_IS_USING",ped,&oldCar);
  char detail[256]{};sprintf_s(detail,"original=(%.6f,%.6f,%.6f) heading=%.6f time=%u:%u weather=%u oldCar=%u",oldX,oldY,oldZ,oldHeading,hour,minute,weather,oldCar);Log("SAVED",detail);
  wchar_t modelText[64]{};GetPrivateProfileStringW(L"scene",L"Model",L"0xc1e908d2",modelText,64,ini);
  wchar_t* modelEnd=nullptr;const auto modelValue=_wcstoui64(modelText,&modelEnd,0);
  if(modelEnd==modelText||*modelEnd||!modelValue||modelValue>UINT32_MAX)throw std::runtime_error("invalid vehicle model hash");
  model=static_cast<unsigned>(modelValue);
  saved=true;x=Number(L"X",-230.9f);y=Number(L"Y",267.3f);z=Number(L"Z",15.f);heading=Number(L"Heading",180.f);
  Call("REQUEST_MODEL",model);Call("REQUEST_COLLISION_AT_POSN",x,y,z);
  deadline=GetTickCount64()+15000;stage=2;Log("MODEL_REQUESTED");
 }
 void Conditions() {
  const auto h=GetPrivateProfileIntW(L"scene",L"Hour",21,ini);
  const auto m=GetPrivateProfileIntW(L"scene",L"Minute",0,ini);
  if(h>23||m>59)throw std::runtime_error("invalid test clock");
  Call("RELEASE_TIME_OF_DAY");Call("SET_TIME_OF_DAY",h,m);Call("FORCE_TIME_OF_DAY",h,m);
  Call("FORCE_WEATHER_NOW",1u);
  unsigned actualH=99,actualM=99,actualWeather=99;
  Call("GET_TIME_OF_DAY",&actualH,&actualM);Call("GET_CURRENT_WEATHER",&actualWeather);
  char detail[160]{};sprintf_s(detail,"requested=%u:%02u actual=%u:%02u weather=%u",h,m,actualH,actualM,actualWeather);
  Log("CONDITIONS",detail);
 }
 void Load() {
  Conditions();
  Call("SET_CHAR_COORDINATES",ped,x,y,z);Call("FREEZE_CHAR_POSITION",ped,true);
  Call("REQUEST_COLLISION_AT_POSN",x,y,z);Call("LOAD_SCENE",x,y,z);
  deadline=GetTickCount64()+15000;poll=GetTickCount64()+2000;stage=5;Log("COLLISION_WARMUP");
 }
 void Place() {
  float ground=std::numeric_limits<float>::quiet_NaN();
  const auto found=Call<unsigned>("GET_GROUND_Z_FOR_3D_COORD",x,y,1000.f,&ground);
  if(!std::isfinite(ground)||ground<-50||ground>1000||(!found&&ground==0.f)){
   if(GetTickCount64()>deadline)throw std::runtime_error("no validated ground after collision warmup");
   poll=GetTickCount64()+500;return;
  }
  char diagnostic[128]{};sprintf_s(diagnostic,"native_result=%u ground=%.6f",found,ground);Log("GROUND",diagnostic);
  z=ground+.7f;Call("CREATE_CAR",model,x,y,z,&car,true);
  if(!car||!Call<bool>("DOES_VEHICLE_EXIST",car))throw std::runtime_error("car creation failed");
  Call("SET_CAR_HEADING",car,heading);Call("SET_CAR_ON_GROUND_PROPERLY",car);
  Call("WARP_CHAR_INTO_CAR",ped,car);Call("FREEZE_CHAR_POSITION",ped,false);Call("SET_CAR_ENGINE_ON",car,true,true);
  Call("FORCE_CAR_LIGHTS",car,2u);Call("FREEZE_CAR_POSITION",car,true);
  Call("SET_CAR_CAN_BE_DAMAGED",car,false);
  View();
  char detail[256]{};sprintf_s(detail,"xyz=(%.6f,%.6f,%.6f) ground=%.6f car=%u cam=%u heading=%.3f clock=see_CONDITIONS headlights=forced_on traffic=unchanged",x,y,z,ground,car,cam,heading);Log("READY",detail);
  stage=3;
 }
protected:
 void RunTick() override {
  try {
   if(!stage){
    wchar_t path[32768]{};GetModuleFileNameW(nullptr,path,32768);
    GetPrivateProfileStringW(L"scene",L"GameExecutable",L"",expected,32768,ini);
    if(!expected[0]){stage=4;return;}
    if(_wcsicmp(path,expected)||GetPrivateProfileIntW(L"scene",L"Enabled",0,ini)!=1){stage=4;return;}
    Log("START",ScriptHookManager::GetScriptHookVersionIdentifier());Log("HELPER","scene399 set_clock_then_force optional_fixed_camera_origin");stage=1;
   }
   if(stage==1){
    player=Call<unsigned>("CONVERT_INT_TO_PLAYERINDEX",Call<unsigned>("GET_PLAYER_ID"));
    if(!Call<bool>("IS_PLAYER_PLAYING",player))return;
    Call("GET_PLAYER_CHAR",player,&ped);if(!ped||!Call<bool>("DOES_CHAR_EXIST",ped))return;
    Setup();return;
   }
   if(stage==2){if(Call<bool>("HAS_MODEL_LOADED",model))Load();else if(GetTickCount64()>deadline)throw std::runtime_error("model timeout");return;}
   if(stage==5){if(GetTickCount64()>=poll)Place();return;}
   // No file I/O or game-native calls between the low-frequency control polls.
   if(stage!=3||GetTickCount64()<poll)return;poll=GetTickCount64()+1000;
   wchar_t action[64]{};GetPrivateProfileStringW(L"scene",L"Action",L"",action,64,ini);
   if(lastAction==action)return;lastAction=action;
   if(lastAction==L"restore")Restore();
   else if(lastAction==L"lights-off"){Call("FORCE_CAR_LIGHTS",car,1u);Log("CONTROL_LIGHTS_OFF");}
   else if(lastAction==L"lights-on"){Call("FORCE_CAR_LIGHTS",car,2u);Log("CONTROL_LIGHTS_ON");}
   else if(lastAction==L"day"){Call("FORCE_TIME_OF_DAY",12u,0u);Log("CONTROL_DAY");}
   else if(lastAction==L"night"||lastAction==L"conditions"){Conditions();}
   else if(lastAction==L"freeze"){Call("SET_TIME_SCALE",0.f);simulationFrozen=true;Log("SIMULATION_FROZEN","visual/control comparison only; not a moving-traffic60FPS proof");}
   else if(lastAction==L"unfreeze"){Call("SET_TIME_SCALE",1.f);simulationFrozen=false;Log("SIMULATION_RUNNING");}
   else if(lastAction==L"inspect"){
    float px=0,py=0,pz=0;Call("GET_CHAR_COORDINATES",ped,&px,&py,&pz);
    unsigned h=99,m=99,w=99;Call("GET_TIME_OF_DAY",&h,&m);Call("GET_CURRENT_WEATHER",&w);
    float speed=0;Call("GET_CAR_SPEED",car,&speed);
    unsigned interior{};Call("GET_INTERIOR_FROM_CHAR",ped,&interior);
    const auto* zone=Call<const char*>("GET_NAME_OF_ZONE",px,py,pz);
    char detail[256]{};sprintf_s(detail,"char=(%.6f,%.6f,%.6f) car=%u camera=%u time=%u:%02u weather=%u speed_m_s=%.6f interior=%u zone=%.32s",px,py,pz,car,cam,h,m,w,speed,interior,zone?zone:"");Log("INSPECT",detail);
   }
   else if(lastAction==L"repair"){
    Call("FIX_CAR",car);Call("SET_CAR_CAN_BE_DAMAGED",car,false);Call("SET_CAR_ENGINE_ON",car,true,true);Call("FORCE_CAR_LIGHTS",car,2u);Log("CONTROL_REPAIR");
   }
   else if(lastAction==L"walk-place"){
    x=Number(L"X",x);y=Number(L"Y",y);z=Number(L"Z",z);heading=Number(L"Heading",heading);
    Call("WARP_CHAR_FROM_CAR_TO_COORD",ped,x,y,z);Call("SET_CHAR_COORDINATES",ped,x,y,z);Call("SET_CHAR_HEADING",ped,heading);
    Call("FREEZE_CHAR_POSITION",ped,true);Call("REQUEST_COLLISION_AT_POSN",x,y,z);Call("LOAD_SCENE",x,y,z);View();Log("CONTROL_WALK_PLACE");
   }
   else if(lastAction==L"drive"){
    const float speed=Number(L"Speed",0.f);if(speed<0||speed>45)throw std::runtime_error("invalid driving speed");
    NativeCamera();Call("FREEZE_CAR_POSITION",car,false);Call("SET_CAR_FORWARD_SPEED",car,speed);Log("CONTROL_DRIVE");
   }
   else if(lastAction==L"park"){
    Call("SET_CAR_FORWARD_SPEED",car,0.f);Call("FREEZE_CAR_POSITION",car,true);
    Call("GET_CAR_COORDINATES",car,&x,&y,&z);Call("GET_CAR_HEADING",car,&heading);View();Log("CONTROL_PARK");
   }
   else if(lastAction==L"view"){
    Call("GET_CAR_COORDINATES",car,&x,&y,&z);Call("GET_CAR_HEADING",car,&heading);View();Log("CONTROL_VIEW");
   }
   else if(lastAction==L"place"){
    x=Number(L"X",x);y=Number(L"Y",y);z=Number(L"Z",z);heading=Number(L"Heading",heading);
    Call("FREEZE_CHAR_POSITION",ped,false);Call("WARP_CHAR_INTO_CAR",ped,car);
    Call("SET_CAR_COORDINATES",car,x,y,z);Call("SET_CAR_HEADING",car,heading);Call("LOAD_SCENE",x,y,z);
    Call("SET_CAR_ON_GROUND_PROPERLY",car);Call("FORCE_CAR_LIGHTS",car,2u);
    View();Log("CONTROL_PLACE");
   }
  }catch(const std::exception& e){Log("FAILED",e.what());stage=4;try{Restore();}catch(...){Log("RESTORE_REFUSED");}}
 }
};
static Scene394 scene;
BOOL APIENTRY DllMain(HMODULE module,DWORD reason,LPVOID) {
 if(reason==DLL_PROCESS_ATTACH){
  const auto n=GetModuleFileNameW(module,ini,32768);if(!n||n>=32760)return FALSE;
  auto* extension=wcsrchr(ini,L'.');if(!extension)return FALSE;
  wcscpy_s(extension,32768-size_t(extension-ini),L".ini");
  wcscpy_s(logPath,ini);extension=wcsrchr(logPath,L'.');wcscpy_s(extension,32768-size_t(extension-logPath),L".log");
  DisableThreadLibraryCalls(module);ScriptHookManager::RegisterThread(&scene,module);
 }
 return TRUE;
}
