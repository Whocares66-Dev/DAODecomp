#ifndef WIN32
#define WIN32
#endif
// The project stand-in header shadows the SDK's NxMat34.h; skip it in SDK includes.
#define NxMat34 UnusedProjectNxMat34
#include <NxMat34.h>
#undef NxMat34
#include <NxPhysics.h>
#include "Physics/IPhysicsScene.h"
#include "Multithreading/ScopedLock.h"

struct __declspec(align(16)) Vec3 { float x,y,z; ~Vec3() {} };
class ActorRef;
namespace Physics {
class PhysicsObject;
NxVec3 ToNxVec3(const Vec3& v);
Vec3 ToNxVec3(const NxVec3& v);
int __cdecl GetActorSoundMaterial(NxActor* actor);
int __cdecl GetActorRoomId(PhysicsObject* actor);
unsigned __cdecl GetActorObjectId(ActorRef* actor);
struct RaycastResult {
    int unk00; unsigned flags; NxVec3 point, normal; unsigned unk20, unk24, objectId, unk2C, unk30, roomId, soundMaterial;
    __forceinline void SetPoint(const Vec3& v) { point = *(const NxVec3*)&v; flags |= 1; }
    __forceinline void SetNormal(const Vec3& v) { normal = *(const NxVec3*)&v; flags |= 2; }
};
class PhysicsScene : public IPhysicsScene {
public:
    Multithreading::Mutex mutex;
    bool RaycastActor(RaycastResult* out, void* object, const Vec3& origin, const Vec3& dir, unsigned mask);
};
}
namespace Physics {
typedef NxActor* (__thiscall *GetActorFn)(void*, unsigned);
typedef unsigned (__thiscall *GetFlagsFn)(void*);
// FUNCTION: 0x00822210
bool PhysicsScene::RaycastActor(RaycastResult* out, void* object, const Vec3& origin, const Vec3& dir, unsigned mask)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    if (object) {
        unsigned index = 0;
        while (((GetActorFn)(*(void***)object)[28])(object, index)) {
                NxActor* actor = ((GetActorFn)(*(void***)object)[28])(object, index);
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
                                unsigned flags = ((GetFlagsFn)(*(void***)object)[18])(object);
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
}
