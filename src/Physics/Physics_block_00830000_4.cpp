#include "Physics/JointPrototype.h"

void __cdecl operator delete(void*);

namespace Physics {

class D6JointPrototype : public JointPrototype {
public:
    virtual ~D6JointPrototype() {}
    virtual void GetMemoryFootprint(int* size, int* other);
    virtual void* CreateJoint(ActorRef* a, ActorRef* b);
    virtual JointPrototype* Clone();
    D6JointPrototype* ScalarDelete(unsigned char flags);
};
}

void __cdecl operator delete(void*);

namespace Physics {

class DistanceJointPrototype : public JointPrototype {
public:
    virtual ~DistanceJointPrototype() {}
    virtual void GetMemoryFootprint(int* size, int* other);
    virtual void* CreateJoint(ActorRef* a, ActorRef* b);
    virtual JointPrototype* Clone();
    DistanceJointPrototype* ScalarDelete(unsigned char flags);
};
}

// best attempt, score 4 (0 = match), Claude Sonnet 5.5: NAME: 0x008323e0 Physics::ShapePrototype::GetMemoryFootprint cannot be right for the Pulley vftable slot. It is a folded function shared by several classes, so the name depends on the class. The bytes match (0 differ). The ctor uses V3 members {x,y,z=0} at 0xA0 and 0xB0, then c0=0; cc=0; c4=1; c8=1.
struct V3 {
    float x, y, z;
    V3() : x(0), y(0), z(0) {}
};

namespace Physics {

class PulleyJointPrototype : public Physics::JointPrototype {
public:
    PulleyJointPrototype();
    virtual ~PulleyJointPrototype();
    virtual void GetMemoryFootprint(int* size, int* other);
    virtual void* CreateJoint(ActorRef* a, ActorRef* b);
    virtual JointPrototype* Clone();
    V3 a;
    int padAC;
    V3 b;
    int padBC;
    float c0, c4, c8;
    int cc;
};
}

// From src/Physics/0x00832670_Physics_D6JointPrototype_scalardeletingdestructor.cpp
// FUNCTION: 0x00832670
Physics::D6JointPrototype* Physics::D6JointPrototype::ScalarDelete(unsigned char flags)
{
    this->D6JointPrototype::~D6JointPrototype();
    if (flags & 1)
        operator delete(this);
    return this;
}

// From src/Physics/0x008328A0_Physics_DistanceJointPrototype_scalardeletingdestructor.cpp
// FUNCTION: 0x008328A0
Physics::DistanceJointPrototype* Physics::DistanceJointPrototype::ScalarDelete(unsigned char flags)
{
    this->DistanceJointPrototype::~DistanceJointPrototype();
    if (flags & 1)
        operator delete(this);
    return this;
}

// From src/Physics/0x00832920_Physics_PulleyJointPrototype_PulleyJointPrototype.cpp
// FUNCTION: 0x00832920
Physics::PulleyJointPrototype::PulleyJointPrototype() {
    c0 = 0;
    cc = 0;
    c4 = 1.0f;
    c8 = 1.0f;
}
