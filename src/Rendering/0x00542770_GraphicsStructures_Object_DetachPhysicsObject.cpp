namespace Physics {
class PhysicsObject {
public:
    virtual ~PhysicsObject();
    virtual void vf04();
    virtual void SetDword_0x28(int value);
};
}

namespace GraphicsStructures {
class ObjectNode {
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
    virtual void DetachPhysicsActors(Physics::PhysicsObject* physicsObject);
};

class Object {
public:
    virtual ~Object();
    void* DetachPhysicsObject();
private:
    int pad0[0x54 / 4];
    ObjectNode* rootNode;
    int pad1[0x160 / 4];
    Physics::PhysicsObject* physicsObject;
};
}

// FUNCTION: 0x00542770
void* GraphicsStructures::Object::DetachPhysicsObject()
{
    if (physicsObject == 0) {
        return 0;
    }
    if (rootNode != 0) {
        rootNode->DetachPhysicsActors(physicsObject);
    }
    Physics::PhysicsObject* p = physicsObject;
    physicsObject = 0;
    p->SetDword_0x28(0);
    return p;
}
