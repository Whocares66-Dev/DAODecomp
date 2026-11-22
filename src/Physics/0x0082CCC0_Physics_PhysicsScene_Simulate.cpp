#ifndef WIN32
#define WIN32
#endif
#define NxMat34 DAO_Excluded_NxMat34
#include <NxMat34.h>
#undef NxMat34
#include "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h"
#include <NxPhysics.h>
#include "Physics/IPhysicsScene.h"
#include "Multithreading/ScopedLock.h"

struct __declspec(align(16)) Vec3 { float x,y,z;
 __forceinline Vec3 operator*(float scale) const { Vec3 v; v.x=x*scale; v.y=y*scale; v.z=z*scale; return v; }
};
class Core { public: template<class T> void VectorClear(bool); };
namespace Physics {
struct Contact;
class TimeSource { public: virtual void s0(); virtual void s1(); virtual float GetDelta(); };
class PhysicsManager {
public:
 virtual void s0(); virtual void s1(); virtual bool Lock(bool); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual TimeSource* GetTime();
 static PhysicsManager* Get();
};
NxVec3 ToNxVec3(const Vec3&);
class PhysicsScene : public IPhysicsScene {
public:
 Multithreading::Mutex mutex;
 NxScene* nxScene;
 char pad28[0xac-0x28];
 bool unkAC, unkAD;
 char padae[6];
 int contacts[6];
 float unkCC;
 bool unkD0;
 static float s_maxTimestep;
 static int s_maxIterations;
 static unsigned char s_accumulateTimeSteps;
 void FlushDeferred();
 bool Lock(bool);
 void Simulate();
};
}
// FUNCTION: 0x0082CCC0
void Physics::PhysicsScene::Simulate() {
 static unsigned char s_applySdkParameters = 0;
 static float s_skinWidth = 0.05f, s_sleepLinVelSquared = 0.0225f, s_sleepAngVelSquared = 0.0196f, s_bounceThreshold = -0.2f, s_dynFrictScaling = 1.0f, s_staFrictScaling = 1.0f;
 static float s_sdkParam8 = 0, s_sdkParam68 = 0, s_sdkParam69 = 0, s_sdkParam73 = 0.001f;
 static float s_defaultMaterialValue24=0.5f, s_defaultMaterialValue14=0.5f, s_defaultMaterialValue1C=0.5f, s_defaultMaterialValue34=0.5f, s_defaultMaterialValue2C=0.5f;
 static Vec3 s_upVector = {0,0,1};
 static float s_vectorScaleDivisor=1.0f;
 static unsigned char s_enableSse=0;
 static const float s_minStepSeconds=0.01666666753590107f;
 register int one = 1;
 if (s_applySdkParameters == one) {
  s_applySdkParameters = false;
  NxPhysicsSDK& p=nxScene->getPhysicsSDK();
  p.setParameter((NxParameter)one, s_skinWidth);
  p.setParameter((NxParameter)2, s_sleepLinVelSquared);
  p.setParameter((NxParameter)3, s_sleepAngVelSquared);
  p.setParameter((NxParameter)4, s_bounceThreshold);
  p.setParameter((NxParameter)5, s_dynFrictScaling);
  p.setParameter((NxParameter)6, s_staFrictScaling);
  p.setParameter((NxParameter)8, s_sdkParam8);
  p.setParameter((NxParameter)0x44, s_sdkParam68);
  p.setParameter((NxParameter)0x45, s_sdkParam69);
  p.setParameter((NxParameter)0x49, s_sdkParam73);
  nxScene->setTiming(s_maxTimestep,s_maxIterations,s_accumulateTimeSteps == 1 ? NX_TIMESTEP_VARIABLE : NX_TIMESTEP_FIXED);
  NxMaterial* m=nxScene->getMaterialFromIndex(0);
  m->setRestitution(s_defaultMaterialValue24);
  m->setDynamicFriction(s_defaultMaterialValue14);
  m->setStaticFriction(s_defaultMaterialValue1C);
  m->setStaticFrictionV(s_defaultMaterialValue34);
  m->setDynamicFrictionV(s_defaultMaterialValue2C);
  float inv;
  if(s_vectorScaleDivisor!=0.0f) inv=1.0f/s_vectorScaleDivisor; else inv=1.0f;
  m->setDirOfAnisotropy(ToNxVec3(s_upVector*inv));
  unsigned f;
  if(s_enableSse == 1) f=m->getFlags()|1; else f=m->getFlags()&0xfffffffe;
  m->setFlags(f);
 }
 if(!nxScene) return;
 Multithreading::ScopedLock lock(&mutex,false);
 lock.Lock(-1);
 FlushDeferred();
 ((Core*)&contacts)->VectorClear<Contact>(false);
 if(unkAC) {
  float dt=PhysicsManager::Get()->GetTime()->GetDelta();
  if(s_accumulateTimeSteps) {
   unkCC=unkCC+dt;
   if(unkAD) { mutex.Lock(-1); PhysicsManager::Get()->Lock(true); nxScene->simulate(0.0f); nxScene->flushStream(); unkCC=0.0f; unkD0=true; return; }
   if(unkCC > 0.10000000149011612) { Lock(true); nxScene->simulate(0.1f); nxScene->flushStream(); unkCC=0.0f; unkD0=true; return; }
   if(unkCC > s_minStepSeconds) { Lock(true); nxScene->simulate(unkCC); nxScene->flushStream(); unkCC=0.0f; unkD0=true; return; }
   return;
  } else {
   mutex.Lock(-1); PhysicsManager::Get()->Lock(true);
   if(unkAD) dt=0.0f; else if(dt>1.0f) dt=1.0f;
   nxScene->simulate(dt); nxScene->flushStream();
  }
  unkD0=one;
 }
}
