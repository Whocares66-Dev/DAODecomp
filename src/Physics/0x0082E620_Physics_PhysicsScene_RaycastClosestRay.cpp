#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsActor.h"
#include "Multithreading/ScopedLock.h"

struct __declspec(align(16)) Vec3 { float x,y,z; ~Vec3() {} };
namespace Physics {
class PhysicsObject;
NxVec3 ToNxVec3(const Vec3& src);
Vec3 ToNxVec3(const NxVec3& src);
void* __cdecl GetActorOwner(PhysicsObject* obj);
int __cdecl GetActorSoundMaterial(NxActor* actor);
int __cdecl GetActorRoomId(PhysicsObject* actor);
unsigned int __cdecl GetActorObjectId(PhysicsObject* p);

struct RaycastResult {
    __forceinline void SetPoint(const Vec3& v) { point = *(const NxVec3*)&v; flags |= 1; }
    __forceinline void SetNormal(const Vec3& v) { normal = *(const NxVec3*)&v; flags |= 2; }
    int unk00;
    unsigned flags;
    NxVec3 point;
    NxVec3 normal;
    unsigned unk20;
    unsigned unk24;
    unsigned objectId;
    unsigned unk2C;
    unsigned unk30;
    unsigned roomId;
    unsigned soundMaterial;
    void* owner;
};

}

namespace Physics {
// FUNCTION: 0x0082E620
bool PhysicsScene::RaycastClosestRay(RaycastResult* out, const float* originPtr, const float* dirPtr, unsigned hitMask, unsigned flag)
{
    const Vec3& origin = *(const Vec3*)originPtr;
    const Vec3& dir = *(const Vec3*)dirPtr;
    struct Locals {
        NxGroupsMask mask;
        Multithreading::ScopedLock lock;
        NxRay ray;
        __forceinline Locals(void* mutex) : lock(mutex, false) {}
    };
    NxRaycastHit hit;
    __declspec(align(16)) Locals locals(&mutex);
    locals.lock.Lock(-1);
    locals.ray.NxRay::NxRay(ToNxVec3(origin), ToNxVec3(dir));
    NxGroupsMask* mask = &locals.mask;
    NxRay& ray = locals.ray;
    mask->bits0 = flag;
    mask->bits1 = 0;
    mask->bits2 = 0;
    mask->bits3 = 0;
    PushFilter(true, *mask, *mask);
    PushFilterOps(0, 0, 0);
    NxShape* shape = nxScene->raycastClosestShape(ray, NX_ALL_SHAPES, hit, hitMask, NX_MAX_F32, 0xffffffff, mask, 0);
    PopFilterOps();
    PopFilter();
    if (shape != 0) {
        out->SetPoint(ToNxVec3(hit.worldImpact));
        out->SetNormal(ToNxVec3(hit.worldNormal));
        unsigned group = shape->getGroupsMask().bits0;
        out->flags |= 4;
        out->unk20 = group;
        NxActor* obj = &shape->getActor();
        obj->getGroup();
        void* owner = GetActorOwner((PhysicsObject*)obj);
        if (owner != 0) {
            out->owner = owner;
            unsigned uv = static_cast<PhysicsActor*>(owner)->GetOwnerSimulatable();
            out->flags |= 8;
            out->unk24 = uv;
        }
        unsigned oid = GetActorObjectId((PhysicsObject*)obj);
        out->flags |= 0x10;
        out->objectId = oid;
        unsigned rid = GetActorRoomId((PhysicsObject*)obj);
        out->roomId = rid;
        int sm = GetActorSoundMaterial(obj);
        out->soundMaterial = sm;
    }
    return shape != 0;
}
}
