namespace Physics {
class PhysicsObject {
public:
    virtual void vf00() {}
    virtual void vf04() {}
    virtual void vf08() {}
    virtual void vf0C() {}
    virtual void vf10() {}
    virtual void vf14() {}
    virtual void vf18() {}
    virtual void vf1C() {}
    virtual void vf20() {}
    virtual void vf24() {}
    virtual void vf28() {}
    virtual void vf2C() {}
    virtual void vf30() {}
    virtual void vf34() {}
    virtual void SetDword_0x2c(int value);
};
}

namespace GraphicsStructures {
class ObjectNode {
public:
    virtual void vf00() {}
    virtual void vf04() {}
    virtual void vf08() {}
    virtual void vf0C() {}
    virtual void vf10() {}
    virtual void vf14() {}
    virtual void vf18() {}
    virtual void vf1C() {}
    virtual void vf20() {}
    virtual void vf24() {}
    virtual void vf28() {}
    virtual void vf2C() {}
    virtual void vf30() {}
    virtual void vf34() {}
    virtual void vf38() {}
    virtual void vf3C() {}
    virtual void vf40() {}
    virtual void vf44() {}
    virtual void vf48() {}
    virtual void vf4C() {}
    virtual void vf50() {}
    virtual void CreatePhysicsActors(Physics::PhysicsObject* physics);
};

class Object {
public:
    virtual ~Object();
    void CreateNodePhysicsActors();
    bool HasPhysicsNodes();
private:
    int pad0[15];
    int blueprintRef;
    int pad1[5];
    ObjectNode* rootNode;
    int pad2[88];
    Physics::PhysicsObject* physicsObject;
};
}

namespace Stub {
void NoOp(int);
}

// FUNCTION: 0x0054D730
void GraphicsStructures::Object::CreateNodePhysicsActors()
{
    if (blueprintRef != 0 && physicsObject != 0) {
        physicsObject->SetDword_0x2c(1);
        Stub::NoOp(7);
        rootNode->CreatePhysicsActors(physicsObject);
        physicsObject->SetDword_0x2c(1);
        HasPhysicsNodes();
        Stub::NoOp(7);
    }
}
