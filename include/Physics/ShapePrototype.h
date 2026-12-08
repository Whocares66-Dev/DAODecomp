#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
#include "Math/Matrix4x4f.h"
#include "Quaternion.h"
#include <xmmintrin.h>
#include <new>

struct __declspec(align(16)) Vec4f
{
    float x, y, z, w;
    Vec4f() : x(0.0f), y(0.0f), z(0.0f), w(1.0f)
    {
    }
    Vec4f(float a, float b, float c, float d) : x(a), y(b), z(c), w(d)
    {
    }
    Vec4f(const Vec4f &o) : x(o.x), y(o.y), z(o.z), w(o.w)
    {
    }
    Vec4f &operator=(const Vec4f &other)
    {
        if (this != &other)
            memcpy(this, &other, sizeof(*this));
        return *this;
    }
};
namespace Math
{
struct __declspec(align(16)) Vec4a
{
    float x, y, z, w;
};
} // namespace Math
namespace Physics
{
// A 3-vector built in a 16-byte temporary (the fourth float unwritten) and
// passed by address: the axis of CapsuleShapePrototype's rotation (0x0052D380,
// 0x005AF440) and the dimensions BoxShapePrototype::Clone (0x0081B930) passes.
struct PaddedVec3
{
    float x, y, z, w;
    PaddedVec3(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
    operator float *()
    {
        return &x;
    }
};

class ShapePrototype : public Graphics::IMemoryFootprint
{
  public:
    ShapePrototype();
    ShapePrototype(int kind, const Vec4f &position, const Quaternion &rotation);
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(int *size, int *other);
    virtual ShapePrototype *Clone();
    void SetPose(const Vec4f &position, const Quaternion &rotation);
    Math::Matrix4x4f *GetLocalPose(Math::Matrix4x4f *__restrict out);
    void CopyCommonFieldsTo(ShapePrototype *dest);
    int kind;
    ECBase::ECString name8; // shape name
    int pad1[3];
    // Positions copy as Vec4f (memcpy behind a self check), rotations member-wise as
    // Quaternions (SetPose 0x0081B3D0, CopyCommonFieldsTo 0x0081B7B0); GetLocalPose 0x0081B420
    // builds the local and pose matrices from them.
    Vec4f v30;
    Quaternion v40;
    Vec4f v50;
    Quaternion v60;
    union {
        bool b70;
        volatile unsigned char flag;
    };
    bool b71;
    ECBase::ECString name74; // physics material name
    Math::Matrix4x4f m90;
    unsigned collisionMask, collisionGroup;
    float volume;
    bool allowEmitterSpawn;
};
} // namespace Physics
