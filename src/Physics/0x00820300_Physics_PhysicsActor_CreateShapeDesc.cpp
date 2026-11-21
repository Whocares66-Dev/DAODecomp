#include <string.h>
#define NOMINMAX
namespace std {
class wstring {
public:
    int pad[7];
};
template<class K, class V> struct map {
    V& operator[](const K& key);
};
}

#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/Mutex.h"
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

namespace Physics {

class PhysicsManager {
public:
    static PhysicsManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void Lock(int mode);
    virtual void Unlock();
};

struct ShapePrototype {
    int pad0;
    int type;                 // +0x4
    char pad8[0x69];
    unsigned char flag;       // +0x71
    char pad72[2];
    std::wstring name;        // +0x74
    char pad90[0x40];
    unsigned int bits;        // +0xd0
    unsigned int word;        // +0xd4
};

struct PhysicsScene {
    int pad0;
    Multithreading::Mutex mutex;   // +4
};

struct PhysicsObject {
    virtual ~PhysicsObject();
    PhysicsScene* scene;                  // +4
};

struct Holder24 {
    int pad0[9];
    PhysicsObject* unk24;                    // +0x24
    int pad1[2];
    std::map<std::wstring, unsigned int> m;   // +0x30
};

class PhysicsActor {
public:
    virtual ~PhysicsActor();
    virtual void GetMemoryFootprint(int*, int*);
    bool CreateShapeDesc(PhysicsActor* out, const ShapePrototype* proto);
    bool MakeBoxShapeDesc(PhysicsActor* out, const ShapePrototype* proto);
    bool MakeCapsuleShapeDesc(PhysicsActor* out, const ShapePrototype* proto);
    bool MakeSphereShapeDesc(PhysicsActor* out, const ShapePrototype* proto);
    void MakeTriangleMeshShapeDesc(PhysicsActor* out, const ShapePrototype* proto);
    void MakeConvexShapeDesc(PhysicsActor* out, const ShapePrototype* proto);
    NxShapeDesc** LastShapeDesc();
private:
    Graphics::IMemoryFootprint* memoryFootprint;
public:
    Holder24* owner;               // +8
};

}

// FUNCTION: 0x00820300
bool Physics::PhysicsActor::CreateShapeDesc(PhysicsActor* out, const ShapePrototype* proto)
{
    PhysicsScene* scene = owner->unk24->scene;
    scene->mutex.Lock(-1);
    PhysicsManager::Get()->Lock(1);
    bool ok = true;
    switch (proto->type) {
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
    if (proto->flag == 1) {
        Holder24* shapeOwner = owner;
        unsigned int materialIndex = shapeOwner->m[proto->name];
        NxShapeDesc* sd = *out->LastShapeDesc();
        sd->materialIndex = (unsigned short)materialIndex;
    }
    if (proto->bits != 0) {
        NxShapeDesc* sd = *out->LastShapeDesc();
        const NxGroupsMask& oldMask = sd->groupsMask;
        NxGroupsMask mask;
        memcpy(&mask, &oldMask, sizeof(mask));
        mask.bits0 |= proto->bits;
        mask.bits1 = 0;
        mask.bits2 = 0;
        mask.bits3 = 0;
        sd = *out->LastShapeDesc();
        sd->groupsMask = mask;
    }
    unsigned int group = proto->word;
    NxShapeDesc* sd = *out->LastShapeDesc();
    sd->group = (unsigned short)group;
    PhysicsManager::Get()->Unlock();
    scene->mutex.Unlock();
    return true;
}
