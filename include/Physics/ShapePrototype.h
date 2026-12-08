#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
#include "Math/Matrix4x4f.h"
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
struct IntVec4
{
    int x, y, z, w;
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
    ShapePrototype(int kind, const Vec4f &position, const Vec4f &rotation);
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(int *size, int *other);
    virtual ShapePrototype *Clone();
    void SetPose(const IntVec4 &a, const Math::Vec4a &b);
    Math::Matrix4x4f *GetLocalPose(Math::Matrix4x4f *__restrict out);
    void CopyCommonFieldsTo(ShapePrototype *dest);
    int kind;
    ECBase::ECString name8; // shape name
    int pad1[3];
    Vec4f v30, v40;
    Vec4f v50;
    Vec4f v60;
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
