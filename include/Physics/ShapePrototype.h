#pragma once
#include "Graphics/IMemoryFootprint.h"
#include <xmmintrin.h>
#include <new>
#include <string>

struct __declspec(align(16)) Vec4f { float x,y,z,w; Vec4f() { x=0.0f; y=0.0f; z=0.0f; w=1.0f; } Vec4f(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {} Vec4f(const Vec4f& o) { x=o.x; y=o.y; z=o.z; w=o.w; } };
struct IntVec4 { int x,y,z,w; };
#ifndef DAO_ALIGNED_VEC4_DEFINED
#define DAO_ALIGNED_VEC4_DEFINED
struct __declspec(align(16)) Vec4 { float x,y,z,w; };
#endif
namespace Math {
struct __declspec(align(16)) Vec4a { float x,y,z,w; };
struct __declspec(align(16)) Matrix4x4f { Vec4a r0,r1,r2,r3; void GetTranslationDivW(float* out); static void FromQuaternionTranslation(Matrix4x4f*, const Vec4f*, const Vec4f*); static Matrix4x4f* Multiply(Matrix4x4f*, const Matrix4x4f*, const Matrix4x4f*); };
}
namespace Physics {
class ShapePrototype : public Graphics::IMemoryFootprint {
public:
    ShapePrototype();
    ShapePrototype(int kind, const Vec4f& a, const Vec4f& b);
    virtual ShapePrototype* Clone();
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(int* size, int* other);
    void SetPose(const IntVec4& a, const Vec4& b);
    void GetLocalPose(Math::Matrix4x4f* __restrict out);
    void CopyCommonFieldsTo(void* dest);
    int unk4;
    std::wstring name8;
    int pad1[3];
    Vec4f v30, v40;
    Vec4f v50;
    Vec4f v60;
    union { bool b70; volatile unsigned char flag; };
    bool b71;
    std::wstring name74;
    Math::Matrix4x4f m90;
    int unkD0, unkD4;
    float unkD8;
    bool unkDC;
};
}

