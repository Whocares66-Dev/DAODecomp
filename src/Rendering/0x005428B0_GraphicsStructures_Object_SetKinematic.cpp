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
    virtual void SetKinematic();
};
}

namespace GraphicsStructures {
class Object {
public:
    void SetKinematic();
private:
    int pad0[0x1b4 / 4];
    Physics::PhysicsObject* physicsObject;
};
}

// FUNCTION: 0x005428B0
void GraphicsStructures::Object::SetKinematic()
{
    if (physicsObject != 0)
        physicsObject->SetKinematic();
}
