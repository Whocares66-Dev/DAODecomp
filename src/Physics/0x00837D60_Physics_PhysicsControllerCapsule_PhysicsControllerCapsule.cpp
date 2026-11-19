namespace Physics {
class PhysicsScene {
public:
};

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
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void** GetOwnerSlot();  // slot 12 (+0x30)
};

class IPhysicsControllerCapsule {
public:
    virtual ~IPhysicsControllerCapsule() {}
};

class PhysicsControllerCapsule : public Physics::IPhysicsControllerCapsule {
public:
    PhysicsControllerCapsule(PhysicsScene* s, IPhysicsControllerShape* sh);
    virtual ~PhysicsControllerCapsule();
    virtual void GetMemoryFootprint();
    virtual void vf08();
    virtual void QueueRelease();
    PhysicsScene* scene;              // +0x04
    IPhysicsControllerShape* shape;   // +0x08
    unsigned char flag0C;             // +0x0C
    unsigned char flag0D;             // +0x0D
    unsigned char flag0E;             // +0x0E
    unsigned char flag0F;             // +0x0F
};
}

// FUNCTION: 0x00837D60
Physics::PhysicsControllerCapsule::PhysicsControllerCapsule(PhysicsScene* s, IPhysicsControllerShape* sh)
    : scene(s), shape(sh), flag0C(1), flag0F(1)
{
    flag0D = 0;
    flag0E = 0;
    void** slot = sh->GetOwnerSlot();
    *slot = this;
}
