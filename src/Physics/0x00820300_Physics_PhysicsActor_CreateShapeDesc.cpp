#define NOMINMAX
#include <string.h>
#include "Multithreading/Mutex.h"
#include "Physics/PhysicsScene.h"
#define WIN32
class NxShapeDesc;
#include <map>
#include "Physics/ShapePrototype.h"
#define SetGlobalOrientation(q) SetGlobalOrientation(q); \
    bool CreateShapeDesc(PhysicsActor*, const ShapePrototype*); \
    bool MakeBoxShapeDesc(PhysicsActor*, const ShapePrototype*); \
    bool MakeCapsuleShapeDesc(PhysicsActor*, const ShapePrototype*); \
    bool MakeSphereShapeDesc(PhysicsActor*, const ShapePrototype*); \
    void MakeTriangleMeshShapeDesc(PhysicsActor*, const ShapePrototype*); \
    void MakeConvexShapeDesc(PhysicsActor*, const ShapePrototype*); \
    NxShapeDesc** LastShapeDesc()
#include "Physics/PhysicsObject.h"
#undef SetGlobalOrientation
#include <NxPhysics.h>
extern template class std::map<std::wstring, unsigned int>;
namespace Physics {

class PhysicsManager {
public:
    static PhysicsManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void Lock(int mode);
    virtual void Unlock();
};










}

// FUNCTION: 0x00820300
bool Physics::PhysicsActor::CreateShapeDesc(PhysicsActor* out, const ShapePrototype* proto)
{
    // the scene that owns this actor's NxScene (its user data)
    PhysicsScene* scene = (PhysicsScene*)this->scene->nxScene->userData;
    scene->mutex.Lock(-1);
    PhysicsManager::Get()->Lock(1);
    bool ok = true;
    switch (proto->kind) {
    case 2:
        ok = MakeBoxShapeDesc(out, proto);
        break;
    case 3:
        ok = MakeCapsuleShapeDesc(out, proto);
        break;
    case 1:
        ok = MakeSphereShapeDesc(out, proto);
        break;
    case 5:
        MakeTriangleMeshShapeDesc(out, proto);
        break;
    case 4:
        MakeConvexShapeDesc(out, proto);
        break;
    }
    if (!ok) {
        PhysicsManager::Get()->Unlock();
        scene->mutex.Unlock();
        return false;
    }
    if (reinterpret_cast<const unsigned char&>(proto->b71) == 1) {
        PhysicsScene* owner = this->scene;
        unsigned int materialIndex = owner->materialNames.map[reinterpret_cast<const ECBase::ECString&>(proto->name74)];
        NxShapeDesc* sd = *out->LastShapeDesc();
        sd->materialIndex = (unsigned short)materialIndex;
    }
    if (proto->collisionMask != 0) {
        NxShapeDesc* sd = *out->LastShapeDesc();
        const NxGroupsMask& oldMask = sd->groupsMask;
        NxGroupsMask mask;
        memcpy(&mask, &oldMask, sizeof(mask));
        mask.bits0 |= proto->collisionMask;
        mask.bits1 = 0;
        mask.bits2 = 0;
        mask.bits3 = 0;
        sd = *out->LastShapeDesc();
        sd->groupsMask = mask;
    }
    unsigned int group = proto->collisionGroup;
    NxShapeDesc* sd = *out->LastShapeDesc();
    sd->group = (unsigned short)group;
    PhysicsManager::Get()->Unlock();
    scene->mutex.Unlock();
    return true;
}
