namespace Physics {
class PhysicsObject {
public:
    virtual ~PhysicsObject();
    virtual void vf04();
    virtual void vf08(void* owner);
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
    virtual void AttachPhysicsActors(Physics::PhysicsObject* physicsObject);
};

class Object {
public:
    void SetPhysicsObject(Physics::PhysicsObject* physicsObject);
private:
    int pad0[0x58 / 4];
    ObjectNode* rootNode;
    int pad1[(0x1BC - 0x5C) / 4];
    Physics::PhysicsObject* physicsObject;
};
}

// FUNCTION: 0x00542720
void GraphicsStructures::Object::SetPhysicsObject(Physics::PhysicsObject* physicsObject)
{
    if (this->physicsObject != physicsObject) {
        if (this->physicsObject) {
            delete this->physicsObject;
        }
        this->physicsObject = physicsObject;
        physicsObject->vf08((char*)this + 0xC);
        if (rootNode) {
            rootNode->AttachPhysicsActors(this->physicsObject);
        }
    }
}
