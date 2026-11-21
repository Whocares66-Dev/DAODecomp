#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <Multithreading/ScopedLock.h>
struct Vec3 { float x,y,z; };
namespace Physics {
NxVec3 ToNxVec3(const Vec3&);
class PhysicsScene {
public:
 char pad0[4]; Multithreading::Mutex mutex; NxScene* nxScene;
 void AddRadialImpulse(const Vec3& pos, float magnitude, float radius);
};
}
// FUNCTION: 0x00822540
void Physics::PhysicsScene::AddRadialImpulse(const Vec3& pos, float magnitude, float radius)
{
 Multithreading::ScopedLock lock(&mutex, false);
 lock.Lock(-1);
 NxVec3 center = ToNxVec3(pos);
 NxSphere sphere(center, radius);
 static NxShape** s_shapeBuffer = new NxShape*[200];
 unsigned count = nxScene->overlapSphereShapes(sphere, NX_ALL_SHAPES, 200, s_shapeBuffer, 0);
 for (unsigned i=0; i<count; ++i) {
  NxShape* shape = s_shapeBuffer[i];
  if (shape->getActor().isDynamic() && !shape->getActor().readBodyFlag(NX_BF_KINEMATIC)) {
   NxVec3 p = shape->getGlobalPosition();
   NxVec3 force = p - center;
   force.normalize();
   force = force * magnitude;
   shape->getActor().addForceAtPos(force, center, NX_IMPULSE, true);
  }
 }
}

