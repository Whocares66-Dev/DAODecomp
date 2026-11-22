#include "Physics/PhysicsObject.h"  // verified class header (tools/adopt.py)
// Isolate the legacy one-parameter vector declaration from the SDK STL.
#define vector EffectsHolderVector
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#undef vector

namespace GraphicsStructures {
struct Object {
    char pad0[0x1bc];
    Physics::PhysicsObject* physicsObject;
};
}

struct AnimModelLods {
    char pad0[4];
    char* q;
};

struct AnimBase {
    char pad0[0x18];
    AnimModelLods* l;
};

class CCPlaceable {
public:
    char pad0[0x70];
    char animHolder[sizeof(SEffectsHolder)];
    char pad1[0x6D8 - 0x70 - sizeof(SEffectsHolder)];
    volatile int collisionMask;
    bool SetCollisionBlocking(bool blocking);
};

__forceinline void ApplyMask(Physics::PhysicsObject* obj, int mask) { obj->SetGroupsMask(mask); }

// FUNCTION: 0x0074D350
bool CCPlaceable::SetCollisionBlocking(bool blocking)
{
    AnimBase* a = (AnimBase*)((SEffectsHolder*)animHolder)->GetAnimation();
    if (a == 0)
        return false;
    AnimModelLods* l = a->l;
    char* z = l->q;
    if (z == 0)
        return false;
    GraphicsStructures::Object* r = (GraphicsStructures::Object*)(z - 8);
    if (r == 0)
        return false;
    Physics::PhysicsObject* w = r->physicsObject;
    if (w == 0)
        return false;
    ApplyMask(w, blocking ? collisionMask : 1);
    return false;
}
