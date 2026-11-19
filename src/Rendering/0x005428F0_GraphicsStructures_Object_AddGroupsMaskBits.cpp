namespace Physics {
class PhysicsObject {
public:
    virtual void vf00() = 0;
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
    virtual void vf34() = 0;
    virtual void vf38() = 0;
    virtual void vf3C() = 0;
    virtual void vf40() = 0;
    virtual void vf44() = 0;
    virtual void vf48() = 0;
    virtual void AddGroupsMaskBits(unsigned int bits) = 0;
};
}

namespace GraphicsStructures {
class Object {
public:
    virtual ~Object();
    void AddGroupsMaskBits(unsigned int bits);
private:
    int pad0[(0x38 - 4) / 4];
    unsigned int groupsMask;
    bool groupsMaskPending;
    char pad1[0x1BC - 0x3D];
    Physics::PhysicsObject* physicsObject;
};
}

// FUNCTION: 0x005428F0
void GraphicsStructures::Object::AddGroupsMaskBits(unsigned int bits)
{
    GraphicsStructures::Object* self = reinterpret_cast<GraphicsStructures::Object*>(reinterpret_cast<char*>(this) - 0xC);
    Physics::PhysicsObject* p = self->physicsObject;
    self->groupsMask = self->groupsMask | bits;
    if (p != 0) {
        p->AddGroupsMaskBits(bits);
        self->groupsMaskPending = false;
        return;
    }
    self->groupsMaskPending = true;
}
