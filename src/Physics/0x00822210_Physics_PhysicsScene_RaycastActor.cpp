#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>

#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsActor.h"
#include "Multithreading/ScopedLock.h"

// a point as the conversions pass it (16-aligned, with a destructor: the original's frame and unwind entries)
struct __declspec(align(16)) Vec3 { float x,y,z; ~Vec3() {} };
class ActorRef;
namespace Physics {
NxVec3 ToNxVec3(const Vec3& v);  // 0x00837A40
Vec3 ToNxVec3(const NxVec3& v);
int __cdecl GetActorSoundMaterial(NxActor* actor);
int __cdecl GetActorRoomId(PhysicsObject* actor);
unsigned __cdecl GetActorObjectId(ActorRef* actor);
struct RaycastResult {
    int unk00; unsigned flags; NxVec3 point, normal; unsigned unk20, unk24, objectId, unk2C, unk30, roomId, soundMaterial;
    __forceinline void SetPoint(const Vec3& v) { point = *(const NxVec3*)&v; flags |= 1; }
    __forceinline void SetNormal(const Vec3& v) { normal = *(const NxVec3*)&v; flags |= 2; }
};
}

// FUNCTION: 0x00822210
bool Physics::PhysicsScene::RaycastActor(RaycastResult* out, void* object, const float* originPtr, const float* dirPtr, unsigned mask)
{
    const Vec3& origin = *(const Vec3*)originPtr;
    const Vec3& dir = *(const Vec3*)dirPtr;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    if (object) {
        PhysicsActor* actorObject = (PhysicsActor*)object;
        unsigned index = 0;
        while (actorObject->GetNxActor(index)) {
                NxActor* actor = actorObject->GetNxActor(index);
                unsigned count = actor->getNbShapes();
                NxShape*const* shapes = actor->getShapes();
                float best = 3.4028234663852886e+38f;
                bool found = false;
                NxRay ray(ToNxVec3(origin), ToNxVec3(dir));
                for (unsigned i=0; i<count; ++i) {
                    NxGroupsMask shapeMask = shapes[i]->getGroupsMask();
                    if ((shapeMask.bits0 & mask) != mask) {
                        NxRaycastHit hit;
                        if (shapes[i]->raycast(ray, 10000.0f, 0x12, hit, true)) {
                            found = true;
                            if (hit.distance < best) {
                                best = hit.distance;
                                out->SetPoint(ToNxVec3(hit.worldImpact));
                                out->SetNormal(ToNxVec3(hit.worldNormal));
                                unsigned group = shapes[i]->getGroupsMask().bits0;
                                out->flags |= 4;
                                out->unk20 = group;
                                unsigned flags = actorObject->GetOwnerSimulatable();
                                out->flags |= 8;
                                out->unk24 = flags;
                                unsigned id = GetActorObjectId((ActorRef*)actor);
                                out->flags |= 0x10;
                                out->objectId = id;
                                out->roomId = GetActorRoomId((PhysicsObject*)actor);
                                out->soundMaterial = GetActorSoundMaterial(actor);
                            }
                        }
                    }
                }
                if (found) return true;
                ++index;
        }
    }
    return false;
}