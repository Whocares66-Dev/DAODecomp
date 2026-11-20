namespace Physics {
class PhysicsObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void SetGroupsMask(unsigned int value);
};
}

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

class SEffectsHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual AnimBase* GetAnimation();
};

class CCPlaceable {
public:
    char pad0[0x70];
    SEffectsHolder animHolder;
    char pad1[0x6D8 - 0x74];
    volatile int collisionMask;
    bool SetCollisionBlocking(bool blocking);
};

__forceinline void ApplyMask(Physics::PhysicsObject* obj, int mask) { obj->SetGroupsMask(mask); }

// FUNCTION: 0x0074D350
bool CCPlaceable::SetCollisionBlocking(bool blocking)
{
    AnimBase* a = animHolder.GetAnimation();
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
