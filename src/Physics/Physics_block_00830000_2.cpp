#include "Physics/JointPrototype.h"
#include "Math/VectorUA4f.h"
#include "Math/Vector4f.h"

struct V3 {
    float x, y, z;
    V3() : x(0), y(0), z(1.0f) {}
};

struct Z3 { float x, y, z; Z3() : x(0), y(0), z(0) {} };
struct W { unsigned a, b; W() : a(0), b(0) {} };

namespace Physics {
class RevoluteJointPrototype : public Physics::JointPrototype {
public:
    RevoluteJointPrototype();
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

namespace Physics {

// Stand-in for the six motion defaults at +0xA0.
struct Ints6 {
    int a, b, c, d, e, f;
    Ints6() : a(2), b(2), c(2), d(2), e(2), f(2) {}
};

class D6JointPrototype : public JointPrototype {
public:
    D6JointPrototype();
    virtual ~D6JointPrototype() {}
    virtual void GetMemoryFootprint(int* size, int* other);
    virtual void* CreateJoint(ActorRef* a, ActorRef* b);
    virtual JointPrototype* Clone();
    D6JointPrototype* ScalarDelete(unsigned char flags);

    Ints6 ints0A0;
    int padB8[(0x108 - 0xB8) / 4];
    volatile int unk108;
    volatile float unk10C, unk110;
    volatile float unk114;
    volatile int unk118;
    volatile float unk11C, unk120, unk124;
    volatile int unk128;
    volatile float unk12C, unk130, unk134;
    volatile int unk138;
    volatile float unk13C, unk140, unk144;
    volatile int unk148;
    volatile float unk14C, unk150, unk154;
    volatile int unk158;
    volatile float unk15C, unk160, unk164;
    int pad168[2];
    volatile float unk170, unk174, unk178;
    int pad17C;
    int pad180[4];
    volatile float unk190, unk194, unk198;
    int pad19C;
    volatile float unk1A0, unk1A4, unk1A8;
    int pad1AC;
    volatile int unk1B0;
    volatile float unk1B4, unk1B8, unk1BC;
    volatile int field_0x1C0;
};
}

extern float DAT_00B2740C;
namespace Physics {
extern const float s_infinity;
}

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

namespace Physics {
class SphericalJointPrototype {
public:
    void GetMemoryFootprint(unsigned int* size, unsigned int* other);
};
}

// From src/Physics/0x00832370_Physics_RevoluteJointPrototype_RevoluteJointPrototype.cpp
// FUNCTION: 0x00832370
Physics::RevoluteJointPrototype::RevoluteJointPrototype()
{
    field_0xD0 = 1.0f;
    field_0xD4 = 0.0872f;
}

// From src/Physics/0x008324B0_Physics_D6JointPrototype_D6JointPrototype.cpp
// FUNCTION: 0x008324B0
Physics::D6JointPrototype::D6JointPrototype() : JointPrototype(), unk10C(0.0f), unk110(0.0f)
{
    D6JointPrototype* __restrict p = this;
    p->unk108 = 0;
    p->unk114 = s_infinity;
    p->unk118 = 0;
    p->unk11C = 0.0f;
    p->unk120 = 0.0f;
    p->unk124 = s_infinity;
    p->unk128 = 0;
    p->unk12C = 0.0f;
    p->unk130 = 0.0f;
    p->unk134 = s_infinity;
    p->unk138 = 0;
    p->unk13C = 0.0f;
    p->unk140 = 0.0f;
    p->unk144 = s_infinity;
    p->unk148 = 0;
    p->unk14C = 0.0f;
    p->unk150 = 0.0f;
    p->unk154 = s_infinity;
    p->unk158 = 0;
    p->unk15C = 0.0f;
    p->unk160 = 0.0f;
    p->unk164 = s_infinity;
    p->unk170 = 0.0f;
    p->unk174 = 0.0f;
    p->unk178 = 0.0f;
    ((Math::VectorUA4f*)p->pad180)->Math::VectorUA4f::VectorUA4f(true);
    this->unk190 = 0.0f;
    this->unk194 = 0.0f;
    this->unk198 = 0.0f;
    this->unk1A0 = 0.0f;
    this->unk1A4 = 0.0f;
    this->unk1A8 = 0.0f;
    this->unk1B0 = 0;
    this->unk1B4 = 0.10000000149011612f;
    this->field_0x1C0 = -1;
    this->unk1B8 = DAT_00B2740C;
    this->unk1BC = 1.0f;
}

// From src/Physics/0x00832840_Physics_DistanceJointPrototype_DistanceJointPrototype.cpp
// FUNCTION: 0x00832840
Physics::DistanceJointPrototype::DistanceJointPrototype()
    : unkA0(0.0f)
{
    unkB4 = 0;
}

// From src/Physics/0x00832AD0_Physics_SphericalJointPrototype_GetMemoryFootprint.cpp
// FUNCTION: 0x00832AD0
void Physics::SphericalJointPrototype::GetMemoryFootprint(unsigned int* size, unsigned int* other)
{
    *size = 0x110;
    *other = 0;
}
