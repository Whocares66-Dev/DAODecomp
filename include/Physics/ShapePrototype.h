#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
#include <xmmintrin.h>
#include <new>

struct __declspec(align(16)) Vec4f {
    float x, y, z, w;
    Vec4f() : x(0.0f), y(0.0f), z(0.0f), w(1.0f) {}
    Vec4f(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    Vec4f(const Vec4f& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};
struct IntVec4 { int x,y,z,w; };
namespace Math {
struct __declspec(align(16)) Vec4a { float x,y,z,w; };
__if_not_exists(Matrix4x4f) {
    struct __declspec(align(16)) Matrix4x4f {
        Vec4a r0, r1, r2, r3;
        void GetTranslationDivW(float* out);
        static void FromQuaternionTranslation(Matrix4x4f*, const Vec4f*, const Vec4f*);
        static Matrix4x4f* Multiply(Matrix4x4f*, const Matrix4x4f*, const Matrix4x4f*);
    };
}
}
namespace Physics {
class ShapePrototype : public Graphics::IMemoryFootprint {
public:
    ShapePrototype();
    ShapePrototype(int kind, const Vec4f& position, const Vec4f& rotation);
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(int* size, int* other);
    virtual ShapePrototype* Clone();
    void SetPose(const IntVec4& a, const Math::Vec4a& b);
    void GetLocalPose(Math::Matrix4x4f* __restrict out);
    void CopyCommonFieldsTo(void* dest);
    int kind;
    ECBase::ECString name8;  // shape name
    int pad1[3];
    Vec4f v30, v40;
    Vec4f v50;
    Vec4f v60;
    union { bool b70; volatile unsigned char flag; };
    bool b71;
    ECBase::ECString name74; // physics material name
    Math::Matrix4x4f m90;
    unsigned collisionMask, collisionGroup;
    float volume;
    bool allowEmitterSpawn;
};
}
