extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
namespace Math {
class Vector4f {
public:
    Vector4f(bool unitW);
    float x, y, z, w;
};
}

namespace Physics {
class JointPrototype {
public:
    JointPrototype(int);
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other) = 0;
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    int pad0[0x27];
};

// Stand-in for the six motion defaults at +0xA0.
struct Ints6 {
    int a, b, c, d, e, f;
    Ints6() : a(2), b(2), c(2), d(2), e(2), f(2) {}
};

class D6JointPrototype : public JointPrototype {
public:
    D6JointPrototype(int);
    virtual ~D6JointPrototype() {}
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    virtual void CreateJoint();
    virtual void Clone();
    D6JointPrototype* ScalarDelete(unsigned char flags);

    volatile int unkA0, unkA4, unkA8, unkAC, unkB0, unkB4;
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
    float unk14C, unk150; volatile float unk154;
    volatile int unk158;
    float unk15C, unk160; volatile float unk164;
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

// FUNCTION: 0x008326A0
Physics::D6JointPrototype::D6JointPrototype(int a) : JointPrototype(a), unk10C(0.0f), unk110(0.0f)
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
    p->unk14C = 0.0f;
    p->unk148 = 0;
    p->unk150 = 0.0f;
    p->unk154 = s_infinity;
    p->unk158 = 0;
    p->unk15C = 0.0f;
    p->unk160 = 0.0f;
    p->unk164 = s_infinity;
    p->unk170 = 0.0f;
    p->unk174 = 0.0f;
    p->unk178 = 0.0f;
    ((Math::Vector4f*)p->pad180)->Math::Vector4f::Vector4f(true);
    this->unk190 = 0.0f;
    this->unk194 = 0.0f;
    this->unk198 = 0.0f;
    this->unk1A0 = 0.0f;
    this->unk1A4 = 0.0f;
    this->unk1A8 = 0.0f;
    this->unkA0 = 2;
    this->unk1B4 = 0.10000000149011612f;
    this->unkA4 = 2;
    double limit = DAT_00B2740C;
    this->unkA8 = 2;
    this->unk1B8 = (float)limit;
    this->unkAC = 2;
    _ReadWriteBarrier();
    this->unkB0 = 2;
    this->unkB4 = 2;
    this->unk1BC = 1.0f;
    this->unk1B0 = 0;
    this->field_0x1C0 = -1;
}

