#include "Physics/JointPrototype.h"
namespace Physics {

struct Vec3 {
    float x, y, z;
    Vec3() : x(0), y(0), z(0) {}
};

class DistanceJointPrototype : public JointPrototype {
public:
    DistanceJointPrototype(const std::wstring& name);
    virtual ~DistanceJointPrototype();
    virtual void GetMemoryFootprint(int* size, int* other);
    virtual void* CreateJoint(ActorRef* a, ActorRef* b);
    virtual JointPrototype* Clone();
    float unkA0;
    float unkA4;
    Vec3 v;
    unsigned int unkB4;
};
}

// FUNCTION: 0x008328D0
Physics::DistanceJointPrototype::DistanceJointPrototype(const std::wstring& name)
    : JointPrototype(name)
{
    unkA0 = 0.0f;
    unkB4 = 0;
    unkA4 = 0.0f;
}
