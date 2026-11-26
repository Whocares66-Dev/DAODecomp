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

// FUNCTION: 0x00832670
Physics::D6JointPrototype* Physics::D6JointPrototype::ScalarDelete(unsigned char flags)
{
    this->D6JointPrototype::~D6JointPrototype();
    if (flags & 1)
        operator delete(this);
    return this;
}
