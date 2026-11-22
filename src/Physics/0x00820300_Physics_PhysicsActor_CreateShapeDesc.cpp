#define NOMINMAX
#include <string.h>
#include "Multithreading/Mutex.h"
#define WIN32
class NxShapeDesc;
#include <map>
#define wstring ShapeNameStorage
#define IMemoryFootprint ShapeMemoryFootprint
#include "Physics/ShapePrototype.h"
#undef wstring
#undef IMemoryFootprint
namespace Physics { typedef ShapePrototype FullShapePrototype; }
#define ShapePrototype ObjectShapePrototype
#define SetGlobalOrientation(q) SetGlobalOrientation(q); \
    bool CreateShapeDesc(PhysicsActor*, const FullShapePrototype*); \
    bool MakeBoxShapeDesc(PhysicsActor*, const FullShapePrototype*); \
    bool MakeCapsuleShapeDesc(PhysicsActor*, const FullShapePrototype*); \
    bool MakeSphereShapeDesc(PhysicsActor*, const FullShapePrototype*); \
    void MakeTriangleMeshShapeDesc(PhysicsActor*, const FullShapePrototype*); \
    void MakeConvexShapeDesc(PhysicsActor*, const FullShapePrototype*); \
    NxShapeDesc** LastShapeDesc()
#include "Physics/PhysicsObject.h"
#undef SetGlobalOrientation
#undef ShapePrototype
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







struct Holder24 {
    int pad0[9];
    PhysicsObject* unk24;                    // +0x24
    int pad1[2];
    std::map<std::wstring, unsigned int> m;   // +0x30
};



}

// FUNCTION: 0x00820300
bool Physics::PhysicsActor::CreateShapeDesc(PhysicsActor* out, const ShapePrototype* proto)
{
    Holder24*& owner = *reinterpret_cast<Holder24**>(pad4 + 4);
    PhysicsScene* scene = owner->unk24->scene;
    reinterpret_cast<Multithreading::Mutex*>(scene->pad4)->Lock(-1);
    PhysicsManager::Get()->Lock(1);
    bool ok = true;
    switch (proto->unk4) {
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
        reinterpret_cast<Multithreading::Mutex*>(scene->pad4)->Unlock();
        return false;
    }
    if (reinterpret_cast<const unsigned char&>(proto->b71) == 1) {
        Holder24* shapeOwner = owner;
        unsigned int materialIndex = shapeOwner->m[reinterpret_cast<const std::wstring&>(proto->name74)];
        NxShapeDesc* sd = *out->LastShapeDesc();
        sd->materialIndex = (unsigned short)materialIndex;
    }
    if (proto->unkD0 != 0) {
        NxShapeDesc* sd = *out->LastShapeDesc();
        const NxGroupsMask& oldMask = sd->groupsMask;
        NxGroupsMask mask;
        memcpy(&mask, &oldMask, sizeof(mask));
        mask.bits0 |= proto->unkD0;
        mask.bits1 = 0;
        mask.bits2 = 0;
        mask.bits3 = 0;
        sd = *out->LastShapeDesc();
        sd->groupsMask = mask;
    }
    unsigned int group = proto->unkD4;
    NxShapeDesc* sd = *out->LastShapeDesc();
    sd->group = (unsigned short)group;
    PhysicsManager::Get()->Unlock();
    reinterpret_cast<Multithreading::Mutex*>(scene->pad4)->Unlock();
    return true;
}
