#include "Physics/JointPrototype.h"

struct V3 {
    float x, y, z;
    V3() : x(0), y(0), z(1.0f) {}
};

struct Z3 { float x, y, z; Z3() : x(0), y(0), z(0) {} };
struct W { unsigned a, b; W() : a(0), b(0) {} };

namespace Physics {
class RevoluteJointPrototype : public Physics::JointPrototype {
public:
    RevoluteJointPrototype(const std::wstring& name);
    virtual ~RevoluteJointPrototype();
    virtual void GetMemoryFootprint(int* size, int* other);
    virtual void* CreateJoint(ActorRef* a, ActorRef* b);
    virtual JointPrototype* Clone();
    V3 a;
    V3 b;
    int pad_b8[3];
    Z3 c;
    float field_0xD0;
    float field_0xD4;
    W w;
};
}

// FUNCTION: 0x00832430
Physics::RevoluteJointPrototype::RevoluteJointPrototype(const std::wstring& name)
    : JointPrototype(name)
{
    field_0xD0 = 1.0f;
    field_0xD4 = 0.0872f;
}
