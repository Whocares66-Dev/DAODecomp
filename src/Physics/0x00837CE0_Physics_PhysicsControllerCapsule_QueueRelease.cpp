// Candidate for 0x00837CE0 Physics::PhysicsControllerCapsule::QueueRelease. Check: python tools/daocheck.py <this file>
namespace Physics {
class PhysicsScene {
public:
    void QueueControllerRelease(void* controller);
};

class IPhysicsControllerCapsule {
public:
};

class PhysicsControllerCapsule : public Physics::IPhysicsControllerCapsule {
public:
    virtual void vf08();
    virtual void QueueRelease();
    PhysicsScene* scene;      // +0x04
    int unk08;                // +0x08
    unsigned char flag0C;     // +0x0C
    unsigned char flag0D;     // +0x0D
    unsigned char flag0E;     // +0x0E
};
}

// FUNCTION: 0x00837CE0
void Physics::PhysicsControllerCapsule::QueueRelease()
{
    scene->QueueControllerRelease(this);
    flag0C = 0;
    flag0D = 0;
    flag0E = 0;
}
