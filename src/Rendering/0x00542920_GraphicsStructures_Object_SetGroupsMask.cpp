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
    virtual void SetGroupsMask(unsigned int mask);
};
}

namespace GraphicsStructures {
class Object {
public:
    void SetGroupsMask(unsigned int mask);
private:
    int pad0[3];
    int pad1[8];
    unsigned int groupsMask;
    bool groupsMaskPending;
    int pad2[(0x1B0 - 0x34) / 4];
    Physics::PhysicsObject* physicsObject;
};
}

// FUNCTION: 0x00542920
void GraphicsStructures::Object::SetGroupsMask(unsigned int mask)
{
    Physics::PhysicsObject* p = physicsObject;
    groupsMask = mask;
    if (p != 0) {
        p->SetGroupsMask(mask);
        groupsMaskPending = false;
        return;
    }
    groupsMaskPending = true;
}
