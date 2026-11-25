#include "Physics/JointPrototype.h"
namespace Physics {

struct Data {
    float a, b, c, d;
    Data() : a(0), b(0), c(0), d(0) {}
};

class DistanceJointPrototype : public JointPrototype {
public:
    DistanceJointPrototype();
    virtual ~DistanceJointPrototype();
    virtual void GetMemoryFootprint(int* size, int* other);
    virtual void* CreateJoint(ActorRef* a, ActorRef* b);
    virtual JointPrototype* Clone();
    float unkA0;
    Data v;
    unsigned int unkB4;
};
}

// FUNCTION: 0x00832840
Physics::DistanceJointPrototype::DistanceJointPrototype()
    : unkA0(0.0f)
{
    unkB4 = 0;
}
