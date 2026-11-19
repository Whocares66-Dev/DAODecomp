namespace Physics {
class IPhysicsControllerCapsule {
public:
};

class PhysicsScene;

class IPhysicsControllerShape {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void SetCollision(unsigned char enabled);
};

class PhysicsControllerCapsule : public Physics::IPhysicsControllerCapsule {
public:
    void SetCollision(unsigned char enabled);
    virtual void vf08();
    virtual void QueueRelease();
    PhysicsScene* scene;      // +0x04
    IPhysicsControllerShape* shape; // +0x08
    unsigned char flag0C, flag0D, flag0E;
    unsigned char flag0F;     // +0x0F
};
}

// FUNCTION: 0x00837D00
void Physics::PhysicsControllerCapsule::SetCollision(unsigned char enabled)
{
    flag0F = enabled;
    shape->SetCollision(enabled);
}
