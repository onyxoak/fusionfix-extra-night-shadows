// Temporary opt-in scene driver for controlled local tests. Uses Aru's ScriptHook SDK, not shipped.
// No render hooks, save operations, shadow controls, or native memory patches.
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdio>
#include <algorithm>
#include <array>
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
 unsigned pendingModel{};
 unsigned heldHour446{},heldMinute446{};bool holdClock446=false;
 std::wstring lastAction;bool saved=false,simulationFrozen=false,following=false;
 float followDistance=5.f,followHeight=1.5f,followPitch=-5.f;
 struct CameraPose {
  std::array<float,3> position{};
  float pitch{},heading{};
 };
 CameraPose sweepNear{},sweepFar{};
 ULONGLONG sweepStarted{},sweepTravel{},sweepHold{},sweepSample{};
 bool sweepActive=false;
 // Optional424 visual fixture: a separate civilian, never a cloned player.
 // Native ABI references: Aru/HazardX ScriptHookDotNet ScriptingOrig.h and
 // ScriptingDirty.h. Existing SDK attribution/license remains unchanged.
 unsigned actor424{},actorModel424{};bool actorPending424=false,actorWalking424=false;
 ULONGLONG actorDeadline424{},actorSample424{};
 float actorStart424[3]{},actorTarget424[3]{},actorReset424[3]{};
 // Optional owned stationary witness. Niko, the main fixture, actual camera,
 // existing traffic, saves and trainer favourites are never moved by it.
 unsigned witness431{},witnessModel431{};bool witnessPending431{};
 ULONGLONG witnessDeadline431{},witnessPoll431{},witnessUntil431{};
 float witnessPosition431[3]{},witnessHeading431{};
 void WitnessLog431(const char* marker){
  if(!witness431||witness431==car||witness431==oldCar||!Call<bool>("DOES_VEHICLE_EXIST",witness431))throw std::runtime_error("witness431 identity lost");
  float a{},b{},c{},angle{},speed{},qx{},qy{},qz{},qw{};
  Call("GET_CAR_COORDINATES",witness431,&a,&b,&c);Call("GET_CAR_HEADING",witness431,&angle);Call("GET_CAR_SPEED",witness431,&speed);
  Call("GET_VEHICLE_QUATERNION",witness431,&qx,&qy,&qz,&qw);
  char text[320]{};sprintf_s(text,"car=%u model=%u xyz=(%.8f,%.8f,%.8f) angle=%.6f speed=%.6f quat=(%.8f,%.8f,%.8f,%.8f)",witness431,witnessModel431,a,b,c,angle,speed,qx,qy,qz,qw);Log(marker,text);
 }
 void RemoveWitness431(){
  witnessPending431=false;witnessUntil431=0;
  if(witness431){
   if(witness431==car||witness431==oldCar)throw std::runtime_error("witness431 ownership collision");
   if(Call<bool>("DOES_VEHICLE_EXIST",witness431)){Call("FREEZE_CAR_POSITION",witness431,false);Call("DELETE_CAR",&witness431);}
  }
  witness431=0;if(witnessModel431)Call("MARK_MODEL_AS_NO_LONGER_NEEDED",witnessModel431);witnessModel431=0;
 }
 void RequestWitness431(){
  if(witness431||witnessPending431)throw std::runtime_error("remove owned witness431 before replacing it");
  witnessPosition431[0]=Number(L"WitnessX431",-1024.f);witnessPosition431[1]=Number(L"WitnessY431",1587.f);witnessPosition431[2]=Number(L"WitnessZ431",25.f);
  witnessHeading431=Number(L"WitnessHeading431",240.f);
  float px{},py{},pz{};Call("GET_CHAR_COORDINATES",ped,&px,&py,&pz);
  const float dx=witnessPosition431[0]-px,dy=witnessPosition431[1]-py,dz=witnessPosition431[2]-pz;
  if(dx*dx+dy*dy+dz*dz>6400.f)throw std::runtime_error("witness431 outside bounded scene");
  witnessModel431=Call<unsigned>("GET_HASH_KEY","minivan");
  if(!witnessModel431||!Call<bool>("IS_THIS_MODEL_A_CAR",witnessModel431))throw std::runtime_error("witness431 model invalid");
  Call("REQUEST_MODEL",witnessModel431);Call("REQUEST_COLLISION_AT_POSN",witnessPosition431[0],witnessPosition431[1],witnessPosition431[2]);
  witnessPending431=true;witnessDeadline431=GetTickCount64()+15000;witnessPoll431=0;Log("WITNESS431_REQUESTED");
 }
 void WitnessTick431(){
  if(GetTickCount64()<witnessPoll431)return;witnessPoll431=GetTickCount64()+200;
  if(witnessPending431){
   if(GetTickCount64()>witnessDeadline431)throw std::runtime_error("witness431 loading timeout");
   if(!Call<bool>("HAS_MODEL_LOADED",witnessModel431))return;
   float ground=std::numeric_limits<float>::quiet_NaN();const auto found=Call<unsigned>("GET_GROUND_Z_FOR_3D_COORD",witnessPosition431[0],witnessPosition431[1],1000.f,&ground);
   if(!std::isfinite(ground)||ground<-50||ground>1000||(!found&&ground==0.f))return;
   Call("CREATE_CAR",witnessModel431,witnessPosition431[0],witnessPosition431[1],ground+.8f,&witness431,true);
   if(!witness431||!Call<bool>("DOES_VEHICLE_EXIST",witness431))throw std::runtime_error("witness431 creation failed");
   Call("SET_CAR_HEADING",witness431,witnessHeading431);Call("SET_CAR_ON_GROUND_PROPERLY",witness431);Call("FREEZE_CAR_POSITION",witness431,true);
   Call("SET_CAR_CAN_BE_DAMAGED",witness431,false);Call("SET_CAR_ENGINE_ON",witness431,true,true);Call("FORCE_CAR_LIGHTS",witness431,2u);
   Call("CHANGE_CAR_COLOUR",witness431,27u,27u);witnessPending431=false;WitnessLog431("WITNESS431_READY");
  }
  if(witness431&&GetTickCount64()<witnessUntil431)WitnessLog431("WITNESS431_SAMPLE");
 }
 void ActorLog424(const char* marker){
  if(!actor424||actor424==ped||!Call<bool>("DOES_CHAR_EXIST",actor424))throw std::runtime_error("actor424 identity lost");
  float ax{},ay{},az{};Call("GET_CHAR_COORDINATES",actor424,&ax,&ay,&az);
  char text[192]{};sprintf_s(text,"actor=%u model=%u xyz=(%.6f,%.6f,%.6f) walking=%u",actor424,actorModel424,ax,ay,az,unsigned(actorWalking424));Log(marker,text);
 }
 void RemoveActor424(){
  actorWalking424=actorPending424=false;
  if(actor424){
   if(actor424==ped)throw std::runtime_error("actor424 cannot own player");
   if(Call<bool>("DOES_CHAR_EXIST",actor424))Call("DELETE_CHAR",&actor424);
  }
  actor424=0;if(actorModel424)Call("MARK_MODEL_AS_NO_LONGER_NEEDED",actorModel424);actorModel424=0;
 }
 void RequestActor424(){
  if(actor424||actorPending424)throw std::runtime_error("remove existing actor424 before creating another");
  actorStart424[0]=Number(L"ActorX",x);actorStart424[1]=Number(L"ActorY",y);actorStart424[2]=Number(L"ActorZ",z);
  actorTarget424[0]=Number(L"ActorTargetX",actorStart424[0]);actorTarget424[1]=Number(L"ActorTargetY",actorStart424[1]);actorTarget424[2]=Number(L"ActorTargetZ",actorStart424[2]);
  float px{},py{},pz{};Call("GET_CHAR_COORDINATES",ped,&px,&py,&pz);
  const float dx=actorStart424[0]-px,dy=actorStart424[1]-py,dz=actorStart424[2]-pz;
  const float rx=actorTarget424[0]-actorStart424[0],ry=actorTarget424[1]-actorStart424[1],rz=actorTarget424[2]-actorStart424[2];
  if(dx*dx+dy*dy+dz*dz>10000.f||rx*rx+ry*ry+rz*rz>3600.f||std::abs(rz)>10.f)throw std::runtime_error("actor424 route out of bounds");
  // Present in this game's peds.ide; no arbitrary player/model replacement.
  actorModel424=Call<unsigned>("GET_HASH_KEY","M_Y_business_01");
  if(!actorModel424||!Call<bool>("IS_THIS_MODEL_A_PED",actorModel424))throw std::runtime_error("actor424 civilian model invalid");
  Call("REQUEST_MODEL",actorModel424);Call("REQUEST_COLLISION_AT_POSN",actorStart424[0],actorStart424[1],actorStart424[2]);
  actorDeadline424=GetTickCount64()+15000;actorPending424=true;Log("ACTOR424_REQUESTED");
 }
 void ActorTick424(){
  if(actorPending424){
   if(!Call<bool>("HAS_MODEL_LOADED",actorModel424)){if(GetTickCount64()>actorDeadline424)throw std::runtime_error("actor424 model timeout");return;}
   Call("CREATE_CHAR",4u,actorModel424,actorStart424[0],actorStart424[1],actorStart424[2],&actor424,true);
   if(!actor424||actor424==ped||!Call<bool>("DOES_CHAR_EXIST",actor424))throw std::runtime_error("actor424 creation failed");
   Call("SET_BLOCKING_OF_NON_TEMPORARY_EVENTS",actor424,true);Call("FREEZE_CHAR_POSITION",actor424,true);
   Call("GET_CHAR_COORDINATES",actor424,&actorReset424[0],&actorReset424[1],&actorReset424[2]);
   actorPending424=false;ActorLog424("ACTOR424_CREATED");
  }
  if(!actorWalking424||GetTickCount64()<actorSample424)return;actorSample424=GetTickCount64()+100;
  ActorLog424("ACTOR424_SAMPLE");
  float ax{},ay{},az{};Call("GET_CHAR_COORDINATES",actor424,&ax,&ay,&az);
  const float dx=ax-actorTarget424[0],dy=ay-actorTarget424[1];
  if(dx*dx+dy*dy<.16f||GetTickCount64()>actorDeadline424){
   const bool reached=dx*dx+dy*dy<.16f;Call("CLEAR_CHAR_TASKS",actor424);Call("FREEZE_CHAR_POSITION",actor424,true);actorWalking424=false;
   ActorLog424(reached?"ACTOR424_ARRIVED":"ACTOR424_TIMEOUT");
  }
 }
 void WalkActor424(){
  ActorLog424("ACTOR424_PREPARE");Call("CLEAR_CHAR_TASKS",actor424);
  Call("FREEZE_CHAR_POSITION",actor424,false);
  // Native movement mode is recorded, not claimed to guarantee a fixed speed.
  Call("TASK_GO_STRAIGHT_TO_COORD",actor424,actorTarget424[0],actorTarget424[1],actorTarget424[2],2u,15000u);
  actorWalking424=true;actorDeadline424=GetTickCount64()+15000;actorSample424=0;ActorLog424("ACTOR424_WALK");
 }
 void Follow(){
  if(!following||!cam)return;
  float cx{},cy{},cz{},angle{};Call("GET_CAR_COORDINATES",car,&cx,&cy,&cz);Call("GET_CAR_HEADING",car,&angle);
  constexpr float radians=3.14159265358979323846f/180.f;
  Call("SET_CAM_POS",cam,cx+std::sin(angle*radians)*followDistance,cy-std::cos(angle*radians)*followDistance,cz+followHeight);
  Call("SET_CAM_ROT",cam,followPitch,0.f,angle);
 }
 void StopDriving(){following=false;Call("CLEAR_CHAR_TASKS",ped);}
 unsigned model=0xc1e908d2u; // SDK MODEL_BANSHEE.
 unsigned RequestedModel() {
  wchar_t text[64]{};GetPrivateProfileStringW(L"scene",L"Model",L"0xc1e908d2",text,64,ini);
  wchar_t* end=nullptr;const auto value=_wcstoui64(text,&end,0);
  if(end==text||*end||!value||value>UINT32_MAX)throw std::runtime_error("invalid vehicle model hash");
  const auto result=static_cast<unsigned>(value);
  if(!Call<bool>("IS_THIS_MODEL_A_CAR",result))throw std::runtime_error("fixture model is not a car");
  return result;
 }
 void Colours() {
  const auto first=GetPrivateProfileIntW(L"scene",L"Colour1",1,ini),second=GetPrivateProfileIntW(L"scene",L"Colour2",1,ini);
  if(first>133||second>133)throw std::runtime_error("invalid fixture colour index");
  Call("CHANGE_CAR_COLOUR",car,first,second);
 }
 void ReplaceFixture() {
  if(!Call<bool>("HAS_MODEL_LOADED",pendingModel)){
   if(GetTickCount64()>deadline)throw std::runtime_error("fixture model timeout");return;
  }
  // Create first. Only this helper's previous temporary car is removed, after
  // the same player has entered the replacement. Original vehicle stays owned
  // by Restore; there are no save or trainer-favourite operations.
  Call("GET_CAR_COORDINATES",car,&x,&y,&z);Call("GET_CAR_HEADING",car,&heading);
  unsigned replacement{};Call("CREATE_CAR",pendingModel,x,y,z,&replacement,true);
  if(!replacement||!Call<bool>("DOES_VEHICLE_EXIST",replacement))throw std::runtime_error("fixture replacement failed");
  Call("SET_CAR_HEADING",replacement,heading);Call("SET_CAR_ON_GROUND_PROPERLY",replacement);
  Call("WARP_CHAR_INTO_CAR",ped,replacement);Call("DELETE_CAR",&car);car=replacement;
  Call("MARK_MODEL_AS_NO_LONGER_NEEDED",model);model=pendingModel;pendingModel=0;
  Call("SET_CAR_ENGINE_ON",car,true,true);Call("FORCE_CAR_LIGHTS",car,2u);Call("SET_CAR_CAN_BE_DAMAGED",car,false);Call("FREEZE_CAR_POSITION",car,true);
  Colours();View();stage=3;Log("CONTROL_VEHICLE_READY");
 }
 void ApplySweepPose(const CameraPose& pose) {
  Call("SET_CAM_POS",cam,pose.position[0],pose.position[1],pose.position[2]);
  Call("SET_CAM_ROT",cam,pose.pitch,0.f,pose.heading);
 }
 void BeginSweep() {
  if(!cam||!Call<bool>("DOES_CAM_EXIST",cam)||following||Call<bool>("IS_CHAR_IN_ANY_CAR",ped)||
     GetPrivateProfileIntW(L"scene",L"CameraAbsolute",0,ini)!=1)
   throw std::runtime_error("camera sweep requires an existing absolute on-foot view");
  sweepNear={{Number(L"CameraX",x),Number(L"CameraY",y),Number(L"CameraZ",z)},
             Number(L"CameraPitch",-7.f),Number(L"CameraHeading",heading)};
  sweepFar={{Number(L"SweepX",sweepNear.position[0]),Number(L"SweepY",sweepNear.position[1]),
             Number(L"SweepZ",sweepNear.position[2])},
             Number(L"SweepPitch",sweepNear.pitch),Number(L"SweepHeading",sweepNear.heading)};
  float travel=Number(L"SweepSeconds",10.f),hold=Number(L"SweepHoldSeconds",3.f);
  float distanceSquared{};
  for(unsigned i=0;i<sweepNear.position.size();++i){
   const float offset=sweepFar.position[i]-sweepNear.position[i];
   distanceSquared+=offset*offset;
  }
  if(distanceSquared<1.f||distanceSquared>3600.f||travel<4.f||travel>25.f||hold<1.f||hold>10.f||
     std::max(std::abs(sweepNear.pitch),std::abs(sweepFar.pitch))>80.f||
     std::abs(sweepFar.heading-sweepNear.heading)>100.f)
   throw std::runtime_error("camera sweep endpoints or duration out of bounds");
  sweepTravel=static_cast<ULONGLONG>(travel*1000.f);
  sweepHold=static_cast<ULONGLONG>(hold*1000.f);
  sweepStarted=GetTickCount64();
  sweepSample=sweepStarted;
  sweepActive=true;
  Log("SWEEP_STARTED");
 }
 void Sweep() {
  if(!cam||!Call<bool>("DOES_CAM_EXIST",cam))throw std::runtime_error("camera sweep lost camera");
  const ULONGLONG now=GetTickCount64(),elapsed=now-sweepStarted;
  const ULONGLONG returnStart=sweepTravel+sweepHold;
  if(elapsed>=returnStart+sweepTravel){
   ApplySweepPose(sweepNear);
   sweepActive=false;
   Log("SWEEP_DONE");
   return;
  }
  const float phase=elapsed<returnStart
   ? std::min(float(elapsed)/float(sweepTravel),1.f)
   : 1.f-float(elapsed-returnStart)/float(sweepTravel);
  const float amount=phase*phase*(3.f-2.f*phase);
  CameraPose pose{};
  for(unsigned i=0;i<pose.position.size();++i)
   pose.position[i]=std::lerp(sweepNear.position[i],sweepFar.position[i],amount);
  pose.pitch=std::lerp(sweepNear.pitch,sweepFar.pitch,amount);
  pose.heading=std::lerp(sweepNear.heading,sweepFar.heading,amount);
  ApplySweepPose(pose);
  if(now>=sweepSample){
   sweepSample=now+250;
   char detail[192]{};
   sprintf_s(detail,"elapsed_ms=%llu position=(%.6f,%.6f,%.6f) pitch=%.6f heading=%.6f",
    elapsed,pose.position[0],pose.position[1],pose.position[2],pose.pitch,pose.heading);
   Log("SWEEP_COMMAND",detail);
  }
 }
 void NativeCamera() {
  sweepActive=false;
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
  holdClock446=false;
  RemoveActor424();RemoveWitness431();
  StopDriving();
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
  model=RequestedModel();
  saved=true;x=Number(L"X",-230.9f);y=Number(L"Y",267.3f);z=Number(L"Z",15.f);heading=Number(L"Heading",180.f);
  Call("REQUEST_MODEL",model);Call("REQUEST_COLLISION_AT_POSN",x,y,z);
  deadline=GetTickCount64()+15000;stage=2;Log("MODEL_REQUESTED");
 }
 void Conditions() {
  const auto h=GetPrivateProfileIntW(L"scene",L"Hour",21,ini);
  const auto m=GetPrivateProfileIntW(L"scene",L"Minute",0,ini);
  if(h>23||m>59)throw std::runtime_error("invalid test clock");
  Call("RELEASE_TIME_OF_DAY");Call("SET_TIME_OF_DAY",h,m);
  heldHour446=h;heldMinute446=m;holdClock446=true;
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
 void ExactPose428(){
  if(GetPrivateProfileIntW(L"scene",L"ExactPose428",0,ini)!=1)return;
  const float tx=Number(L"X",x),ty=Number(L"Y",y),tz=Number(L"Z",z);
  const float qx=Number(L"QuatX",0),qy=Number(L"QuatY",0),qz=Number(L"QuatZ",0),qw=Number(L"QuatW",1);
  const float norm=qx*qx+qy*qy+qz*qz+qw*qw;
  if(std::abs(norm-1.f)>.001f||car==oldCar)throw std::runtime_error("replay428 quaternion or fixture ownership invalid");
  // The ordinary coordinate native re-seats cars on terrain and changes
  // rotation; the no-offset native retains the captured rigid vehicle pose.
  // Both native declarations are provided by Aru/HazardX ScriptHook.
  Call("SET_VEHICLE_QUATERNION",car,qx,qy,qz,qw);
  Call("SET_CAR_COORDINATES_NO_OFFSET",car,tx,ty,tz);
  float ax{},ay{},az{};
  float a{},b{},c{},d{};Call("GET_VEHICLE_QUATERNION",car,&a,&b,&c,&d);Call("GET_CAR_COORDINATES",car,&ax,&ay,&az);
  char observed[320]{};sprintf_s(observed,"actual=(%.8f,%.8f,%.8f) target=(%.8f,%.8f,%.8f) actual_quat=(%.8f,%.8f,%.8f,%.8f) target_quat=(%.8f,%.8f,%.8f,%.8f)",ax,ay,az,tx,ty,tz,a,b,c,d,qx,qy,qz,qw);Log("POSE428_READBACK",observed);
  if(std::abs(ax-tx)>.001f||std::abs(ay-ty)>.001f||std::abs(az-tz)>.001f||std::abs(std::abs(a*qx+b*qy+c*qz+d*qw)-1.f)>.0001f)
   throw std::runtime_error("replay428 actual pose did not match");
  x=ax;y=ay;z=az;char detail[256]{};sprintf_s(detail,"xyz=(%.6f,%.6f,%.6f) quat=(%.8f,%.8f,%.8f,%.8f)",ax,ay,az,a,b,c,d);Log("EXACT_POSE428",detail);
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
  ExactPose428();if(GetPrivateProfileIntW(L"scene",L"Siren",0,ini)==1)Call("SWITCH_CAR_SIREN",car,true);
  Colours();View();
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
    Log("START",ScriptHookManager::GetScriptHookVersionIdentifier());Log("HELPER","scene439 continuous_on_foot_camera_sweep stationary_owned_witness exact_fixture_quaternion bounded_civilian_route explicit_cleanup no_save_operations");stage=1;
   }
   if(stage==1){
    player=Call<unsigned>("CONVERT_INT_TO_PLAYERINDEX",Call<unsigned>("GET_PLAYER_ID"));
    if(!Call<bool>("IS_PLAYER_PLAYING",player))return;
    Call("GET_PLAYER_CHAR",player,&ped);if(!ped||!Call<bool>("DOES_CHAR_EXIST",ped))return;
    Setup();return;
   }
   if(stage==2){if(Call<bool>("HAS_MODEL_LOADED",model))Load();else if(GetTickCount64()>deadline)throw std::runtime_error("model timeout");return;}
   if(stage==5){if(GetTickCount64()>=poll)Place();return;}
   if(stage==6){ReplaceFixture();return;}
   // Moving visual tests use a bounded native follow camera. No INI reads in
   // this frame loop; performance measurements leave following disabled.
   if(stage==3&&following)Follow();
   if(stage==3&&sweepActive)Sweep();
   if(stage==3&&(actorPending424||actorWalking424))ActorTick424();
   if(stage==3&&(witnessPending431||witnessUntil431>GetTickCount64()))WitnessTick431();
   // Static tests retain low-frequency control polling only.
   if(stage!=3||GetTickCount64()<poll)return;poll=GetTickCount64()+1000;
   // Hold the simulation clock too; a forced visual hour masks the real clock.
   // One existing control poll per second, no physics/time-scale freeze.
   if(holdClock446)Call("SET_TIME_OF_DAY",heldHour446,heldMinute446);
   wchar_t action[64]{};GetPrivateProfileStringW(L"scene",L"Action",L"",action,64,ini);
   if(lastAction==action)return;lastAction=action;
   if(sweepActive&&lastAction!=L"inspect"){sweepActive=false;Log("SWEEP_CANCELLED");}
   if(lastAction==L"restore")Restore();
   else if(lastAction==L"sweep")BeginSweep();
   else if(lastAction==L"actor-create")RequestActor424();
   else if(lastAction==L"actor-walk")WalkActor424();
   else if(lastAction==L"actor-inspect")ActorLog424("ACTOR424_INSPECT");
   else if(lastAction==L"actor-remove"){RemoveActor424();Log("ACTOR424_REMOVED");}
   else if(lastAction==L"actor-reset"){
    ActorLog424("ACTOR424_PRE_RESET");actorWalking424=false;Call("CLEAR_CHAR_TASKS",actor424);Call("FREEZE_CHAR_POSITION",actor424,false);
    Call("SET_CHAR_COORDINATES",actor424,actorReset424[0],actorReset424[1],actorReset424[2]-1.f);Call("FREEZE_CHAR_POSITION",actor424,true);ActorLog424("ACTOR424_RESET");
   }
   else if(lastAction==L"witness-create"){RequestWitness431();}
   else if(lastAction==L"witness-remove"){RemoveWitness431();Log("WITNESS431_REMOVED");}
   else if(lastAction==L"witness-inspect"){WitnessLog431("WITNESS431_INSPECT");}
   else if(lastAction==L"witness-watch"){witnessUntil431=GetTickCount64()+20000;WitnessLog431("WITNESS431_WATCH");}
   else if(lastAction==L"witness-lights-off"||lastAction==L"witness-lights-on"){
    WitnessLog431("WITNESS431_BEFORE_LIGHTS");Call("FORCE_CAR_LIGHTS",witness431,lastAction==L"witness-lights-on"?2u:1u);Log("WITNESS431_LIGHTS");
   }
   else if(lastAction==L"vehicle"){
    StopDriving();pendingModel=RequestedModel();Call("REQUEST_MODEL",pendingModel);deadline=GetTickCount64()+15000;stage=6;
   }
   else if(lastAction==L"colours"){Colours();Log("CONTROL_COLOURS");}
   else if(lastAction==L"siren-on"||lastAction==L"siren-off"){
    const bool on=lastAction==L"siren-on";Call("SWITCH_CAR_SIREN",car,on);
    if(Call<bool>("IS_CAR_SIREN_ON",car)!=on)throw std::runtime_error("fixture siren readback mismatch");
    Log(on?"CONTROL_SIREN_ON":"CONTROL_SIREN_OFF");
   }
   else if(lastAction==L"lights-off"){Call("FORCE_CAR_LIGHTS",car,1u);Log("CONTROL_LIGHTS_OFF");}
   else if(lastAction==L"lights-on"){Call("FORCE_CAR_LIGHTS",car,2u);Log("CONTROL_LIGHTS_ON");}
   else if(lastAction==L"day"){Call("RELEASE_TIME_OF_DAY");heldHour446=12;heldMinute446=0;holdClock446=true;Call("SET_TIME_OF_DAY",12u,0u);Log("CONTROL_DAY");}
   else if(lastAction==L"night"||lastAction==L"conditions"){Conditions();}
   else if(lastAction==L"freeze"){Call("SET_TIME_SCALE",0.f);simulationFrozen=true;Log("SIMULATION_SLOW_REQUESTED","time_scale0 requested; actual motion is not proven frozen");}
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
    StopDriving();
    x=Number(L"X",x);y=Number(L"Y",y);z=Number(L"Z",z);heading=Number(L"Heading",heading);
    Call("WARP_CHAR_FROM_CAR_TO_COORD",ped,x,y,z);Call("SET_CHAR_COORDINATES",ped,x,y,z);Call("SET_CHAR_HEADING",ped,heading);
    Call("FREEZE_CHAR_POSITION",ped,true);Call("REQUEST_COLLISION_AT_POSN",x,y,z);Call("LOAD_SCENE",x,y,z);View();Log("CONTROL_WALK_PLACE");
   }
   else if(lastAction==L"drive"){
    StopDriving();
    const float speed=Number(L"Speed",0.f);if(speed<0||speed>45)throw std::runtime_error("invalid driving speed");
    NativeCamera();Call("FREEZE_CAR_POSITION",car,false);Call("SET_CAR_FORWARD_SPEED",car,speed);Log("CONTROL_DRIVE");
   }
   else if(lastAction==L"park"){
    StopDriving();
    Call("SET_CAR_FORWARD_SPEED",car,0.f);Call("FREEZE_CAR_POSITION",car,true);
    Call("GET_CAR_COORDINATES",car,&x,&y,&z);Call("GET_CAR_HEADING",car,&heading);View();Log("CONTROL_PARK");
   }
   else if(lastAction==L"view"){
    Call("GET_CAR_COORDINATES",car,&x,&y,&z);Call("GET_CAR_HEADING",car,&heading);View();Log("CONTROL_VIEW");
   }
   else if(lastAction==L"place"){
    StopDriving();
    x=Number(L"X",x);y=Number(L"Y",y);z=Number(L"Z",z);heading=Number(L"Heading",heading);
    Call("FREEZE_CHAR_POSITION",ped,false);Call("WARP_CHAR_INTO_CAR",ped,car);
    Call("SET_CAR_COORDINATES",car,x,y,z);Call("SET_CAR_HEADING",car,heading);Call("LOAD_SCENE",x,y,z);
    Call("SET_CAR_ON_GROUND_PROPERLY",car);Call("FORCE_CAR_LIGHTS",car,2u);
    View();Log("CONTROL_PLACE");
   }
   else if(lastAction==L"cruise"){
    StopDriving();const float speed=Number(L"Speed",12.f);if(speed<1||speed>40)throw std::runtime_error("invalid cruise speed");
    followDistance=Number(L"CameraDistance",5.f);followHeight=Number(L"CameraHeight",1.5f);followPitch=Number(L"CameraPitch",-5.f);
    if(followDistance<1||followDistance>8||followHeight<.5f||followHeight>3||followPitch<-30||followPitch>5)throw std::runtime_error("invalid follow camera");
    View();Call("FREEZE_CHAR_POSITION",ped,false);Call("FREEZE_CAR_POSITION",car,false);Call("SET_CAR_ENGINE_ON",car,true,true);
    Call("TASK_CAR_DRIVE_WANDER",ped,car,speed,2u);following=true;Follow();Log("CONTROL_CRUISE","native traffic-aware steering; sampled actual speed required; visual-test camera overhead excluded from FPS qualification");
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
