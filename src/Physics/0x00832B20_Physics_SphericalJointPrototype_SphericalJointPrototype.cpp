#include <xmmintrin.h>
#include <intrin.h>

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other) = 0;
};
}

namespace Physics {
__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
    Vec4(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

__declspec(align(16)) struct Vec4Z {
    float x, y, z, w;
    Vec4Z() : x(0), y(0), z(0) {}
};

class JointPrototype : public Graphics::IMemoryFootprint {
public:
    int pad0[0x27];
    JointPrototype(int arg);
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~JointPrototype() {}
};

struct MatB0 {
    float f_B0, f_B4, f_B8, f_BC;
    float f_C0, f_C4, f_C8, f_CC;
    float f_D0;
    MatB0() : f_B0(1), f_BC(1), f_C8(1), f_B4(0), f_B8(0), f_C0(0), f_C4(0), f_CC(0), f_D0(0) {}
};

struct MatD4 {
    float f_D4, f_D8, f_DC;
    float f_E0, f_E4, f_E8, f_EC;
    float f_F0, f_F4, f_F8;
    MatD4() : f_D4(1), f_D8(0), f_DC(0), f_E0(0), f_E4(0), f_E8(0), f_EC(0), f_F0(0), f_F4(0), f_F8(0) {}
};

class SphericalJointPrototype : public JointPrototype {
public:
    SphericalJointPrototype(int arg);
    virtual ~SphericalJointPrototype() {}
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    virtual void CreateJoint();
    virtual void Clone();
    Vec4Z vecA0;
    MatB0 matB0;
    MatD4 matD4;
    unsigned int flags;
    int f_100;
};
}

// FUNCTION: 0x00832B20
Physics::SphericalJointPrototype::SphericalJointPrototype(int arg)
    : JointPrototype(arg)
{
    flags = 0;
    Vec4 v(0, 0, 1);
    *(__m128*)&vecA0 = *(__m128*)&v;
    _ReadWriteBarrier();
    f_100 = 0;
}
