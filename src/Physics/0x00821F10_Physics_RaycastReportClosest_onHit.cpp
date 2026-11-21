#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
struct ActorRef;
__declspec(align(16)) struct Vec3 { float x,y,z; ~Vec3() {} };
namespace Physics {
class PhysicsObject {
public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c(); virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2c(); virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3c(); virtual void vf40(); virtual void vf44(); virtual int vf48();
};
struct HitRecord {
 __forceinline void SetPoint(const Vec3& v) { point = *(const NxVec3*)&v; flags |= 1; }
 __forceinline void SetNormal(const Vec3& v) { normal = *(const NxVec3*)&v; flags |= 2; }
 unsigned unk00, flags; NxVec3 point, normal; unsigned unk20; int unk24; unsigned objectId, unk2c, unk30; int roomId, soundMaterial; void* owner;
};
void* __cdecl GetActorOwner(PhysicsObject*);
int __cdecl GetActorSoundMaterial(NxActor*);
int __cdecl GetActorRoomId(PhysicsObject*);
unsigned __cdecl GetActorObjectId(ActorRef*);
Vec3 __cdecl ToNxVec3(const NxVec3&);
class RaycastReportClosest : public NxUserRaycastReport {
public:
 virtual bool onHit(const NxRaycastHit& hit);
 HitRecord* unk04; unsigned mask08, mask0c; void* owner10; float f14, f18;
};
}
// FUNCTION: 0x00821F10
bool Physics::RaycastReportClosest::onHit(const NxRaycastHit& hit)
{
 if (!(hit.distance < f14)) return true;
 if (!(hit.distance < f18)) return true;
 if ((hit.shape->getGroupsMask().bits0 & mask08) && !(hit.shape->getGroupsMask().bits0 & mask0c) && hit.shape->userData) {
  f18 = hit.distance;
  NxActor* actor = &hit.shape->getActor();
  owner10 = GetActorOwner((PhysicsObject*)actor);
  if (owner10) {
   unk04->owner = owner10;
   int v = ((PhysicsObject*)owner10)->vf48();
   HitRecord* rec = unk04; rec->flags |= 8; rec->unk24 = v;
  }
  unk04->SetPoint(ToNxVec3(hit.worldImpact));
  unk04->SetNormal(ToNxVec3(hit.worldNormal));
  HitRecord* rec;
  unsigned cv = hit.shape->getGroupsMask().bits0;
  rec = unk04; rec->flags |= 4; rec->unk20 = cv;
  unsigned id = GetActorObjectId((ActorRef*)actor);
  rec = unk04; rec->flags |= 16; rec->objectId = id;
  unk04->roomId = GetActorRoomId((PhysicsObject*)actor);
  unk04->soundMaterial = GetActorSoundMaterial(actor);
 }
 return true;
}


