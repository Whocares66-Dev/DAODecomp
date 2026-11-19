#define WIN32
#define NOMINMAX
#include <windows.h>
#include <NxPhysics.h>

struct Vec3 { float x, y, z; };

void* operator_new(unsigned int size);

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {

class Joint {
public:
    Joint(void* owner);
    virtual ~Joint() {}
    virtual void GetActors();
    virtual void SetProperty();
    void* field4;
};

class PrismaticJoint : public Joint {
public:
    PrismaticJoint(void* owner) : Joint(owner) {}
    virtual ~PrismaticJoint() {}
};

class OwnerSource {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20();
    virtual void* GetOwner(void* out);        // +0x24
};

// first and second argument: slot 0x70 gives an NxActor
class ActorRef {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual NxActor* GetNxActor(int which);   // +0x70
    virtual void vf74();
    int pad4;
    ActorRef* next8;                          // +0x8
    char pad0c[0x24 - 0x0c];
    OwnerSource* owner24;                     // +0x24
};

class JointPrototype : public Graphics::IMemoryFootprint {
public:
    int pad0[(0x10 - 4) / 4];
    Vec3 v10; int p1c;
    Vec3 v20; int p2c;
    Vec3 v30; int p3c;
    Vec3 v40; int p4c;
    Vec3 v50; int p5c;
    Vec3 v60; int p6c;
    float f70;
    float f74;
    bool flag78;
    JointPrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void* CreateJoint(ActorRef* a, ActorRef* b) = 0;
    virtual JointPrototype* Clone() = 0;
    virtual ~JointPrototype();
};

class PrismaticJointPrototype : public JointPrototype {
public:
    PrismaticJointPrototype();
    virtual ~PrismaticJointPrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void* CreateJoint(ActorRef* a, ActorRef* b);
    virtual JointPrototype* Clone();
};

NxVec3 ToNxVec3(const Vec3& v);

}

// FUNCTION: 0x00835960
void* Physics::PrismaticJointPrototype::CreateJoint(Physics::ActorRef* a, Physics::ActorRef* b)
{
    NxPrismaticJointDesc desc;
    NxActor* actorA = a->GetNxActor(0);
    NxActor* actorB = b->GetNxActor(0);
    ActorRef* next = a->next8;
    OwnerSource* owner24 = next->owner24;
    desc.actor[1] = actorB;
    desc.actor[0] = actorA;
    desc.localNormal[0] = Physics::ToNxVec3(v10);
    desc.localNormal[1] = Physics::ToNxVec3(v20);
    desc.localAxis[0] = Physics::ToNxVec3(v30);
    desc.localAxis[1] = Physics::ToNxVec3(v40);
    desc.localAnchor[0] = Physics::ToNxVec3(v50);
    desc.localAnchor[1] = Physics::ToNxVec3(v60);
    desc.maxForce = f70;
    desc.maxTorque = f74;
    desc.jointFlags |= (flag78 == 1);
    if (!desc.isValid())
        return 0;
    void* owner = owner24->GetOwner(&desc);
    return new Physics::PrismaticJoint(owner);
}
