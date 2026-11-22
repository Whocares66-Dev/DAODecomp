#ifndef WIN32
#define WIN32
#endif
#define NxMat34 DAO_NxMat34_avoid_collision
#include <NxMat34.h>
#undef NxMat34
#include <NxPhysics.h>
#include <NxController.h>
#include <NxControllerManager.h>
#include <NxBoxController.h>
#include <NxCapsuleController.h>
#include "Multithreading/ScopedLock.h"
struct Vec3 { float x,y,z; };
namespace Physics {
class PhysicsScene;
class IPhysicsControllerShape;
class PhysicsControllerHitReport : public NxUserControllerHitReport {
public:
 PhysicsControllerHitReport();
 virtual NxControllerAction onShapeHit(const NxControllerShapeHit&);
 virtual NxControllerAction onControllerHit(const NxControllersHit&);
 int unk4;
};
class HitReportBlock { public: int unk0; PhysicsControllerHitReport report; HitReportBlock():unk0(0),report(){} };
class PhysicsController { };
class PhysicsControllerCapsule : public PhysicsController { public: PhysicsControllerCapsule(PhysicsScene*, IPhysicsControllerShape*); char pad[20]; };
class PhysicsControllerBox : public PhysicsController { public: PhysicsControllerBox(PhysicsScene*, IPhysicsControllerShape*); char pad[20]; };
class PhysicsControllerDesc {
public:
 virtual void vf00(); virtual int GetType();
 char pad04[0xc]; Vec3 pos; int unk1c; int upAxis; float slope, skin, step; char pad30[16]; Vec3 extents; float height;
};
NxExtendedVec3 ToNxExtendedVec3(const Vec3&);
NxVec3 ToNxVec3(const Vec3&);
NxHeightFieldAxis ToNxControllerUpAxis(int*);
class PhysicsScene {
public:
 char pad0[4]; char mutex[0x20]; NxScene* nxScene; NxControllerManager* controllerManager;
 PhysicsController* CreateController(PhysicsControllerDesc*);
};
}
// FUNCTION: 0x00821B40
Physics::PhysicsController* Physics::PhysicsScene::CreateController(PhysicsControllerDesc* desc)
{
 PhysicsController* result = 0;
 Multithreading::ScopedLock lock(&mutex, false);
 lock.Lock(-1);
 switch (desc->GetType()) {
 case 0: {
  HitReportBlock* hit = new HitReportBlock;
  NxCapsuleControllerDesc cd;
  cd.position = ToNxExtendedVec3(desc->pos);
  cd.upDirection = ToNxControllerUpAxis(&desc->upAxis);
  cd.slopeLimit = desc->slope;
  cd.stepOffset = desc->step;
  cd.skinWidth = desc->skin;
  cd.callback = &hit->report;
  cd.radius = desc->extents.y;
  cd.height = desc->extents.x;
  cd.userData = hit;
  NxController* sh = controllerManager->createController(nxScene, cd);
  return new PhysicsControllerCapsule(this, (IPhysicsControllerShape*)sh);
  break;
 }
 case 1: {
  HitReportBlock* hit = new HitReportBlock;
  NxBoxControllerDesc bd;
  bd.position = ToNxExtendedVec3(desc->pos);
  bd.upDirection = ToNxControllerUpAxis(&desc->upAxis);
  bd.slopeLimit = desc->slope;
  bd.stepOffset = desc->step;
  bd.skinWidth = desc->skin;
  bd.extents = ToNxVec3(desc->extents);
  bd.callback = &hit->report;
  bd.userData = hit;
  NxController* sh = controllerManager->createController(nxScene, bd);
  return new PhysicsControllerBox(this, (IPhysicsControllerShape*)sh);
  break;
 }
 }
 return result;
}





