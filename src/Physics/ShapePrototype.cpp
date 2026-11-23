#include <string>

namespace std {
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>::~basic_string();
template<> basic_string<wchar_t>& basic_string<wchar_t>::operator=(const basic_string<wchar_t>&);
}

#include "../../include/Physics/ShapePrototype.h"

inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}

struct Vec4Def {
    float x;
    float y;
    float z;
    float w;
    Vec4Def() { x = 0.0f; y = 0.0f; z = 0.0f; w = 1.0f; }
};

__forceinline void CopyMatrix(Math::Matrix4x4f* d, const Math::Matrix4x4f* s)
{
    *(__m128*)&d->r0 = *(const __m128*)&s->r0;
    *(__m128*)&d->r1 = *(const __m128*)&s->r1;
    *(__m128*)&d->r2 = *(const __m128*)&s->r2;
    *(__m128*)&d->r3 = *(const __m128*)&s->r3;
}

void* operator_new(unsigned int size);

// From src/Physics/0x0052D160_Physics_ShapePrototype_ShapePrototype.cpp
// FUNCTION: 0x0052D160
Physics::ShapePrototype::ShapePrototype(int kind, const Vec4f& a, const Vec4f& b)
    : unk4(kind), v30(a), v40(b), b70(true), b71(false)
{



    unkD8 = 0.0f;
    unkD0 = -1;
    unkD4 = 0;
    unkDC = true;
}

// From src/Physics/0x0052D250_Physics_ShapePrototype_ShapePrototype.cpp
// FUNCTION: 0x0052D250
Physics::ShapePrototype::~ShapePrototype()
{
}

// From src/Physics/0x0081B330_Physics_ShapePrototype_ShapePrototype.cpp
// FUNCTION: 0x0081B330
Physics::ShapePrototype::ShapePrototype()
{

}

// From src/Physics/0x0081B3D0_Physics_ShapePrototype_SetPose.cpp
// FUNCTION: 0x0081B3D0
void Physics::ShapePrototype::SetPose(const IntVec4& a, const Vec4& b)
{
    if ((IntVec4*)&v50 != &a) {
        *(IntVec4*)&v50 = a;
    }
    v60.x = b.x;
    v60.y = b.y;
    v60.z = b.z;
    v60.w = b.w;
    flag = 1;
}

// From src/Physics/0x0081B420_Physics_ShapePrototype_GetLocalPose.cpp
// FUNCTION: 0x0081B420
void Physics::ShapePrototype::GetLocalPose(Math::Matrix4x4f* __restrict out)
{
    if (b70) {
        float d;
        Vec4 e0;
        Math::Matrix4x4f t0;
        Math::Matrix4x4f t1;
        Math::Matrix4x4f tmp;
        if (v30.w != 0.0f) {
            d = 1.0f / v30.w;
        } else {
            d = 1.0f;
        }
        e0.x = d * v30.x;
        e0.y = v30.y * d;
        e0.z = d * v30.z;
        Math::Matrix4x4f::FromQuaternionTranslation(&t0, &v40, (const Vec4f*)&e0);
        if (v50.w != 0.0f) {
            d = 1.0f / v50.w;
        } else {
            d = 1.0f;
        }
        e0.x = d * v50.x;
        e0.y = v50.y * d;
        e0.z = d * v50.z;
        Math::Matrix4x4f::FromQuaternionTranslation(&t1, &v60, (const Vec4f*)&e0);
        CopyMatrix(&m90, Math::Matrix4x4f::Multiply(&tmp, &t1, &t0));
    }
    CopyMatrix(out, &m90);
}

// From src/Physics/0x0081B7B0_Physics_ShapePrototype_CopyCommonFieldsTo.cpp
// FUNCTION: 0x0081B7B0
void Physics::ShapePrototype::CopyCommonFieldsTo(void* dest)
{
    char* s = (char*)this;
    char* d = (char*)dest;
    *(int*)(d + 4) = *(int*)(s + 4);
    ((std::wstring*)(d + 8))->operator=(*(std::wstring*)(s + 8));
    int* sp = (int*)(s + 0x30);
    int* dp = (int*)(d + 0x30);
    if (dp != sp) {
        dp[0] = sp[0];
        dp[1] = sp[1];
        dp[2] = sp[2];
        dp[3] = sp[3];
    }
    *(float*)(d + 0x40) = *(float*)(s + 0x40);
    int* sp50 = (int*)(s + 0x50);
    int* dp50 = (int*)(d + 0x50);
    *(float*)(d + 0x44) = *(float*)(s + 0x44);
    *(float*)(d + 0x48) = *(float*)(s + 0x48);
    *(float*)(d + 0x4c) = *(float*)(s + 0x4c);
    if (dp50 != sp50) {
        dp50[0] = sp50[0];
        dp50[1] = sp50[1];
        dp50[2] = sp50[2];
        dp50[3] = sp50[3];
    }
    *(float*)(d + 0x60) = *(float*)(s + 0x60);
    *(float*)(d + 0x64) = *(float*)(s + 0x64);
    *(float*)(d + 0x68) = *(float*)(s + 0x68);
    *(float*)(d + 0x6c) = *(float*)(s + 0x6c);
    *(unsigned char*)(d + 0x70) = *(unsigned char*)(s + 0x70);
    *(unsigned char*)(d + 0x71) = *(unsigned char*)(s + 0x71);
    ((std::wstring*)(d + 0x74))->operator=(*(std::wstring*)(s + 0x74));
    *(__m128*)(d + 0x90) = *(__m128*)(s + 0x90);
    *(__m128*)(d + 0xa0) = *(__m128*)(s + 0xa0);
    *(__m128*)(d + 0xb0) = *(__m128*)(s + 0xb0);
    *(__m128*)(d + 0xc0) = *(__m128*)(s + 0xc0);
    *(int*)(d + 0xd0) = *(int*)(s + 0xd0);
    *(int*)(d + 0xd4) = *(int*)(s + 0xd4);
}

// From src/Physics/0x0081B8C0_Physics_ShapePrototype_Clone.cpp
// FUNCTION: 0x0081B8C0
Physics::ShapePrototype* Physics::ShapePrototype::Clone()
{
    Physics::ShapePrototype* dest = new Physics::ShapePrototype();
    CopyCommonFieldsTo(dest);
    return dest;
}

// From src/Physics/0x008323E0_Physics_ShapePrototype_GetMemoryFootprint.cpp
// FUNCTION: 0x008323E0
void Physics::ShapePrototype::GetMemoryFootprint(int* size, int* other)
{
    *size = 0xe0;
    *other = 0;
}



