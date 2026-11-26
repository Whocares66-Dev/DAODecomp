#include "Physics/JointPrototype.h"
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

// FUNCTION: 0x008328A0
Physics::DistanceJointPrototype* Physics::DistanceJointPrototype::ScalarDelete(unsigned char flags)
{
    this->DistanceJointPrototype::~DistanceJointPrototype();
    if (flags & 1)
        operator delete(this);
    return this;
}
