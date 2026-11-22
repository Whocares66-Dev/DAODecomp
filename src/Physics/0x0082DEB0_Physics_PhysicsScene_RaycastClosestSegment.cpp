#ifndef WIN32
#define WIN32
#endif
#define NxMat34 DAOUnusedNxMat34
#include <NxMat34.h>
#undef NxMat34
#include <NxPhysics.h>
#include <xmmintrin.h>
#include <math.h>
#include "Multithreading/ScopedLock.h"
__declspec(align(16)) struct Vec3 { float x,y,z,w; ~Vec3() {} };
class Vector3 { public: static Vec3 DivideScalar(const Vec3&, float); };
namespace Physics {
class PhysicsObject;
NxVec3 ToNxVec3(const Vec3&);
Vec3 ToNxVec3(const NxVec3&);
void* __cdecl GetActorOwner(PhysicsObject*);
int __cdecl GetActorSoundMaterial(NxActor*);
int __cdecl GetActorRoomId(PhysicsObject*);
unsigned int __cdecl GetActorObjectId(PhysicsObject*);
struct RaycastResult {
 int unk00; unsigned flags; NxVec3 point, normal; unsigned unk20, unk24, objectId, unk2c, unk30, roomId, soundMaterial; void* owner;
 __forceinline void SetPoint(const Vec3& v) { point = *(const NxVec3*)&v; flags |= 1; }
 __forceinline void SetNormal(const Vec3& v) { normal = *(const NxVec3*)&v; flags |= 2; }
};
class PhysicsScene {
public:
 char pad0[0x24]; NxScene* nxScene;
 void PushFilter(bool, NxGroupsMask*, NxGroupsMask*); void PushFilterOps(int,int,int); void PopFilterOps(); void PopFilter();
 bool RaycastClosestSegment(RaycastResult*, const Vec3&, const Vec3&, unsigned, bool);
};
// FUNCTION: 0x0082DEB0
bool PhysicsScene::RaycastClosestSegment(RaycastResult* out, const Vec3& origin, const Vec3& end, unsigned filter, bool flag)
{
 struct Locals { Multithreading::ScopedLock lock; NxRay ray; __forceinline Locals(void* m) : lock(m,false) {} };
 NxGroupsMask mask; const Vec3* saved=&origin; Locals locals((char*)this+4);
 locals.lock.Lock(-1);
 Vec3 delta;
 *(__m128*)&delta = _mm_sub_ps(*(const __m128*)&end, *(const __m128*)&origin);
 float len2 = delta.x*delta.x + delta.y*delta.y + delta.z*delta.z;
 float len = sqrtf(len2);
 if (len <= 1e-6f) return false;
 NxRaycastHit hit;
 locals.ray.NxRay::NxRay(ToNxVec3(*saved), ToNxVec3(Vector3::DivideScalar(delta, len)));
 NxRay& ray=locals.ray;
 mask.bits0=filter; mask.bits1=0; mask.bits2=0; mask.bits3=0;
 PushFilter(true, &mask, &mask);
 PushFilterOps(0,0,0);
 NxShape* shape;
 if (flag) shape=nxScene->raycastClosestBounds(ray,NX_ALL_SHAPES,hit,0xffffffff,len,0xffffffff,&mask);
 else shape=nxScene->raycastClosestShape(ray,NX_ALL_SHAPES,hit,0xffffffff,len,0xffffffff,&mask,0);
 PopFilterOps(); PopFilter();
 if (shape && hit.distance < len) {
  out->SetPoint(ToNxVec3(hit.worldImpact));
  out->SetNormal(ToNxVec3(hit.worldNormal));
  unsigned group=shape->getGroupsMask().bits0; out->flags |= 4; out->unk20=group;
  NxActor* obj=&shape->getActor();
  void* owner=GetActorOwner((PhysicsObject*)obj);
  if(owner) { out->owner=owner; typedef unsigned (__thiscall *Fn)(void*); unsigned v=((Fn)(*(void***)owner)[18])(owner); out->flags|=8; out->unk24=v; }
  unsigned id=GetActorObjectId((PhysicsObject*)obj); out->flags|=16; out->objectId=id;
  id=GetActorObjectId((PhysicsObject*)obj); out->flags|=16; out->objectId=id;
  out->roomId=GetActorRoomId((PhysicsObject*)obj); out->soundMaterial=GetActorSoundMaterial(obj);
 }
 return shape != 0;
}
}





